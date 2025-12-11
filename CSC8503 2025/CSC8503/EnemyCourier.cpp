#include "EnemyCourier.h"
#include "PhysicsObject.h"
#include "GameWorld.h"
#include "StateMachine.h"
#include "State.h"
#include "StateTransition.h"
#include "Debug.h"
#include <cstdlib>
#include <cmath>

using namespace NCL;
using namespace CSC8503;

EnemyCourier::EnemyCourier(NavigationMap* nav, GameObject* player, GameWorld* world)
    : GameObject(), navMap(nav), playerObject(player), gameWorld(world) {

    hasWaypoint = false;
    pathUpdateTimer = 0.0f;
    currentPatrolIndex = 0;
    collisionTimer = 0.0f;
    chaseTimer = 0.0f;
    showDebugPath = false;

    // Patrol points within NavMesh bounds
    patrolPoints = {
        Vector3(30, 0.05, 30),
        Vector3(-30, 0.05, 30),
        Vector3(-30, 0.05, -30),
        Vector3(30, 0.05, -30)
    };

    stateMachine = new StateMachine();

    patrolState = new State([&](float dt) { PatrolBehavior(dt); });
    chaseState = new State([&](float dt) { ChaseBehavior(dt); });

    stateMachine->AddState(patrolState);
    stateMachine->AddState(chaseState);

    stateMachine->AddTransition(new StateTransition(
        patrolState,
        chaseState,
        [&]() {
            if (!playerObject) return false;
            Vector3 diff = playerObject->GetTransform().GetPosition() - GetTransform().GetPosition();
            float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
            return distance < DETECTION_RANGE;
        }
    ));

    stateMachine->AddTransition(new StateTransition(
        chaseState,
        patrolState,
        [&]() { return chaseTimer >= CHASE_DURATION; }
    ));

    // Initialize first path
    if (!patrolPoints.empty()) {
        Vector3 startPoint = patrolPoints[0];
        if (navMap->FindPath(GetTransform().GetPosition(), startPoint, currentPath)) {
            hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
        }
    }
}

EnemyCourier::~EnemyCourier() {
    delete stateMachine;
}

void EnemyCourier::Update(float dt) {
    collisionTimer += dt;
    stateMachine->Update(dt);

    if (playerObject && collisionTimer >= COLLISION_COOLDOWN) {
        Vector3 diff = playerObject->GetTransform().GetPosition() - GetTransform().GetPosition();
        float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (distance < COLLISION_RANGE) {
            OnCollisionWithPlayer(playerObject);
        }
    }

    if (showDebugPath) {
        DrawDebugPath();
    }
}

void EnemyCourier::PatrolBehavior(float dt) {
    pathUpdateTimer += dt;

    if (pathUpdateTimer >= PATH_UPDATE_INTERVAL) {
        pathUpdateTimer = 0.0f;

        if (!hasWaypoint) {
            Vector3 currentPos = GetTransform().GetPosition();
            Vector3 targetPoint = GetNextPatrolPoint();

            std::cout << "\n=== EnemyCourier Pathfinding ===" << std::endl;
            std::cout << "Current pos: (" << currentPos.x << ", " << currentPos.y << ", " << currentPos.z << ")" << std::endl;
            std::cout << "Patrol target: (" << targetPoint.x << ", " << targetPoint.y << ", " << targetPoint.z << ")" << std::endl;

            currentPath.Clear();

            if (navMap->FindPath(currentPos, targetPoint, currentPath)) {
                hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

                if (hasWaypoint) {
                    std::cout << "Path found! First waypoint: ("
                        << currentWaypoint.x << ", "
                        << currentWaypoint.y << ", "
                        << currentWaypoint.z << ")" << std::endl;
                }
                else {
                    std::cout << "Path empty after pop!" << std::endl;
                }
            }
            else {
                std::cout << "FindPath FAILED!" << std::endl;
            }
        }
    }

    if (hasWaypoint) {
        UpdatePathfinding(dt);
    }
    else {
        // If stuck, move toward patrol point directly
        Vector3 targetPoint = patrolPoints[currentPatrolIndex];
        Vector3 currentPos = GetTransform().GetPosition();
        Vector3 direction = targetPoint - currentPos;
        direction.y = 0;

        float distance = Vector::Length(direction);
        if (distance > 0.01f) {
            direction = direction / distance;
            GetPhysicsObject()->AddForce(direction * MOVEMENT_FORCE * 0.5f);
        }
    }
}

