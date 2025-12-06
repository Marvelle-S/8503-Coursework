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

EnemyCourier::EnemyCourier(NavigationGrid* grid, GameObject* player, GameWorld* world)
    : GameObject(), navGrid(grid), playerObject(player), gameWorld(world) {

    hasWaypoint = false;
    pathUpdateTimer = 0.0f;
    currentPatrolIndex = 0;
    collisionTimer = 0.0f;
    chaseTimer = 0.0f;

    // Patrol points
    patrolPoints = {
        Vector3(30, 0, 30),
        Vector3(-30, 0, 30),
        Vector3(-30, 0, -30),
        Vector3(30, 0, -30)
    };

    // Initialize state machine
    stateMachine = new StateMachine();

    patrolState = new State([&](float dt) { PatrolBehavior(dt); });
    chaseState = new State([&](float dt) { ChaseBehavior(dt); });

    stateMachine->AddState(patrolState);
    stateMachine->AddState(chaseState);

    // Transition: Patrol -> Chase if player nearby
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

    // Transition: Chase -> Patrol after chase duration
    stateMachine->AddTransition(new StateTransition(
        chaseState,
        patrolState,
        [&]() { return chaseTimer >= CHASE_DURATION; }
    ));

    // Start at first patrol point
    if (!patrolPoints.empty()) {
        Vector3 startPoint = patrolPoints[0];
        if (navGrid->FindPath(GetTransform().GetPosition(), startPoint, currentPath)) {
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

    // Check collision with player
    if (playerObject && collisionTimer >= COLLISION_COOLDOWN) {
        Vector3 diff = playerObject->GetTransform().GetPosition() - GetTransform().GetPosition();
        float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (distance < COLLISION_RANGE) {
            OnCollisionWithPlayer(playerObject);
        }
    }

    // Optional debug path
    if (showDebugPath) {
        DrawDebugPath();
    }
}

// === PATROL BEHAVIOR ===
void EnemyCourier::PatrolBehavior(float dt) {
    pathUpdateTimer += dt;

	// std::cout << "Patrolling..." << std::endl;

    if (pathUpdateTimer >= PATH_UPDATE_INTERVAL) {
        pathUpdateTimer = 0.0f;

        if (!hasWaypoint) {
            Vector3 targetPoint = GetNextPatrolPoint();
            currentPath.Clear();
            if (navGrid->FindPath(GetTransform().GetPosition(), targetPoint, currentPath)) {
                hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
            }
        }
    }

    if (hasWaypoint) {
        UpdatePathfinding(dt);
    }
}

// === CHASE BEHAVIOR ===
void EnemyCourier::ChaseBehavior(float dt) {
    chaseTimer += dt;
    pathUpdateTimer += dt;

	// std::cout << "Chasing Player!" << std::endl;

    if (pathUpdateTimer >= PATH_UPDATE_INTERVAL) {
        pathUpdateTimer = 0.0f;
        currentPath.Clear();
        if (playerObject && navGrid->FindPath(GetTransform().GetPosition(), playerObject->GetTransform().GetPosition(), currentPath)) {
            hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
        }
    }

    if (hasWaypoint) {
        UpdatePathfinding(dt);
    }
}

// === PATHFINDING ===
void EnemyCourier::UpdatePathfinding(float dt) {
    if (!hasWaypoint) return;

    Vector3 currentPos = GetTransform().GetPosition();
    Vector3 direction = currentWaypoint - currentPos;
    direction.y = 0;

    float distance = sqrt(direction.x * direction.x + direction.z * direction.z);

    // Switch to next waypoint if close
    if (distance < 2.0f) { // smaller tolerance for smoother stops
        hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
    }
    else {
        // Smooth movement: look ahead along path
        Vector3 lookAheadTarget = GetLookAheadWaypoint();
        MoveTowardsTarget(lookAheadTarget, dt);
    }
}


void EnemyCourier::MoveTowardsTarget(const Vector3& target, float dt) {
    Vector3 direction = target - GetTransform().GetPosition();
    direction.y = 0;

    float distance = sqrt(direction.x * direction.x + direction.z * direction.z);
    if (distance < 0.01f) return;

    direction = direction / distance; // normalize

    // Reduce force as we approach waypoint
    float forceMultiplier = 1.0f;
    const float slowRadius = 5.0f;
    if (distance < slowRadius) {
        forceMultiplier = distance / slowRadius;
    }

    GetPhysicsObject()->AddForce(direction * MOVEMENT_FORCE * forceMultiplier);
}



// === PATROL POINT MANAGEMENT ===
Vector3 EnemyCourier::GetNextPatrolPoint() {
    if (patrolPoints.empty()) return Vector3(0, 0, 0);
    currentPatrolIndex = (currentPatrolIndex + 1) % patrolPoints.size();
    return patrolPoints[currentPatrolIndex];
}

// === PLAYER DETECTION ===
bool EnemyCourier::IsPlayerNearby(float range) {
    if (!playerObject) return false;
    Vector3 diff = playerObject->GetTransform().GetPosition() - GetTransform().GetPosition();
    float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    return distance < range;
}

// === COLLISION ===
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
		std::cout << "EnemyCourier collided with player, applying force!" << std::endl;
    }

    collisionTimer = 0.0f;
}

