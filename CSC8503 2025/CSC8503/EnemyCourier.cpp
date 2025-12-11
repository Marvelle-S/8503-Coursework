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
    stuckTimer = 0.0f;
    lastPosition = Vector3(0, 0, 0);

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

    // Transition to chase when player is detected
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

    // Transition back to patrol when chase duration expires OR player is too far
    stateMachine->AddTransition(new StateTransition(
        chaseState,
        patrolState,
        [&]() {
            if (chaseTimer >= CHASE_DURATION) {
                chaseTimer = 0.0f;
                return true;
            }

            // Also return to patrol if player is too far away
            if (playerObject) {
                Vector3 diff = playerObject->GetTransform().GetPosition() - GetTransform().GetPosition();
                float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                if (distance > DETECTION_RANGE * 1.5f) {
                    chaseTimer = 0.0f;
                    return true;
                }
            }

            return false;
        }
    ));

    // Initialize first path to patrol point
    lastPosition = GetTransform().GetPosition();
    if (!patrolPoints.empty()) {
        Vector3 startPoint = patrolPoints[currentPatrolIndex];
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

    // Check if stuck
    CheckIfStuck(dt);

    // Request new patrol path if:
    // 1. We don't have a waypoint (reached destination)
    // 2. We're stuck for too long
    // 3. Enough time has passed for a path update
    if ((!hasWaypoint || stuckTimer >= STUCK_THRESHOLD) && pathUpdateTimer >= PATH_UPDATE_INTERVAL) {
        pathUpdateTimer = 0.0f;
        stuckTimer = 0.0f;

        Vector3 currentPos = GetTransform().GetPosition();
        Vector3 targetPoint = GetNextPatrolPoint();

        /*std::cout << "\n=== EnemyCourier Patrol ===" << std::endl;
        std::cout << "Current pos: (" << currentPos.x << ", " << currentPos.z << ")" << std::endl;
        std::cout << "Patrol target: (" << targetPoint.x << ", " << targetPoint.z << ")" << std::endl;*/

        currentPath.Clear();
        hasWaypoint = false;

        if (navMap->FindPath(currentPos, targetPoint, currentPath)) {
            hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

            /*if (hasWaypoint) {
                std::cout << "Path found with waypoint at: ("
                    << currentWaypoint.x << ", " << currentWaypoint.z << ")" << std::endl;
            }*/
        }
        else {
            // std::cout << "FindPath FAILED! Trying next patrol point..." << std::endl;
            // Skip to next patrol point if pathfinding fails
            GetNextPatrolPoint();
        }
    }

    if (hasWaypoint) {
        UpdatePathfinding(dt);
    }
}

void EnemyCourier::ChaseBehavior(float dt) {
    chaseTimer += dt;
    pathUpdateTimer += dt;

    // Check if stuck
    CheckIfStuck(dt);

    // Recalculate path to player periodically or if stuck or no waypoint
    if ((pathUpdateTimer >= PATH_UPDATE_INTERVAL) || // Update every 0.5 seconds when chasing
        (stuckTimer >= STUCK_THRESHOLD) ||
        (!hasWaypoint)) {

        pathUpdateTimer = 0.0f;
        stuckTimer = 0.0f;

        if (playerObject) {
            Vector3 currentPos = GetTransform().GetPosition();
            Vector3 playerPos = playerObject->GetTransform().GetPosition();

            /*std::cout << "\n=== EnemyCourier Chase ===" << std::endl;
            std::cout << "Current pos: (" << currentPos.x << ", " << currentPos.z << ")" << std::endl;
            std::cout << "Chasing player at: (" << playerPos.x << ", " << playerPos.z << ")" << std::endl;*/

            currentPath.Clear();
            hasWaypoint = false;

            if (navMap->FindPath(currentPos, playerPos, currentPath)) {
                hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

                if (hasWaypoint) {
                    /*std::cout << "Chase path found with waypoint at: ("
                        << currentWaypoint.x << ", " << currentWaypoint.z << ")" << std::endl;*/
                }
            }
            else {
                std::cout << "Chase path FAILED!" << std::endl;
            }
        }
    }

    // Follow the path using waypoints (same as patrol)
    if (hasWaypoint) {
        UpdatePathfinding(dt);
    }
}

void EnemyCourier::UpdatePathfinding(float dt) {
    if (!hasWaypoint) return;

    Vector3 currentPos = GetTransform().GetPosition();

    Vector3 directionToWaypoint = currentWaypoint - currentPos;
    directionToWaypoint.y = 0;

    float distanceToWaypoint = sqrt(directionToWaypoint.x * directionToWaypoint.x +
        directionToWaypoint.z * directionToWaypoint.z);


    if (distanceToWaypoint < 2.0f) {
        /*std::cout << "EnemyCourier reached waypoint at ("
            << currentWaypoint.x << ", " << currentWaypoint.z << ")" << std::endl;*/

        // Pop next waypoint from path
        hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

        if (hasWaypoint) {
            /*std::cout << "  Next waypoint: ("
                << currentWaypoint.x << ", " << currentWaypoint.z << ")" << std::endl;*/
            // Reset stuck timer when successfully reaching waypoints
            stuckTimer = 0.0f;
        }
        else {
            std::cout << "  Path complete!" << std::endl;
            stuckTimer = 0.0f;
        }
        return;
    }

    if (hasWaypoint && distanceToWaypoint > 0.01f) {
        UpdateRotation(directionToWaypoint, dt);

        MoveTowardsTarget(currentWaypoint, dt, distanceToWaypoint);
    }
}

void EnemyCourier::CheckIfStuck(float dt) {
    Vector3 currentPos = GetTransform().GetPosition();
    Vector3 diff = currentPos - lastPosition;
    diff.y = 0; // Ignore Y axis
    float distanceMoved = Vector::Length(diff);

    if (distanceMoved < 0.5f && hasWaypoint) {
        stuckTimer += dt;
    }
    else {
        stuckTimer = 0.0f;
    }

    lastPosition = currentPos;
}

void EnemyCourier::UpdateRotation(const Vector3& direction, float dt) {
    Vector3 normalizedDir = Vector::Normalise(direction);

    float targetYaw = atan2(normalizedDir.x, normalizedDir.z);

    Vector3 currentEuler = GetTransform().GetOrientation().ToEuler();
    float currentYaw = Maths::DegreesToRadians(currentEuler.y);

    float angleDiff = targetYaw - currentYaw;

    while (angleDiff > Maths::PI) angleDiff -= 2.0f * Maths::PI;
    while (angleDiff < -Maths::PI) angleDiff += 2.0f * Maths::PI;

    float rotationAmount = angleDiff * ROTATION_SPEED * dt;
    float newYaw = currentYaw + rotationAmount;

    Quaternion newOrientation = Quaternion::EulerAnglesToQuaternion(0, Maths::RadiansToDegrees(newYaw), 0);
    GetTransform().SetOrientation(newOrientation);
}

void EnemyCourier::MoveTowardsTarget(const Vector3& target, float dt, float distance) {
    Vector3 currentPos = GetTransform().GetPosition();
    Vector3 direction = target - currentPos;
    direction.y = 0;

    float dirLength = sqrt(direction.x * direction.x + direction.z * direction.z);
    if (dirLength < 0.01f) return;

    direction = direction / dirLength;

    float forceMultiplier = 1.0f;

    if (distance < 3.0f) {
        forceMultiplier = std::max(0.4f, distance / 3.0f);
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