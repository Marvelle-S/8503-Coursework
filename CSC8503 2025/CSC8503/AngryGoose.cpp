#include "AngryGoose.h"
#include "StateMachine.h"
#include "State.h"
#include "StateTransition.h"
#include "PhysicsObject.h"
#include "GameWorld.h"
#include "PositionConstraint.h"
#include <cstdlib>
#include <cmath>

using namespace NCL;
using namespace CSC8503;

static bool IsValidPosition(const Vector3& v) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z)
        && fabs(v.x) < 10000 && fabs(v.y) < 10000 && fabs(v.z) < 10000;
}

AngryGoose::AngryGoose(NavigationMap* nav, GameObject* target, GameWorld* world)
    : GameObject(), navMap(nav), targetObject(target), gameWorld(world) {

    annoyingTimer = 0.0f;
    wanderTimer = 0.0f;
    wanderDuration = MIN_WANDER_TIME + (rand() % (int)(MAX_WANDER_TIME - MIN_WANDER_TIME));
    hasWaypoint = false;
    heldObject = nullptr;
    holdConstraint = nullptr;
    pathUpdateTimer = 0.0f;
    showDebugPath = false;

    stateMachine = new StateMachine();

    wanderState = new State([&](float dt) -> void {
        WanderBehavior(dt);
        });

    annoyingState = new State([&](float dt) -> void {
        AnnoyingBehavior(dt);
        });

    stateMachine->AddState(wanderState);
    stateMachine->AddState(annoyingState);

    stateMachine->AddTransition(new StateTransition(
        wanderState,
        annoyingState,
        [&](void) -> bool {
            return IsObjectNearby(targetObject, DETECTION_RANGE) && wanderTimer >= 10.0f;
        }
    ));

    stateMachine->AddTransition(new StateTransition(
        annoyingState,
        wanderState,
        [&](void) -> bool {
            return annoyingTimer >= ANNOYING_DURATION;
        }
    ));
}

AngryGoose::~AngryGoose() {
    if (holdConstraint && gameWorld) {
        gameWorld->RemoveConstraint(holdConstraint, true);
    }
    delete stateMachine;
}

void AngryGoose::Update(float dt) {
    stateMachine->Update(dt);

    if (showDebugPath) {
        DrawDebugPath();
    }
}

