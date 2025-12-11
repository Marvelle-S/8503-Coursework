#pragma once
#include "GameObject.h"
#include "NavigationMap.h"
#include "NavigationPath.h"
#include <vector>
#include "StateMachine.h"

namespace NCL {
    namespace CSC8503 {
        class GameWorld;

        class EnemyCourier : public GameObject {
        public:
            EnemyCourier(NavigationMap* nav, GameObject* player, GameWorld* world);
            ~EnemyCourier();

            virtual void Update(float dt);

            void OnCollisionWithPlayer(GameObject* player);

            void DrawDebugPath();
            void SetDebugPathVisible(bool visible);
            bool IsDebugPathVisible() const { return showDebugPath; }

        protected:
            void PatrolBehavior(float dt);
            void ChaseBehavior(float dt);
            void UpdatePathfinding(float dt);
            void MoveTowardsTarget(const Vector3& target, float dt, float distance);
            void UpdateRotation(const Vector3& direction, float dt);
            Vector3 GetNextPatrolPoint();
            bool IsPlayerNearby(float range);
            void CheckIfStuck(float dt);
            
            NavigationMap* navMap;
            NavigationPath currentPath;
            Vector3 currentWaypoint;
            bool hasWaypoint;
            float pathUpdateTimer;
            bool showDebugPath;
            float stuckTimer;
            Vector3 lastPosition;

            GameObject* playerObject;
            GameWorld* gameWorld;

            std::vector<Vector3> patrolPoints;
            int currentPatrolIndex;

            const float MOVEMENT_FORCE = 10.0f;
            const float COLLISION_FORCE = 10000.0f;
            const float DETECTION_RANGE = 25.0f;
            const float PATH_UPDATE_INTERVAL = 1.0f;
            const float COLLISION_COOLDOWN = 1.0f;
            const float ROTATION_SPEED = 5.0f;

            float collisionTimer;
            float chaseTimer;
            StateMachine* stateMachine;
            State* patrolState;
            State* chaseState;
            const float CHASE_DURATION = 10.0f;
            float COLLISION_RANGE = 5.0f;
            const float STUCK_THRESHOLD = 10.0f;
        };
    }
}