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

AngryGoose::AngryGoose(NavigationGrid* grid, GameObject* target, GameWorld* world)
    : GameObject(), navGrid(grid), targetObject(target), gameWorld(world) {

    annoyingTimer = 0.0f;
    wanderTimer = 0.0f;
    wanderDuration = MIN_WANDER_TIME + (rand() % (int)(MAX_WANDER_TIME - MIN_WANDER_TIME));
    hasWaypoint = false;
    heldObject = nullptr;
    holdConstraint = nullptr;
    pathUpdateTimer = 0.0f;

    // Create state machine
    stateMachine = new StateMachine();

    // Wandering state
    wanderState = new State([&](float dt) -> void {
        WanderBehavior(dt); 
        });

    // Annoying state (chasing and grabbing object)
    annoyingState = new State([&](float dt) -> void {
        AnnoyingBehavior(dt);
        });

    stateMachine->AddState(wanderState);
    stateMachine->AddState(annoyingState);

    // Transition: Wander -> Annoying (when object is nearby)
    stateMachine->AddTransition(new StateTransition(
        wanderState,
        annoyingState,
        [&](void) -> bool {
            return IsObjectNearby(targetObject, DETECTION_RANGE) && wanderTimer >= 10.0f;
        }
    ));

    // Transition: Annoying -> Wander (after timer expires)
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

	// std::cout << "Wander Timer: " << wanderTimer << std::endl;

    /*if (!hasWaypoint) {
		std::cout << "No Waypoint" << std::endl;
    }*/

    // Update pathfinding periodically
    pathUpdateTimer += dt;
    if (pathUpdateTimer >= PATH_UPDATE_INTERVAL) {
        pathUpdateTimer = 0.0f;

        // Get a new random wander point every so often
        if (wanderTimer >= wanderDuration) {
            wanderTimer = 0.0f;
            wanderDuration = MIN_WANDER_TIME + (rand() % (int)(MAX_WANDER_TIME - MIN_WANDER_TIME));
			std::cout << "Timer" << wanderTimer << std::endl;

            Vector3 randomPoint = GetRandomWanderPoint();
            currentPath.Clear();

            if (navGrid->FindPath(GetTransform().GetPosition(), randomPoint, currentPath)) {
                hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

                // NEW SAFETY CHECK
                if (!hasWaypoint || !IsValidPosition(currentWaypoint)) {
                    hasWaypoint = false;
                    currentPath.Clear();
                }
            }
        }
    }

    // Move along path
    if (hasWaypoint) {
        UpdatePathfinding(dt);
    }
}

void AngryGoose::AnnoyingBehavior(float dt) {
    annoyingTimer += dt;

	// std::cout << "Annoying Timer: " << annoyingTimer << std::endl;

    if (!targetObject) {
        annoyingTimer = ANNOYING_DURATION;
        return;
    }

    // Try to grab object if close enough and not already holding
    if (!heldObject && IsObjectNearby(targetObject, GRAB_RANGE)) {
        GrabObject();
    }

    // If holding object, just move randomly to annoy player
    if (heldObject) {
        // Move in random directions while holding
        Vector3 randomDir = Vector3(
            (rand() % 200 - 100) / 100.0f,
            0,
            (rand() % 200 - 100) / 100.0f
        );
        GetPhysicsObject()->AddForce(randomDir * MOVEMENT_FORCE * 2.0f);
    }
    else {
        // Chase the object
        pathUpdateTimer += dt;
        if (pathUpdateTimer >= PATH_UPDATE_INTERVAL) {
            pathUpdateTimer = 0.0f;
            currentPath.Clear();

            if (navGrid->FindPath(GetTransform().GetPosition(), targetObject->GetTransform().GetPosition(), currentPath)) {
                hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
            }
        }

        if (hasWaypoint) {
            UpdatePathfinding(dt);
        }
    }

    // Release object when timer expires
    if (annoyingTimer >= ANNOYING_DURATION) {
        if (heldObject) {
            ReleaseObject();
        }
    }
    if (annoyingTimer > ANNOYING_DURATION +1.0f) {
        annoyingTimer = 0.0f;
	}
}

void AngryGoose::UpdatePathfinding(float dt) {
    if (!hasWaypoint) return;

    Vector3 currentPos = GetTransform().GetPosition();

    if (!IsValidPosition(currentPos)) {
        // Goose is outside bounds: stop movement and reset path
        hasWaypoint = false;
        currentPath.Clear();
        return;
    }

    Vector3 direction = currentWaypoint - currentPos;
    direction.y = 0;  // Keep movement horizontal

    float distance = sqrt(direction.x * direction.x + direction.z * direction.z);

    // Switch to next waypoint if close enough
    if (distance < 1.5f) {  // tighter tolerance for more accurate stopping
        hasWaypoint = currentPath.PopWaypoint(currentWaypoint);

        // Safety check for new waypoint
        if (hasWaypoint && !IsValidPosition(currentWaypoint)) {
            hasWaypoint = false;
            currentPath.Clear();
        }
    }
    else {
        Vector3 lookAheadTarget = GetLookAheadWaypoint();
        if (!IsValidPosition(lookAheadTarget)) {
            // Target is invalid, stop movement and pick a new wander point
            hasWaypoint = false;
            currentPath.Clear();
        }
        else {
            MoveTowardsTarget(lookAheadTarget, dt, distance);
        }
    }
}


