#pragma once
#include "RenderObject.h"
#include "StateGameObject.h"
#include "SubObjectives.h"
#include "MultiplayerGameManager.h"
#include "HighScoreManager.h"

namespace NCL {
    class Controller;

    namespace Rendering {
        class Mesh;
        class Texture;
        class Shader;
    }
    namespace CSC8503 {
        class GameTechRendererInterface;
        class PhysicsSystem;
        class GameWorld;
        class GameObject;
        class PositionConstraint;

        class NavigationGrid;
        class AngryGoose;
        class EnemyCourier;

        class TutorialGame {
        public:
            TutorialGame(GameWorld& gameWorld, GameTechRendererInterface& renderer, PhysicsSystem& physics);
            ~TutorialGame();

            virtual void UpdateGame(float dt);

            void InitializeMultiplayer(MultiplayerGameManager::GameMode mode, const std::string& ip = "");
            GameObject* AddPlayer2ToWorld(const Vector3& position);

            void InitWorld();
            void InitLevel_01();
            void LoadMap();

            GameObject* AddRotatedCubeToWorld(const Vector3& position, Vector3 dimensions, const Quaternion& orientation, float inverseMass);

            GameObject* AddFloorToWorld(const NCL::Maths::Vector3& position);
            GameObject* AddSphereToWorld(const NCL::Maths::Vector3& position, float radius, float inverseMass = 10.0f);
            GameObject* AddCubeToWorld(const NCL::Maths::Vector3& position, NCL::Maths::Vector3 dimensions, float inverseMass = 10.0f);

        protected:
            void InitCamera();

            void InitGameExamples();
            void InitEnvironment();

            void CreateSphereGrid(int numRows, int numCols, float rowSpacing, float colSpacing, float radius);
            void CreatedMixedGrid(int numRows, int numCols, float rowSpacing, float colSpacing);
            void CreateAABBGrid(int numRows, int numCols, float rowSpacing, float colSpacing, const NCL::Maths::Vector3& cubeDims);

            bool SelectObject();
            void MoveSelectedObject();
            void DebugObjectMovement();
            void LockedObjectMovement();
            void BridgeConstraintTest();

            GameObject* AddPlayerToWorld(const NCL::Maths::Vector3& position);
            GameObject* AddEnemyToWorld(const NCL::Maths::Vector3& position);
            GameObject* AddBonusToWorld(const NCL::Maths::Vector3& position);

            GameWorld& world;
            GameTechRendererInterface& renderer;
            PhysicsSystem& physics;
            Controller* controller;

            bool useGravity;
            bool inSelectionMode;

            float forceMagnitude;

            GameObject* selectionObject = nullptr;

            Rendering::Mesh* capsuleMesh = nullptr;
            Rendering::Mesh* cubeMesh = nullptr;
            Rendering::Mesh* sphereMesh = nullptr;

            Rendering::Texture* defaultTex = nullptr;
            Rendering::Texture* checkerTex = nullptr;
            Rendering::Texture* glassTex = nullptr;

            Rendering::Mesh* catMesh = nullptr;
            Rendering::Mesh* kittenMesh = nullptr;
            Rendering::Mesh* enemyMesh = nullptr;
            Rendering::Mesh* gooseMesh = nullptr;
            Rendering::Mesh* bonusMesh = nullptr;

            GameTechMaterial checkerMaterial;
            GameTechMaterial glassMaterial;
            GameTechMaterial notexMaterial;

            GameObject* lockedObject = nullptr;
            NCL::Maths::Vector3 lockedOffset = NCL::Maths::Vector3(0, 14, 20);
            void LockCameraToObject(GameObject* o) {
                lockedObject = o;
            }

            GameObject* objClosest = nullptr;

            GameObject* playerObject = nullptr;
            bool cameraFollowPlayer = true;

            StateGameObject* AddStateObjectToWorld(const Vector3& position);
            StateGameObject* testStateObject = nullptr;

            GameObject* carryObject = nullptr;
            GameObject* objectiveZone = nullptr;
            GameObject* objectiveIndicator = nullptr;
            GameObject* heldObject = nullptr;

            int deliveryCount = 0;
            int requiredDeliveries = 3;
            bool objectiveComplete = false;

            PositionConstraint* holdConstraint = nullptr;

            float playerYaw = 0.0f;
            Vector3 cameraOffset = Vector3(0, 10, 20);

            void InitialiseObjective();
            void UpdateObjective(float dt);
            void CheckObjectiveCompletion();
            void HandleObjectInteraction();
            void PickupObject();
            void DropObject();
            GameObject* GetObjectInRange();
            void UpdateCameraFollowPlayer(float dt);
            GameObject* AddCapsuleToWorld(const Vector3& position, float radius, float halfHeight, float inverseMass = 10.0f);

            void UpdateCarryObjectDamage(float dt);

            float carryObjectHealth;
            float maxCarryObjectHealth;
            bool carryObjectRespawning;
            float respawnTimer;
            Vector3 carryObjectSpawnPos;
            float gameTimer;
            bool objectiveFailed;

            NavigationGrid* navGrid;
            NavigationMesh* navGridMap;
            AngryGoose* angryGoose;
            EnemyCourier* enemyCourier;

            GameObject* AddAngryGooseToWorld(const Vector3& position);
            GameObject* AddEnemyCourierToWorld(const Vector3& position);

            SubObjectiveManager* subObjectiveManager;
            void InitSubObjectives();
            void UpdateSubObjectives(float dt);

            MultiplayerGameManager* multiplayerManager;
            GameObject* player2Object;
            void UpdateMultiplayer(float dt);
            void HandleMultiplayerPickup();

            HighScoreManager* highScoreManager;
            void DisplayHighScores(int startY);

            // Add these variables for high score handling
            bool scoreSaved = false;
            void SaveFinalScore();
            void CheckAndSaveHighScore();

        };
    }
}