void EnemyCourier::ChaseBehavior(float dt) {
    chaseTimer += dt;
    pathUpdateTimer += dt;

    if (pathUpdateTimer >= PATH_UPDATE_INTERVAL) {
        pathUpdateTimer = 0.0f;
        currentPath.Clear();
        if (playerObject && navMap->FindPath(GetTransform().GetPosition(), playerObject->GetTransform().GetPosition(), currentPath)) {
            hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
        }
    }

    if (hasWaypoint) {
        UpdatePathfinding(dt);
    }
}

void EnemyCourier::UpdatePathfinding(float dt) {
    if (!hasWaypoint) return;

    Vector3 currentPos = GetTransform().GetPosition();
    Vector3 direction = currentWaypoint - currentPos;
    direction.y = 0;

    float distance = sqrt(direction.x * direction.x + direction.z * direction.z);

    // CRITICAL FIX: Use reasonable waypoint reach distance
    if (distance < 4.0f) {  // Increased from 2.0f for more reliable detection
        hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
    }
    else {
        // CRITICAL FIX: Move directly toward current waypoint, not look-ahead
        // Update rotation to face current waypoint
        Vector3 moveDir = currentWaypoint - currentPos;
        moveDir.y = 0;

        if (Vector::Length(moveDir) > 0.01f) {
            UpdateRotation(moveDir, dt);
        }

        MoveTowardsTarget(currentWaypoint, dt, distance);
    }
}

void EnemyCourier::UpdateRotation(const Vector3& direction, float dt) {
    Vector3 normalizedDir = Vector::Normalise(direction);

    // Calculate target yaw angle
    float targetYaw = atan2(normalizedDir.x, normalizedDir.z);

    // Get current yaw
    Vector3 currentEuler = GetTransform().GetOrientation().ToEuler();
    float currentYaw = Maths::DegreesToRadians(currentEuler.y);

    // Smoothly interpolate to target yaw
    float angleDiff = targetYaw - currentYaw;

    // Normalize angle difference to [-PI, PI]
    while (angleDiff > Maths::PI) angleDiff -= 2.0f * Maths::PI;
    while (angleDiff < -Maths::PI) angleDiff += 2.0f * Maths::PI;

    // Apply rotation speed
    float rotationAmount = angleDiff * ROTATION_SPEED * dt;
    float newYaw = currentYaw + rotationAmount;

    // Convert back to quaternion
    Quaternion newOrientation = Quaternion::EulerAnglesToQuaternion(0, Maths::RadiansToDegrees(newYaw), 0);
    GetTransform().SetOrientation(newOrientation);
}

void EnemyCourier::MoveTowardsTarget(const Vector3& target, float dt, float distance) {
    Vector3 direction = target - GetTransform().GetPosition();
    direction.y = 0;

    float dirLength = sqrt(direction.x * direction.x + direction.z * direction.z);
    if (dirLength < 0.01f) return;

    direction = direction / dirLength;

    // Smooth deceleration near waypoint
    float forceMultiplier = 1.0f;
    if (distance < 6.0f) {
        forceMultiplier = distance / 6.0f;
        forceMultiplier = std::max(0.3f, forceMultiplier); // Minimum 30% speed
    }

    GetPhysicsObject()->AddForce(direction * MOVEMENT_FORCE * forceMultiplier);
}

Vector3 EnemyCourier::GetNextPatrolPoint() {
    if (patrolPoints.empty()) return Vector3(0, 0, 0);
    currentPatrolIndex = (currentPatrolIndex + 1) % patrolPoints.size();
    return patrolPoints[currentPatrolIndex];
}

