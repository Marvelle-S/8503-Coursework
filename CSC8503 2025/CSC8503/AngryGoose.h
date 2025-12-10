#pragma once
#include "GameObject.h"
#include "NavigationGrid.h"
#include "NavigationPath.h"
#include "StateMachine.h"
#include "Debug.h"

namespace NCL {
    namespace CSC8503 {
        class GameWorld;
        class PositionConstraint;

        class AngryGoose : public GameObject {
        public:
            AngryGoose(NavigationGrid* grid, GameObject* target, GameWorld* world);
            ~AngryGoose();

            virtual void Update(float dt);

            // Move these methods to public so they are accessible
            void DrawDebugPath();
            void SetDebugPathVisible(bool visible);
            bool IsDebugPathVisible() const { return showDebugPath; }

            void ReleaseObject();

        protected:
            // State machine functions
            void WanderBehavior(float dt);
            void AnnoyingBehavior(float dt);

            // Helper functions
            void UpdatePathfinding(float dt);
            void MoveTowardsTarget(const Vector3& target, float dt, float distance);
            Vector3 GetRandomWanderPoint();
            bool IsObjectNearby(GameObject* obj, float range);
            void GrabObject();
            

            Vector3 GetLookAheadWaypoint();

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
            bool showDebugPath;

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
            const float MIN_WANDER_TIME = 20.0f;
            const float MAX_WANDER_TIME = 45.0f;
            const float DETECTION_RANGE = 50.0f;
            const float GRAB_RANGE = 10.0f;
            const float MOVEMENT_FORCE = 25.0f;
            const float PATH_UPDATE_INTERVAL = 0.5f;
            const float LOOK_AHEAD_DISTANCE = 15.0f;
        };
    }
}