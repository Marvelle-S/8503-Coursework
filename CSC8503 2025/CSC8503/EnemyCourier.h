#pragma once
#include "GameObject.h"
#include "NavigationGrid.h"
#include "NavigationPath.h"
#include <vector>

namespace NCL {
    namespace CSC8503 {
        class GameWorld;

        class EnemyCourier : public GameObject {
        public:
            EnemyCourier(NavigationGrid* grid, GameObject* player, GameWorld* world);
            ~EnemyCourier();

            virtual void Update(float dt);

            // Called when collision is detected
            void OnCollisionWithPlayer(GameObject* player);

        protected:
            void PatrolBehavior(float dt);
            void UpdatePathfinding(float dt);
            void MoveTowardsTarget(const Vector3& target, float dt);
            Vector3 GetNextPatrolPoint();
            bool IsPlayerNearby(float range);

            // Navigation
            NavigationGrid* navGrid;
            NavigationPath currentPath;
            Vector3 currentWaypoint;
            bool hasWaypoint;
            float pathUpdateTimer;

            // References
            GameObject* playerObject;
            GameWorld* gameWorld;

            // Patrol points
            std::vector<Vector3> patrolPoints;
            int currentPatrolIndex;

            // Constants
            const float MOVEMENT_FORCE = 30.0f;  // Slower than goose
            const float COLLISION_FORCE = 50000.0f;  // MASSIVE force on collision
            const float DETECTION_RANGE = 20.0f;
            const float PATH_UPDATE_INTERVAL = 1.0f;  // Update less frequently
            const float COLLISION_COOLDOWN = 1.0f;

            float collisionTimer;
        };
    }
}