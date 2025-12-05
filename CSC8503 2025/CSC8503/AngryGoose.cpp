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
            return IsObjectNearby(targetObject, DETECTION_RANGE);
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
}

void AngryGoose::WanderBehavior(float dt) {
    wanderTimer += dt;

    if (!hasWaypoint) {
		std::cout << "No Waypoint" << std::endl;
    }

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
        GetPhysicsObject()->AddForce(randomDir * MOVEMENT_FORCE * 0.5f);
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
        annoyingTimer = 0.0f;
    }
}

void AngryGoose::UpdatePathfinding(float dt) {
    if (!hasWaypoint) return;

    Vector3 currentPos = GetTransform().GetPosition();
    Vector3 direction = currentWaypoint - currentPos;
    direction.y = 0;  // Keep movement horizontal

    float distance = sqrt(direction.x * direction.x + direction.z * direction.z);

    // Reached waypoint
    if (distance < 2.0f) {
        hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
    }
    else {
        // Move towards waypoint
        MoveTowardsTarget(currentWaypoint, dt);
    }
}

void AngryGoose::MoveTowardsTarget(const Vector3& target, float dt) {
    Vector3 direction = target - GetTransform().GetPosition();
    direction.y = 0;

    float length = sqrt(direction.x * direction.x + direction.z * direction.z);
    if (length > 0.01f) {
        direction = direction / length;  // Normalize
        GetPhysicsObject()->AddForce(direction * MOVEMENT_FORCE);
    }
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