void AngryGoose::WanderBehavior(float dt) {
    wanderTimer += dt;
    pathUpdateTimer += dt;

    if (pathUpdateTimer >= PATH_UPDATE_INTERVAL) {
        pathUpdateTimer = 0.0f;

        if (wanderTimer >= wanderDuration) {
            wanderTimer = 0.0f;
            wanderDuration = MIN_WANDER_TIME + (rand() % (int)(MAX_WANDER_TIME - MIN_WANDER_TIME));

            Vector3 currentPos = GetTransform().GetPosition();
            Vector3 randomPoint = GetRandomWanderPoint();

            std::cout << "\n=== AngryGoose Pathfinding ===" << std::endl;
            std::cout << "Current pos: (" << currentPos.x << ", " << currentPos.y << ", " << currentPos.z << ")" << std::endl;
            std::cout << "Target pos: (" << randomPoint.x << ", " << randomPoint.y << ", " << randomPoint.z << ")" << std::endl;

            currentPath.Clear();

            if (navMap->FindPath(currentPos, randomPoint, currentPath)) {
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

                if (!hasWaypoint || !IsValidPosition(currentWaypoint)) {
                    std::cout << "Invalid waypoint position" << std::endl;
                    hasWaypoint = false;
                    currentPath.Clear();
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
        // Move randomly if no path
        Vector3 randomForce = Vector3(
            (rand() % 200 - 100) / 100.0f * MOVEMENT_FORCE * 0.5f,
            0,
            (rand() % 200 - 100) / 100.0f * MOVEMENT_FORCE * 0.5f
        );
        GetPhysicsObject()->AddForce(randomForce);
    }
}

void AngryGoose::AnnoyingBehavior(float dt) {
    annoyingTimer += dt;

    if (!targetObject) {
        annoyingTimer = ANNOYING_DURATION;
        return;
    }

    if (!heldObject && IsObjectNearby(targetObject, GRAB_RANGE)) {
        GrabObject();
    }

    if (heldObject) {
        Vector3 randomDir = Vector3(
            (rand() % 200 - 100) / 100.0f,
            0,
            (rand() % 200 - 100) / 100.0f
        );
        GetPhysicsObject()->AddForce(randomDir * MOVEMENT_FORCE * 2.0f);
    }
    else {
        pathUpdateTimer += dt;
        if (pathUpdateTimer >= PATH_UPDATE_INTERVAL) {
            pathUpdateTimer = 0.0f;
            currentPath.Clear();

            if (navMap->FindPath(GetTransform().GetPosition(), targetObject->GetTransform().GetPosition(), currentPath)) {
                hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
            }
        }

        if (hasWaypoint) {
            UpdatePathfinding(dt);
        }
    }

    if (annoyingTimer >= ANNOYING_DURATION) {
        if (heldObject) {
            ReleaseObject();
        }
    }
    if (annoyingTimer > ANNOYING_DURATION + 1.0f) {
        annoyingTimer = 0.0f;
    }
}

void AngryGoose::UpdatePathfinding(float dt) {
    if (!hasWaypoint) return;

    Vector3 currentPos = GetTransform().GetPosition();

    if (!IsValidPosition(currentPos)) {
        hasWaypoint = false;
        currentPath.Clear();
        return;
    }

    Vector3 direction = currentWaypoint - currentPos;
    direction.y = 0;

    float distance = sqrt(direction.x * direction.x + direction.z * direction.z);

    // CRITICAL FIX: Use smaller waypoint reach distance
    if (distance < 3.0f) {  // Increased from 1.5f for more reliable waypoint detection
        hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

        if (hasWaypoint && !IsValidPosition(currentWaypoint)) {
            hasWaypoint = false;
            currentPath.Clear();
        }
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

void AngryGoose::UpdateRotation(const Vector3& direction, float dt) {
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

void AngryGoose::MoveTowardsTarget(const Vector3& target, float dt, float distance) {
    if (!IsValidPosition(target)) return;

    Vector3 direction = target - GetTransform().GetPosition();
    direction.y = 0;
    float length = sqrt(direction.x * direction.x + direction.z * direction.z);
    if (length < 0.01f) return;

    direction = direction / length;

    // Smooth deceleration near waypoint
    float forceMultiplier = 1.0f;
    if (distance < 5.0f) {
        forceMultiplier = distance / 5.0f;
        forceMultiplier = std::max(0.3f, forceMultiplier); // Minimum 30% speed
    }

    GetPhysicsObject()->AddForce(direction * MOVEMENT_FORCE * forceMultiplier);
}

Vector3 AngryGoose::GetRandomWanderPoint() {
    float x = -30.0f + (rand() % 90);  // Range: -30 to +60
    float z = -60.0f + (rand() % 110); // Range: -60 to +50
    return Vector3(x, 0.05f, z);  // Use NavMesh height
}

bool AngryGoose::IsObjectNearby(GameObject* obj, float range) {
    if (!obj) return false;

    Vector3 diff = obj->GetTransform().GetPosition() - GetTransform().GetPosition();
    float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);

    return distance < range;
}

void AngryGoose::GrabObject() {
    if (!targetObject || !gameWorld || heldObject) return;

    heldObject = targetObject;
    holdConstraint = new PositionConstraint(this, heldObject, 4.0f);
    gameWorld->AddConstraint(holdConstraint);
}

void AngryGoose::ReleaseObject() {
    if (!heldObject || !holdConstraint || !gameWorld) return;

    gameWorld->RemoveConstraint(holdConstraint, true);
    holdConstraint = nullptr;
    heldObject = nullptr;
}

void AngryGoose::DrawDebugPath() {
    if (!GetRenderObject()) {
        std::cout << "WARNING: Cannot draw debug path - no render object" << std::endl;
        return;
    }

    Vector3 goosePos = GetTransform().GetPosition();

    if (!IsValidPosition(goosePos)) {
        std::cout << "WARNING: Invalid goose position for debug draw" << std::endl;
        return;
    }

    // Draw current waypoint with emphasis
    if (hasWaypoint && IsValidPosition(currentWaypoint)) {
        Debug::DrawLine(goosePos, currentWaypoint, Vector4(1, 0, 0, 1), 0.0f);  // Red = current target

        // Draw vertical marker at waypoint
        Vector3 waypointTop = currentWaypoint;
        waypointTop.y += 3.0f;
        Debug::DrawLine(currentWaypoint, waypointTop, Vector4(1, 0, 0, 1), 0.0f);
    }

    // Draw remaining path
    NavigationPath tempPath = currentPath;
    std::vector<Vector3> pathWaypoints;
    pathWaypoints.reserve(50);

    Vector3 waypoint;
    int waypointCount = 0;
    const int MAX_WAYPOINTS = 100;

    while (tempPath.PopWaypoint(waypoint) && waypointCount < MAX_WAYPOINTS) {
        if (IsValidPosition(waypoint)) {
            pathWaypoints.push_back(waypoint);
            waypointCount++;
        }
    }

    // Draw path segments
    Vector3 prevPoint = hasWaypoint ? currentWaypoint : goosePos;

    for (size_t i = 0; i < pathWaypoints.size(); ++i) {
        if (IsValidPosition(prevPoint) && IsValidPosition(pathWaypoints[i])) {
            Debug::DrawLine(prevPoint, pathWaypoints[i], Vector4(1, 1, 0, 1), 0.0f);  // Yellow = future path

            // Draw vertical marker
            Vector3 markerTop = pathWaypoints[i];
            markerTop.y += 2.0f;
            Debug::DrawLine(pathWaypoints[i], markerTop, Vector4(1, 1, 0, 0.5f), 0.0f);
        }
        prevPoint = pathWaypoints[i];
    }
}

void AngryGoose::SetDebugPathVisible(bool visible) {
    showDebugPath = visible;
}

// REMOVED GetLookAheadWaypoint() - not needed anymore, we move directly to current waypoint