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
    cooldownTimer = 0.0f;

    stateMachine = new StateMachine();

    wanderState = new State([&](float dt) -> void {
        WanderBehavior(dt);
        });

    annoyingState = new State([&](float dt) -> void {
        AnnoyingBehavior(dt);
        });

    stateMachine->AddState(wanderState);
    stateMachine->AddState(annoyingState);

    // Transition to annoying when ball is nearby AND cooldown is over
    stateMachine->AddTransition(new StateTransition(
        wanderState,
        annoyingState,
        [&](void) -> bool {
            bool shouldTransition = IsObjectNearby(targetObject, DETECTION_RANGE) && cooldownTimer >= GRAB_COOLDOWN;

            if (shouldTransition) {
                std::cout << "AngryGoose transitioning from WANDER to ANNOYING (ball detected!)" << std::endl;

                // Reset annoying timer when entering annoying state
                annoyingTimer = 0.0f;
                pathUpdateTimer = 0.0f;
                stuckTimer = 0.0f;
            }

            return shouldTransition;
        }
    ));

    // Transition back to wander when annoying duration expires
    stateMachine->AddTransition(new StateTransition(
        annoyingState,
        wanderState,
        [&](void) -> bool {
            bool shouldTransition = (annoyingTimer >= ANNOYING_DURATION);

            if (shouldTransition) {
                //std::cout << "AngryGoose transitioning from ANNOYING to WANDER" << std::endl;

                // Release object if still holding it
                if (heldObject) {
                    ReleaseObject();
                }

                // Reset timers for fresh wander behavior
                annoyingTimer = 0.0f;
                wanderTimer = 0.0f;
                pathUpdateTimer = 0.0f;
                stuckTimer = 0.0f;

                // Start cooldown timer so goose can't immediately grab again
                cooldownTimer = 0.0f;

                // Clear current path so it generates a new wander path
                currentPath.Clear();
                hasWaypoint = false;
            }

            return shouldTransition;
        }
    ));

    // Initialize first wander path immediately
    lastPosition = GetTransform().GetPosition();
    Vector3 startPos = GetTransform().GetPosition();
    Vector3 randomPoint = GetRandomWanderPoint();

    if (navMap->FindPath(startPos, randomPoint, currentPath)) {
        hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
    }

    // Start with cooldown complete so goose can grab on first encounter
    cooldownTimer = GRAB_COOLDOWN;
}

AngryGoose::~AngryGoose() {
    if (holdConstraint && gameWorld) {
        gameWorld->RemoveConstraint(holdConstraint, true);
    }
    delete stateMachine;
}

void AngryGoose::Update(float dt) {
    // Update cooldown timer if in cooldown
    if (cooldownTimer < GRAB_COOLDOWN) {
        cooldownTimer += dt;
        /*if (cooldownTimer >= GRAB_COOLDOWN) {
            std::cout << "AngryGoose grab cooldown complete! Can grab ball again." << std::endl;
        }*/
    }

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

    if (cooldownTimer < GRAB_COOLDOWN) {
        float timeRemaining = GRAB_COOLDOWN - cooldownTimer;
        //std::cout << "AngryGoose in WANDER (cooldown: " << timeRemaining << "s remaining)" << std::endl;
    }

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

        /*std::cout << "\n=== AngryGoose Wander ===" << std::endl;
        std::cout << "Current pos: (" << currentPos.x << ", " << currentPos.z << ")" << std::endl;
        std::cout << "Wander target: (" << randomPoint.x << ", " << randomPoint.z << ")" << std::endl;
        std::cout << "Next wander change in: " << wanderDuration << "s" << std::endl;*/

        currentPath.Clear();
        hasWaypoint = false;

        if (navMap->FindPath(currentPos, randomPoint, currentPath)) {
            hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

            if (hasWaypoint && IsValidPosition(currentWaypoint)) {
                // std::cout << "Wander path found with waypoint at: (" << currentWaypoint.x << ", " << currentWaypoint.z << ")" << std::endl;
            }
            else {
                // std::cout << "Invalid waypoint, will retry..." << std::endl;
                hasWaypoint = false;
                currentPath.Clear();
            }
        }
        else {
            // std::cout << "Wander FindPath FAILED! Will retry..." << std::endl;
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
        CheckIfStuck(dt);

        if ((pathUpdateTimer >= PATH_UPDATE_INTERVAL * 0.5f) ||
            (stuckTimer >= STUCK_THRESHOLD) ||
            (!hasWaypoint)) {

            pathUpdateTimer = 0.0f;
            stuckTimer = 0.0f;

            Vector3 currentPos = GetTransform().GetPosition();
            Vector3 targetPos = targetObject->GetTransform().GetPosition();

            /*std::cout << "\n=== AngryGoose Chase ===" << std::endl;
            std::cout << "Chasing ball at: (" << targetPos.x << ", " << targetPos.z << ")" << std::endl;*/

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
                // std::cout << "Chase path FAILED!" << std::endl;
            }
        }

        if (hasWaypoint) {
            UpdatePathfinding(dt);
        }
    }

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

    Vector3 directionToWaypoint = currentWaypoint - currentPos;
    directionToWaypoint.y = 0;

    float distanceToWaypoint = sqrt(directionToWaypoint.x * directionToWaypoint.x +
        directionToWaypoint.z * directionToWaypoint.z);

    if (distanceToWaypoint < 2.0f) {
        /*std::cout << "AngryGoose reached waypoint at ("
            << currentWaypoint.x << ", " << currentWaypoint.z << ")" << std::endl;*/

        hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

        if (hasWaypoint) {
            if (!IsValidPosition(currentWaypoint)) {
                // std::cout << "  Invalid next waypoint!" << std::endl;
                hasWaypoint = false;
                currentPath.Clear();
            }
            else {
                /*std::cout << "  Next waypoint: ("
                    << currentWaypoint.x << ", " << currentWaypoint.z << ")" << std::endl;*/
                stuckTimer = 0.0f;
            }
        }
        else {
            // std::cout << "  Path complete!" << std::endl;
            stuckTimer = 0.0f;
        }
        return;
    }

    if (hasWaypoint && distanceToWaypoint > 0.01f) {
        UpdateRotation(directionToWaypoint, dt);

        MoveTowardsTarget(currentWaypoint, dt, distanceToWaypoint);
    }
}

void AngryGoose::CheckIfStuck(float dt) {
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

void AngryGoose::UpdateRotation(const Vector3& direction, float dt) {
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

void AngryGoose::MoveTowardsTarget(const Vector3& target, float dt, float distance) {
    if (!IsValidPosition(target)) return;

    Vector3 currentPos = GetTransform().GetPosition();
    Vector3 direction = target - currentPos;
    direction.y = 0;

    float length = sqrt(direction.x * direction.x + direction.z * direction.z);
    if (length < 0.01f) return;

    direction = direction / length;

    float forceMultiplier = 1.0f;

    if (distance < 3.0f) {
        forceMultiplier = std::max(0.4f, distance / 3.0f);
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

    // std::cout << "AngryGoose grabbed the ball!" << std::endl;
}

void AngryGoose::ReleaseObject() {
    if (!heldObject || !holdConstraint || !gameWorld) return;

    gameWorld->RemoveConstraint(holdConstraint, true);
    holdConstraint = nullptr;
    heldObject = nullptr;

    // std::cout << "AngryGoose released the ball!" << std::endl;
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