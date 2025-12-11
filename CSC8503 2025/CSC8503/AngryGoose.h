#pragma once
#include "GameObject.h"
#include "NavigationMap.h"
#include "NavigationPath.h"
#include "StateMachine.h"
#include "Debug.h"

namespace NCL {
    namespace CSC8503 {
        class GameWorld;
        class PositionConstraint;

        class AngryGoose : public GameObject {
        public:
            AngryGoose(NavigationMap* nav, GameObject* target, GameWorld* world);
            ~AngryGoose();

            virtual void Update(float dt);

            void DrawDebugPath();
            void SetDebugPathVisible(bool visible);
            bool IsDebugPathVisible() const { return showDebugPath; }

            void ReleaseObject();

        protected:
            void WanderBehavior(float dt);
            void AnnoyingBehavior(float dt);
            void UpdatePathfinding(float dt);
            void MoveTowardsTarget(const Vector3& target, float dt, float distance);
            void UpdateRotation(const Vector3& direction, float dt);
            Vector3 GetRandomWanderPoint();
            bool IsObjectNearby(GameObject* obj, float range);
            void GrabObject();
			void CheckIfStuck(float dt);

            
            StateMachine* stateMachine;
            State* wanderState;
            State* annoyingState;

            NavigationMap* navMap;
            NavigationPath currentPath;
            Vector3 currentWaypoint;
            bool hasWaypoint;
            float pathUpdateTimer;
            bool showDebugPath;

            GameObject* targetObject;
            GameWorld* gameWorld;
            GameObject* heldObject;
            PositionConstraint* holdConstraint;

            float annoyingTimer;
            float wanderTimer;
            float wanderDuration;
			float stuckTimer;
			Vector3 lastPosition;
			float cooldownTimer;

			// Basically just asked gpt what parameters to use for an angry goose AI
            const float ANNOYING_DURATION = 6.0f;
            const float MIN_WANDER_TIME = 20.0f;
            const float MAX_WANDER_TIME = 45.0f;
            const float DETECTION_RANGE = 20.0f;
            const float GRAB_RANGE = 10.0f;
            const float MOVEMENT_FORCE = 15.0f;
            const float PATH_UPDATE_INTERVAL = 0.5f;
            const float ROTATION_SPEED = 5.0f;
			const float STUCK_THRESHOLD = 3.0f;
            const float GRAB_COOLDOWN = 5.0f;
			const float ANNOYING_DURATION_AFTER_GRAB = 10.0f;
        };
    }
}