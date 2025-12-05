#pragma once
#include "GameObject.h"
#include "NavigationGrid.h"
#include "NavigationPath.h"
#include "StateMachine.h"

namespace NCL {
    namespace CSC8503 {
        class GameWorld;
        class PositionConstraint;

        class AngryGoose : public GameObject {
        public:
            AngryGoose(NavigationGrid* grid, GameObject* target, GameWorld* world);
            ~AngryGoose();

            virtual void Update(float dt);

        protected:
            // State machine functions
            void WanderBehavior(float dt);
            void AnnoyingBehavior(float dt);

            // Helper functions
            void UpdatePathfinding(float dt);
            void MoveTowardsTarget(const Vector3& target, float dt);
            Vector3 GetRandomWanderPoint();
            bool IsObjectNearby(GameObject* obj, float range);
            void GrabObject();
            void ReleaseObject();

            // State machine
            StateMachine* stateMachine;
            State* wanderState;
            State* annoyingState;

            // Navigation
            NavigationGrid* navGrid;
            NavigationPath currentPath;
            Vector3 currentWaypoint;
            bool hasWaypoint;
            float pathUpdateTimer;

            // References
            GameObject* targetObject;  // The carry object
            GameWorld* gameWorld;
            GameObject* heldObject;
            PositionConstraint* holdConstraint;

            // Timers and state tracking
            float annoyingTimer;
            float wanderTimer;
            float wanderDuration;
            const float ANNOYING_DURATION = 6.0f;
            const float MIN_WANDER_TIME = 10.0f;
            const float MAX_WANDER_TIME = 25.0f;
            const float DETECTION_RANGE = 30.0f;
            const float GRAB_RANGE = 5.0f;
            const float MOVEMENT_FORCE = 500.0f;
            const float PATH_UPDATE_INTERVAL = 0.5f;
        };
    }
}