// === DEBUG DRAWING ===
void EnemyCourier::DrawDebugPath() {
    if (!GetRenderObject()) {
        return;
    }

    Vector3 courierPos = GetTransform().GetPosition();
    if (hasWaypoint) {
        Debug::DrawLine(courierPos, currentWaypoint, Vector4(1, 0, 0, 1), 0.0f);
        Debug::DrawLine(currentWaypoint, currentWaypoint + Vector3(0, 3, 0), Vector4(1, 0, 0, 1), 0.0f);
    }

    NavigationPath tempPath = currentPath;
    Vector3 waypoint;
    while (tempPath.PopWaypoint(waypoint)) {
        Debug::DrawLine(courierPos, waypoint, Vector4(1, 0, 1, 1), 0.0f);
        courierPos = waypoint;
    }

    // Draw patrol points as cyan
    for (size_t i = 0; i < patrolPoints.size(); ++i) {
        Vector3 patrolPoint = patrolPoints[i];
        Vector3 top = patrolPoint + Vector3(0, 5, 0);

        if (i == (size_t)currentPatrolIndex) {
            Debug::DrawLine(patrolPoint, top, Vector4(0, 1, 1, 1), 0.0f);
            Debug::DrawLine(patrolPoint + Vector3(-1, 0, 0), patrolPoint + Vector3(1, 0, 0), Vector4(0, 1, 1, 1), 0.0f);
            Debug::DrawLine(patrolPoint + Vector3(0, 0, -1), patrolPoint + Vector3(0, 0, 1), Vector4(0, 1, 1, 1), 0.0f);
        }
        else {
            Debug::DrawLine(patrolPoint, top, Vector4(0, 1, 1, 0.5f), 0.0f);
        }
    }
}

void EnemyCourier::SetDebugPathVisible(bool visible) {
    showDebugPath = visible;
}

Vector3 EnemyCourier::GetLookAheadWaypoint() {
    if (!hasWaypoint) return currentWaypoint;

    Vector3 startPos = GetTransform().GetPosition();
    Vector3 target = currentWaypoint;

    NavigationPath tempPath = currentPath;
    Vector3 nextWaypoint;
    float accumulatedDistance = 0.0f;
    Vector3 lastPoint = startPos;

    // Step along remaining waypoints until we reach look-ahead distance
    while (tempPath.PopWaypoint(nextWaypoint)) {
        Vector3 dir = nextWaypoint - lastPoint;
        dir.y = 0;
        float segmentLength = sqrt(dir.x * dir.x + dir.z * dir.z);

        if (segmentLength < 0.001f) { // skip tiny segments
            lastPoint = nextWaypoint;
            continue;
        }

        if (accumulatedDistance + segmentLength >= LOOK_AHEAD_DISTANCE) {
            float remaining = LOOK_AHEAD_DISTANCE - accumulatedDistance;
            Vector3 normalizedDir = dir / segmentLength;
            target = lastPoint + normalizedDir * remaining;
            return target;
        }

        accumulatedDistance += segmentLength;
        lastPoint = nextWaypoint;
    }

    // If path shorter than look-ahead distance, aim at final waypoint
    target = lastPoint;
    return target;
}
