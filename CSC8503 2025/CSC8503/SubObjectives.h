#pragma once
#include "GameObject.h"
#include "NavigationGrid.h"
#include "NavigationMesh.h"
#include "RenderObject.h"
#include "AABBVolume.h"
#include "SphereVolume.h"
#include <vector>

namespace NCL {
    namespace Rendering {
        class Mesh;
    }

    namespace CSC8503 {
        class GameWorld;

        class MovingObstacle : public GameObject {
        public:
            MovingObstacle(const Vector3& center, float radius, float speed);
            ~MovingObstacle();

            virtual void Update(float dt) override;

        protected:
            Vector3 circleCenter;
            float circleRadius;
            float rotationSpeed;
            float currentAngle;
        };

        class CollectibleBall : public GameObject {
        public:
            CollectibleBall(int scoreValue);
            ~CollectibleBall();

            int GetScoreValue() const { return scoreValue; }
            bool IsCollected() const { return collected; }
            void Collect();

        protected:
            int scoreValue;
            bool collected;
        };

        class MultiplierZone : public GameObject {
        public:
            MultiplierZone(float multiplier);
            ~MultiplierZone();

            virtual void Update(float dt) override;

            bool IsPlayerInZone(GameObject* player);
            void StartInteraction();
            void StopInteraction();
            bool IsInteracting() const { return isInteracting; }
            float GetProgress() const { return interactionProgress; }
            bool IsCompleted() const { return completed; }
            float GetMultiplier() const { return scoreMultiplier; }
            float GetInteractionProgress() const { return interactionProgress / interactionDuration; }

        protected:
            float scoreMultiplier;
            float interactionProgress;
            float interactionDuration;
            bool isInteracting;
            bool completed;
        };

        class SubObjectiveManager {
        public:
            // CHANGED: Now takes NavigationMesh instead of NavigationGrid
            SubObjectiveManager(GameWorld* world, NavigationMesh* navMesh, GameObject* player);
            ~SubObjectiveManager();

            MultiplierZone* activeMultiplierZone;

            void Update(float dt);
            void Cleanup();

            void SpawnMovingObstacles(int count, Rendering::Mesh* mesh, GameTechMaterial& material);
            void SpawnCollectibleBalls(int count, Rendering::Mesh* mesh, GameTechMaterial& material);
            void SpawnMultiplierZone(Rendering::Mesh* mesh, GameTechMaterial& material);

            void CheckCollectibles();
            void CheckMultiplierInteraction(bool interactPressed, bool isCarryingObject);

            int GetCurrentScore() const { return currentScore; }
            void AddScore(int points);
            float GetCurrentMultiplier() const { return currentMultiplier; }

            int GetCollectiblesRemaining() const;
            bool HasActiveMultiplierZone() const;

            void SetMeshReferences(Rendering::Mesh* cube, GameTechMaterial& glass);
            void SetPlayer2(GameObject* player2);
            void SetScore(int score) { currentScore = score; }
            void SetMultiplier(float multiplier) { currentMultiplier = multiplier; }

        protected:
            GameWorld* gameWorld;
            NavigationMesh* navMesh;  // CHANGED: Using NavigationMesh
            GameObject* playerObject;
            GameObject* player2Object;

            std::vector<MovingObstacle*> obstacles;
            std::vector<CollectibleBall*> collectibles;
            std::vector<MultiplierZone*> completedZones;
            std::vector<CollectibleBall*> collectedBalls;

            int currentScore;
            float currentMultiplier;
            float multiplierZoneSpawnTimer;
            const float MULTIPLIER_SPAWN_INTERVAL = 15.0f;

            Rendering::Mesh* cachedCubeMesh;
            GameTechMaterial* cachedGlassMaterial;

            // CHANGED: New method to get random position from NavMesh
            Vector3 GetRandomNavMeshPosition();
            bool IsPositionClear(const Vector3& position, float clearanceRadius);
        };
    }
}