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
    stuckTimer = 0.0f;
    lastPosition = Vector3(0, 0, 0);

    stateMachine = new StateMachine();

    wanderState = new State([&](float dt) -> void {
        WanderBehavior(dt);
        });

    annoyingState = new State([&](float dt) -> void {
        AnnoyingBehavior(dt);
        });

    stateMachine->AddState(wanderState);
    stateMachine->AddState(annoyingState);

    // Transition to annoying when ball is nearby
    stateMachine->AddTransition(new StateTransition(
        wanderState,
        annoyingState,
        [&](void) -> bool {
            return IsObjectNearby(targetObject, DETECTION_RANGE);
        }
    ));

    // Transition back to wander when annoying duration expires
    stateMachine->AddTransition(new StateTransition(
        annoyingState,
        wanderState,
        [&](void) -> bool {
            if (annoyingTimer >= ANNOYING_DURATION) {
                annoyingTimer = 0.0f;
                wanderTimer = 0.0f; // Reset wander timer when returning to wander
                return true;
            }
            return false;
        }
    ));

    // Initialize first wander path immediately
    lastPosition = GetTransform().GetPosition();
    Vector3 startPos = GetTransform().GetPosition();
    Vector3 randomPoint = GetRandomWanderPoint();

    if (navMap->FindPath(startPos, randomPoint, currentPath)) {
        hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
    }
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

    // Check if stuck
    CheckIfStuck(dt);

    // Generate new wander target when:
    // 1. We don't have a waypoint (reached destination)
    // 2. Wander timer expired (time to pick new destination)
    // 3. We're stuck for too long
    if ((!hasWaypoint || wanderTimer >= wanderDuration || stuckTimer >= STUCK_THRESHOLD)
        && pathUpdateTimer >= PATH_UPDATE_INTERVAL) {

        pathUpdateTimer = 0.0f;
        stuckTimer = 0.0f;

        // Reset wander timer when getting new destination
        if (wanderTimer >= wanderDuration || !hasWaypoint) {
            wanderTimer = 0.0f;
            wanderDuration = MIN_WANDER_TIME + (rand() % (int)(MAX_WANDER_TIME - MIN_WANDER_TIME));
        }

        Vector3 currentPos = GetTransform().GetPosition();
        Vector3 randomPoint = GetRandomWanderPoint();

        std::cout << "\n=== AngryGoose Wander ===" << std::endl;
        std::cout << "Current pos: (" << currentPos.x << ", " << currentPos.z << ")" << std::endl;
        std::cout << "Wander target: (" << randomPoint.x << ", " << randomPoint.z << ")" << std::endl;

        currentPath.Clear();
        hasWaypoint = false;

        if (navMap->FindPath(currentPos, randomPoint, currentPath)) {
            hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

            if (hasWaypoint && IsValidPosition(currentWaypoint)) {
                std::cout << "Wander path found!" << std::endl;
            }
            else {
                std::cout << "Invalid waypoint, will retry..." << std::endl;
                hasWaypoint = false;
                currentPath.Clear();
            }
        }
        else {
            std::cout << "Wander FindPath FAILED! Will retry..." << std::endl;
        }
    }

    if (hasWaypoint) {
        UpdatePathfinding(dt);
    }
}

