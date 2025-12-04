#include "EnemyCourier.h"
#include "PhysicsObject.h"
#include "GameWorld.h"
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

    // Set up patrol points (you can customize these)
    patrolPoints.push_back(Vector3(30, 0, 30));
    patrolPoints.push_back(Vector3(-30, 0, 30));
    patrolPoints.push_back(Vector3(-30, 0, -30));
    patrolPoints.push_back(Vector3(30, 0, -30));

    // Start with first patrol point
    if (!patrolPoints.empty()) {
        Vector3 startPoint = patrolPoints[0];
        if (navGrid->FindPath(GetTransform().GetPosition(), startPoint, currentPath)) {
            hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
        }
    }
}

EnemyCourier::~EnemyCourier() {
    // Nothing to clean up
}

void EnemyCourier::Update(float dt) {
    collisionTimer += dt;
    PatrolBehavior(dt);

    // Check for collision with player using distance
    if (playerObject && collisionTimer >= COLLISION_COOLDOWN) {
        Vector3 diff = playerObject->GetTransform().GetPosition() - GetTransform().GetPosition();
        float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);

        // Collision detection range (sum of radii + small buffer)
        float collisionRange = 3.0f;  // Adjust based on your collision volumes

        if (distance < collisionRange) {
            OnCollisionWithPlayer(playerObject);
        }
    }
}

void EnemyCourier::PatrolBehavior(float dt) {
    pathUpdateTimer += dt;

    // Update path periodically
    if (pathUpdateTimer >= PATH_UPDATE_INTERVAL) {
        pathUpdateTimer = 0.0f;

        // Check if reached current patrol point
        if (!hasWaypoint) {
            // Move to next patrol point
            Vector3 targetPoint = GetNextPatrolPoint();
            currentPath.Clear();

            if (navGrid->FindPath(GetTransform().GetPosition(), targetPoint, currentPath)) {
                hasWaypoint = currentPath.PopWaypoint(currentWaypoint);
            }
        }
    }

    // Move along path
    if (hasWaypoint) {
        UpdatePathfinding(dt);
    }
}

void EnemyCourier::UpdatePathfinding(float dt) {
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

void EnemyCourier::MoveTowardsTarget(const Vector3& target, float dt) {
    Vector3 direction = target - GetTransform().GetPosition();
    direction.y = 0;

    float length = sqrt(direction.x * direction.x + direction.z * direction.z);
    if (length > 0.01f) {
        direction = direction / length;  // Normalize
        GetPhysicsObject()->AddForce(direction * MOVEMENT_FORCE);
    }
}

Vector3 EnemyCourier::GetNextPatrolPoint() {
    if (patrolPoints.empty()) {
        return Vector3(0, 0, 0);
    }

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

    // Calculate direction from courier to player
    Vector3 direction = player->GetTransform().GetPosition() - GetTransform().GetPosition();
    direction.y = 0;  // Keep force horizontal

    float length = sqrt(direction.x * direction.x + direction.z * direction.z);
    if (length > 0.01f) {
        direction = direction / length;  // Normalize

        // Apply MASSIVE force to player
        player->GetPhysicsObject()->AddForce(direction * COLLISION_FORCE);

        // Apply small counter-force to courier (physics reaction)
        GetPhysicsObject()->AddForce(-direction * (COLLISION_FORCE * 0.1f));
    }

    collisionTimer = 0.0f;  // Reset cooldown
}