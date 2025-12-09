#pragma once
#include <string>

namespace NCL {
    namespace CSC8503 {
        class GameServer;
        class GameClient;
        class GameObject;
        class GameWorld;

        class MultiplayerGameManager {
        public:
            enum GameMode {
                SINGLE_PLAYER,
                MULTIPLAYER_HOST,
                MULTIPLAYER_CLIENT
            };

            MultiplayerGameManager();
            ~MultiplayerGameManager();

            // Initialization
            void InitializeSinglePlayer();
            bool InitializeAsHost();
            bool InitializeAsClient(const std::string& ipAddress);

            // Update
            void Update(float dt);

            // Setters
            void SetGameWorld(GameWorld* world);
            void SetPlayer1(GameObject* p);
            void SetPlayer2(GameObject* p);
            void SetCarryObject(GameObject* obj);

            // Getters
            bool IsMultiplayer() const;
            bool IsHost() const;
            bool IsClient() const;
            GameMode GetMode() const { return mode; }

            // Multiplayer mechanics
            bool AreBothPlayersNearObject();
            bool CanPickUpObject();
            void UpdateCarryObjectWeight();

        private:
            GameMode mode;
            GameServer* server;
            GameClient* client;
            GameObject* player1;
            GameObject* player2;
            GameObject* carryObject;
            GameWorld* gameWorld;
        };
    }
}