void AngryGoose::MoveTowardsTarget(const Vector3& target, float dt, float distance) {
    if (!IsValidPosition(target)) return;

    Vector3 direction = target - GetTransform().GetPosition();
    direction.y = 0;
    float length = sqrt(direction.x * direction.x + direction.z * direction.z);
    if (length < 0.01f) return;

    direction = direction / length; // normalize
    float forceMultiplier = distance < 5.0f ? distance / 5.0f : 1.0f;
    GetPhysicsObject()->AddForce(direction * MOVEMENT_FORCE * forceMultiplier);
}


Vector3 AngryGoose::GetRandomWanderPoint() {
    // Generate random point within reasonable bounds
    float x = (rand() % 150) - 75.0f;  // Range: -75 to 75
    float z = (rand() % 150) - 75.0f;
    return Vector3(x, 0, z);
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
        return;
    }

    if (!hasWaypoint || !IsValidPosition(currentWaypoint)) {
		return;
    }

    Vector3 goosePos = GetTransform().GetPosition();

    if (!IsValidPosition(goosePos)) {
		return;
    }

    // Draw line from goose position to current waypoint (bright orange)
    if (hasWaypoint) {
        Debug::DrawLine(goosePos, currentWaypoint, Vector4(1, 0.5f, 0, 1), 0.0f);

        // Draw vertical marker at current waypoint
        Debug::DrawLine(currentWaypoint, currentWaypoint + Vector3(0, 3, 0), Vector4(1, 0.5f, 0, 1), 0.0f);
    }

    // Copy the current path to preserve it while we iterate
    NavigationPath tempPath = currentPath;
    std::vector<Vector3> pathWaypoints;

    // Collect all remaining waypoints
    Vector3 waypoint;
    while (tempPath.PopWaypoint(waypoint)) {
        pathWaypoints.push_back(waypoint);
    }

    // Draw lines between consecutive waypoints (yellow)
    if (hasWaypoint && !pathWaypoints.empty()) {
        // Line from current waypoint to first remaining waypoint
        Debug::DrawLine(currentWaypoint, pathWaypoints[0], Vector4(1, 1, 0, 1), 0.0f);
    }

    for (size_t i = 0; i < pathWaypoints.size() - 1; ++i) {
        Debug::DrawLine(pathWaypoints[i], pathWaypoints[i + 1], Vector4(1, 1, 0, 1), 0.0f);

        // Draw small vertical markers at each waypoint
        Debug::DrawLine(pathWaypoints[i], pathWaypoints[i] + Vector3(0, 2, 0), Vector4(1, 1, 0, 0.5f), 0.0f);
    }

    // Draw final waypoint marker
    if (!pathWaypoints.empty()) {
        Vector3 finalWaypoint = pathWaypoints.back();
        Debug::DrawLine(finalWaypoint, finalWaypoint + Vector3(0, 2, 0), Vector4(1, 1, 0, 0.5f), 0.0f);
    }
}

void AngryGoose::SetDebugPathVisible(bool visible) {
    showDebugPath = visible;
}

Vector3 AngryGoose::GetLookAheadWaypoint() {
    if (!hasWaypoint) return currentWaypoint;

    Vector3 goosePos = GetTransform().GetPosition();
    Vector3 target = currentWaypoint;

    if (!IsValidPosition(goosePos)) return target;

    NavigationPath tempPath = currentPath;
    Vector3 nextWaypoint;
    float accumulatedDistance = 0.0f;
    Vector3 lastPoint = goosePos;

    // Step along remaining waypoints until we reach look-ahead distance
    while (tempPath.PopWaypoint(nextWaypoint)) {
        if (!IsValidPosition(nextWaypoint)) continue; // skip invalid waypoints

        Vector3 dir = nextWaypoint - lastPoint;
        dir.y = 0;
        float segmentLength = sqrt(dir.x * dir.x + dir.z * dir.z);

        if (accumulatedDistance + segmentLength >= LOOK_AHEAD_DISTANCE) {
            float remaining = LOOK_AHEAD_DISTANCE - accumulatedDistance;

            // Manually normalize 'dir'
            if (segmentLength > 0.0001f) {
                Vector3 normalizedDir = dir / segmentLength;
                target = lastPoint + normalizedDir * remaining;
            }
            else {
                target = nextWaypoint;
            }

            // Clamp to safe bounds
            target.x = std::clamp(target.x, -9999.0f, 9999.0f);
            target.y = 0;
            target.z = std::clamp(target.z, -9999.0f, 9999.0f);

            return target;
        }

        accumulatedDistance += segmentLength;
        lastPoint = nextWaypoint;
    }

    // Path shorter than look-ahead distance
    target = lastPoint;
    return target;
}


