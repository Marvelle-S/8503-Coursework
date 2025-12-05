#pragma once
#include "GameObject.h"
#include "NavigationGrid.h"
#include "NavigationPath.h"
#include <vector>
#include "StateMachine.h"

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

            // Make these methods public so they are accessible
            void DrawDebugPath();
            void SetDebugPathVisible(bool visible);
            bool IsDebugPathVisible() const { return showDebugPath; }

        protected:
            void PatrolBehavior(float dt);
			void ChaseBehavior(float dt);
            void UpdatePathfinding(float dt);
            void MoveTowardsTarget(const Vector3& target, float dt);
            Vector3 GetNextPatrolPoint();
            bool IsPlayerNearby(float range);
            Vector3 GetLookAheadWaypoint();

            // Navigation
            NavigationGrid* navGrid;
            NavigationPath currentPath;
            Vector3 currentWaypoint;
            bool hasWaypoint;
            float pathUpdateTimer;
            bool showDebugPath;

            // References
            GameObject* playerObject;
            GameWorld* gameWorld;

            // Patrol points
            std::vector<Vector3> patrolPoints;
            int currentPatrolIndex;

            // Constants
            const float MOVEMENT_FORCE = 70.0f;  // Slower than goose
            const float COLLISION_FORCE = 50000.0f;  // MASSIVE force on collision
            const float DETECTION_RANGE = 40.0f;
            const float PATH_UPDATE_INTERVAL = 1.0f;  // Update less frequently
            const float COLLISION_COOLDOWN = 1.0f;
            const float LOOK_AHEAD_DISTANCE = 10.0f;

            float collisionTimer;

			float chaseTimer;
			StateMachine* stateMachine;
			State* patrolState;
			State* chaseState;
			const float CHASE_DURATION = 10.0f;
            float COLLISION_RANGE = 25.0f;

        };
    }
}