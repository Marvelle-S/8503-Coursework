#pragma once
#include "GameObject.h"
#include "NavigationGrid.h"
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

        // Moving obstacle that patrols in a circle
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

        // Collectible ball that gives score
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

        // Multiplier zone that player must stand in and interact with
        class MultiplierZone : public GameObject {
        public:
            MultiplierZone(float multiplier);
            ~MultiplierZone();

            virtual void Update(float dt) override;

            bool IsPlayerInZone(GameObject* player);
            void StartInteraction();
            void StopInteraction();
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

        // Manager class for all sub-objectives
        class SubObjectiveManager {
        public:
            SubObjectiveManager(GameWorld* world, NavigationGrid* navGrid, GameObject* player);
            ~SubObjectiveManager();

            void Update(float dt);
            void Cleanup();

            // Spawning functions (now take mesh and material parameters)
            void SpawnMovingObstacles(int count, Rendering::Mesh* mesh, GameTechMaterial& material);
            void SpawnCollectibleBalls(int count, Rendering::Mesh* mesh, GameTechMaterial& material);
            void SpawnMultiplierZone(Rendering::Mesh* mesh, GameTechMaterial& material);

            // Player interaction
            void CheckCollectibles();
            void CheckMultiplierInteraction(bool interactPressed, bool isCarryingObject);

            // Score management
            int GetCurrentScore() const { return currentScore; }
            void AddScore(int points);
            float GetCurrentMultiplier() const { return currentMultiplier; }

            // Getters
            int GetCollectiblesRemaining() const;
            bool HasActiveMultiplierZone() const;

            // For spawning zones dynamically (pass meshes when needed)
            void SetMeshReferences(Rendering::Mesh* cube, GameTechMaterial& glass);

        protected:
            GameWorld* gameWorld;
            NavigationGrid* navGrid;
            GameObject* playerObject;

            std::vector<MovingObstacle*> obstacles;
            std::vector<CollectibleBall*> collectibles;
            MultiplierZone* activeMultiplierZone;
            std::vector<MultiplierZone*> completedZones;
            std::vector<CollectibleBall*> collectedBalls;

            int currentScore;
            float currentMultiplier;
            float multiplierZoneSpawnTimer;
            const float MULTIPLIER_SPAWN_INTERVAL = 15.0f;

            // Cached mesh references for dynamic spawning
            Rendering::Mesh* cachedCubeMesh;
            GameTechMaterial* cachedGlassMaterial;

            // Helper functions
            Vector3 GetRandomNavGridPosition();
            bool IsPositionClear(const Vector3& position, float clearanceRadius);
        };
    }
}