bool EnemyCourier::IsPlayerNearby(float range) {
    if (!playerObject) return false;
    Vector3 diff = playerObject->GetTransform().GetPosition() - GetTransform().GetPosition();
    float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    return distance < range;
}

void EnemyCourier::OnCollisionWithPlayer(GameObject* player) {
    if (!player || !player->GetPhysicsObject()) return;
    if (collisionTimer < COLLISION_COOLDOWN) return;

    Vector3 direction = player->GetTransform().GetPosition() - GetTransform().GetPosition();
    direction.y = 0;

    float length = sqrt(direction.x * direction.x + direction.z * direction.z);
    if (length > 0.01f) {
        direction = direction / length;
        player->GetPhysicsObject()->AddForce(direction * COLLISION_FORCE);
        GetPhysicsObject()->AddForce(-direction * (COLLISION_FORCE * 0.1f));
        std::cout << "EnemyCourier collided with player!" << std::endl;
    }

    collisionTimer = 0.0f;
}

void EnemyCourier::DrawDebugPath() {
    if (!GetRenderObject()) return;

    Vector3 courierPos = GetTransform().GetPosition();

    if (!std::isfinite(courierPos.x) || !std::isfinite(courierPos.y) || !std::isfinite(courierPos.z)) {
        std::cout << "WARNING: Invalid courier position" << std::endl;
        return;
    }

    // Draw current waypoint with emphasis
    if (hasWaypoint) {
        if (std::isfinite(currentWaypoint.x) && std::isfinite(currentWaypoint.y) && std::isfinite(currentWaypoint.z)) {
            Debug::DrawLine(courierPos, currentWaypoint, Vector4(1, 0, 0, 1), 0.0f);  // Red = current target

            Vector3 top = currentWaypoint;
            top.y += 3.0f;
            Debug::DrawLine(currentWaypoint, top, Vector4(1, 0, 0, 1), 0.0f);
        }
    }

    // Draw remaining path
    NavigationPath tempPath = currentPath;
    std::vector<Vector3> validWaypoints;
    validWaypoints.reserve(50);

    Vector3 waypoint;
    int count = 0;
    const int MAX_WAYPOINTS = 100;

    while (tempPath.PopWaypoint(waypoint) && count < MAX_WAYPOINTS) {
        if (std::isfinite(waypoint.x) && std::isfinite(waypoint.y) && std::isfinite(waypoint.z)) {
            validWaypoints.push_back(waypoint);
            count++;
        }
    }

    Vector3 prevPoint = hasWaypoint ? currentWaypoint : courierPos;

    for (const auto& wp : validWaypoints) {
        if (std::isfinite(prevPoint.x) && std::isfinite(wp.x)) {
            Debug::DrawLine(prevPoint, wp, Vector4(1, 0, 1, 1), 0.0f);  // Magenta = future path
        }
        prevPoint = wp;
    }

    // Draw patrol points
    for (size_t i = 0; i < patrolPoints.size(); ++i) {
        const Vector3& patrolPoint = patrolPoints[i];

        if (!std::isfinite(patrolPoint.x) || !std::isfinite(patrolPoint.y) || !std::isfinite(patrolPoint.z)) {
            continue;
        }

        Vector3 top = patrolPoint;
        top.y += 5.0f;

        Vector4 color = (i == (size_t)currentPatrolIndex) ?
            Vector4(0, 1, 1, 1) : Vector4(0, 1, 1, 0.5f);

        Debug::DrawLine(patrolPoint, top, color, 0.0f);

        // Draw cross marker
        Vector3 left = patrolPoint; left.x -= 1.0f;
        Vector3 right = patrolPoint; right.x += 1.0f;
        Vector3 front = patrolPoint; front.z -= 1.0f;
        Vector3 back = patrolPoint; back.z += 1.0f;

        Debug::DrawLine(left, right, color, 0.0f);
        Debug::DrawLine(front, back, color, 0.0f);
    }
}

void EnemyCourier::SetDebugPathVisible(bool visible) {
    showDebugPath = visible;
}

// REMOVED GetLookAheadWaypoint() - not needed anymore, we move directly to current waypoint