void AngryGoose::AnnoyingBehavior(float dt) {
    annoyingTimer += dt;
    pathUpdateTimer += dt;

    if (!targetObject) {
        annoyingTimer = ANNOYING_DURATION;
        return;
    }

    // Try to grab object if nearby and not already holding it
    if (!heldObject && IsObjectNearby(targetObject, GRAB_RANGE)) {
        GrabObject();
    }

    // If holding object, run around randomly
    if (heldObject) {
        Vector3 randomDir = Vector3(
            (rand() % 200 - 100) / 100.0f,
            0,
            (rand() % 200 - 100) / 100.0f
        );
        GetPhysicsObject()->AddForce(randomDir * MOVEMENT_FORCE * 2.0f);
    }
    else {
        // Chase the ball
        CheckIfStuck(dt);

        // Recalculate path to ball periodically or if stuck or no waypoint
        if ((pathUpdateTimer >= PATH_UPDATE_INTERVAL * 0.5f) || // Update more frequently when chasing
            (stuckTimer >= STUCK_THRESHOLD) ||
            (!hasWaypoint)) {

            pathUpdateTimer = 0.0f;
            stuckTimer = 0.0f;

            Vector3 currentPos = GetTransform().GetPosition();
            Vector3 targetPos = targetObject->GetTransform().GetPosition();

            std::cout << "\n=== AngryGoose Chase ===" << std::endl;
            std::cout << "Chasing ball at: (" << targetPos.x << ", " << targetPos.z << ")" << std::endl;

            currentPath.Clear();
            hasWaypoint = false;

            if (navMap->FindPath(currentPos, targetPos, currentPath)) {
                hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

                if (hasWaypoint && !IsValidPosition(currentWaypoint)) {
                    hasWaypoint = false;
                    currentPath.Clear();
                }
            }
            else {
                std::cout << "Chase path FAILED!" << std::endl;
            }
        }

        if (hasWaypoint) {
            UpdatePathfinding(dt);
        }
    }

    // Release object when annoying duration expires
    if (annoyingTimer >= ANNOYING_DURATION && heldObject) {
        ReleaseObject();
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

    // Check if we've reached current waypoint
    if (distance < 2.0f) {  // Smaller threshold for more precise waypoint following
        // Pop next waypoint from path
        hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

        if (hasWaypoint && !IsValidPosition(currentWaypoint)) {
            hasWaypoint = false;
            currentPath.Clear();
        }

        // If no more waypoints, we've completed the path
        if (!hasWaypoint) {
            std::cout << "AngryGoose reached destination!" << std::endl;
            stuckTimer = 0.0f;
        }
        else {
            std::cout << "AngryGoose reached waypoint, moving to next" << std::endl;
        }
    }

    // Always move toward CURRENT waypoint if we have one
    if (hasWaypoint) {
        Vector3 moveDir = currentWaypoint - currentPos;
        moveDir.y = 0;

        if (Vector::Length(moveDir) > 0.01f) {
            UpdateRotation(moveDir, dt);
            MoveTowardsTarget(currentWaypoint, dt, distance);
        }
    }
}

void AngryGoose::CheckIfStuck(float dt) {
    Vector3 currentPos = GetTransform().GetPosition();
    Vector3 diff = currentPos - lastPosition;
    diff.y = 0; // Ignore Y axis
    float distanceMoved = Vector::Length(diff);

    // If we haven't moved much, increment stuck timer
    if (distanceMoved < 0.5f && hasWaypoint) { // 0.5 units per check
        stuckTimer += dt;
    }
    else {
        stuckTimer = 0.0f;
    }

    lastPosition = currentPos;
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
    float x = -30.0f + (rand() % 90);
    float z = -60.0f + (rand() % 110);
    return Vector3(x, 0.05f, z);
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

    std::cout << "AngryGoose grabbed the ball!" << std::endl;
}

void AngryGoose::ReleaseObject() {
    if (!heldObject || !holdConstraint || !gameWorld) return;

    gameWorld->RemoveConstraint(holdConstraint, true);
    holdConstraint = nullptr;
    heldObject = nullptr;

    std::cout << "AngryGoose released the ball!" << std::endl;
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

    if (hasWaypoint && IsValidPosition(currentWaypoint)) {
        Debug::DrawLine(goosePos, currentWaypoint, Vector4(1, 0, 0, 1), 0.0f);  // Red = current target

        Vector3 waypointTop = currentWaypoint;
        waypointTop.y += 3.0f;
        Debug::DrawLine(currentWaypoint, waypointTop, Vector4(1, 0, 0, 1), 0.0f);
    }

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

    Vector3 prevPoint = hasWaypoint ? currentWaypoint : goosePos;

    for (size_t i = 0; i < pathWaypoints.size(); ++i) {
        if (IsValidPosition(prevPoint) && IsValidPosition(pathWaypoints[i])) {
            Debug::DrawLine(prevPoint, pathWaypoints[i], Vector4(1, 1, 0, 1), 0.0f);  // Yellow = future path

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