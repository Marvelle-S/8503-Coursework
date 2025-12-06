#pragma once
#pragma once
#include "GameServer.h"
#include "GameClient.h"
#include "GameObject.h"
#include "PhysicsObject.h"
#include "NetworkBase.h"
#include <memory>

namespace NCL {
    namespace CSC8503 {
        class GameWorld;

        class MultiplayerGameManager : public PacketReceiver {
        public:
            enum GameMode {
                SINGLE_PLAYER,
                MULTIPLAYER_HOST,
                MULTIPLAYER_CLIENT
            };

            MultiplayerGameManager();
            ~MultiplayerGameManager();

            // Setup methods
            bool InitializeSinglePlayer();
            bool InitializeAsHost(int port = 1234);
            bool InitializeAsClient(const std::string& ipAddress, int port = 1234);

            // Update methods
            void Update(float dt);
            void UpdateNetworking();

            // Game object management
            void SetCarryObject(GameObject* obj);
            void SetPlayer1(GameObject* player);
            void SetPlayer2(GameObject* player);
            void SetGameWorld(GameWorld* world);

            // Gameplay rules
            bool CanPickUpObject() const;
            void UpdateCarryObjectWeight();
            int GetRequiredPlayersForCarry() const;
            bool AreBothPlayersNearObject() const;

            // Network packet handling
            void ReceivePacket(int type, GamePacket* payload, int source = -1) override;

            // Getters
            GameMode GetGameMode() const { return gameMode; }
            bool IsMultiplayer() const { return gameMode != SINGLE_PLAYER; }
            bool IsHost() const { return gameMode == MULTIPLAYER_HOST; }
            GameObject* GetPlayer1() const { return player1; }
            GameObject* GetPlayer2() const { return player2; }
            bool IsConnected() const { return isConnected; }

        protected:
            void SendPlayerPositionUpdate();
            void HandlePlayerPositionPacket(GamePacket* packet, int source);
            void SyncCarryObjectState();
            void HandleCarryObjectStatePacket(GamePacket* packet);

            GameMode gameMode;

            GameServer* server;
            GameClient* client;
            GameWorld* gameWorld;

            GameObject* player1;
            GameObject* player2;
            GameObject* carryObject;

            float originalCarryObjectMass;
            bool bothPlayersNearObject;
            float networkUpdateTimer;
            float networkUpdateInterval;

            // Network IDs for players
            int player1NetworkID;
            int player2NetworkID;

            bool isConnected;
            float proximityThreshold; // Distance threshold for both players near object
        };

        // Custom packet for player position
        struct PlayerPositionPacket : public GamePacket {
            int playerID;
            float posX, posY, posZ;
            float orientX, orientY, orientZ, orientW;
            float velX, velY, velZ;

            PlayerPositionPacket() {
                type = BasicNetworkMessages::Delta_State;
                size = sizeof(PlayerPositionPacket) - sizeof(GamePacket);
                playerID = 0;
                posX = posY = posZ = 0.0f;
                orientX = orientY = orientZ = 0.0f;
                orientW = 1.0f;
                velX = velY = velZ = 0.0f;
            }
        };

        // Custom packet for carry object state
        struct CarryObjectStatePacket : public GamePacket {
            bool isBeingCarried;
            int carrierID;
            float posX, posY, posZ;
            bool requiresBothPlayers;
            float objectMass;

            CarryObjectStatePacket() {
                type = BasicNetworkMessages::Full_State;
                size = sizeof(CarryObjectStatePacket) - sizeof(GamePacket);
                isBeingCarried = false;
                carrierID = -1;
                posX = posY = posZ = 0.0f;
                requiresBothPlayers = true;
                objectMass = 1.0f;
            }
        };

        // Packet to notify when player connects
        struct PlayerConnectPacket : public GamePacket {
            int playerID;
            char playerName[32];

            PlayerConnectPacket() {
                type = BasicNetworkMessages::Player_Connected;
                size = sizeof(PlayerConnectPacket) - sizeof(GamePacket);
                playerID = -1;
                memset(playerName, 0, 32);
            }
        };
    }
}