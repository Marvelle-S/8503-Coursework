#pragma once
#include "NetworkBase.h"
#include "Quaternion.h"

using namespace NCL;
using namespace Maths;

namespace NCL {
    namespace CSC8503 {

        const int Game_State_Sync = 30;
        const int Objective_Update = 31;
        const int Multiplier_Zone_Update = 32;
        const int Player_Connected = 33;

        struct GameStateSyncPacket : public GamePacket {
            int deliveryCount;
            float gameTimer;
            int currentScore;
            bool objectiveComplete;
            bool objectiveFailed;

            GameStateSyncPacket() {
                type = Game_State_Sync;
                size = sizeof(int) * 3 + sizeof(float) + sizeof(bool) * 2;
            }
        };

        struct ScoreUpdatePacket : public GamePacket {
            int newScore;
            float currentMultiplier;
            int collectiblesRemaining;

            ScoreUpdatePacket() {
                type = Objective_Update;
                size = sizeof(int) * 2 + sizeof(float);
            }
        };

        struct MultiplierZonePacket : public GamePacket {
            int playerID;  // 0 = player1, 1 = player2
            bool isInteracting;
            bool completed;
            float progress;

            MultiplierZonePacket() {
                type = Multiplier_Zone_Update;
                size = sizeof(int) + sizeof(bool) * 2 + sizeof(float);
            }
        };

        struct PlayerPositionPacket : public GamePacket {
            int playerID;
            Vector3 position;
            Quaternion orientation;
            Vector3 velocity;

            PlayerPositionPacket() {
                type = Player_Connected; 
                size = sizeof(int) + sizeof(Vector3) * 2 + sizeof(Quaternion);
            }
        };

        struct ObjectStatePacket : public GamePacket {
            int objectID = 0;
            Vector3 position{};
            Quaternion orientation{};
            Vector3 linearVelocity{};
            Vector3 angularVelocity{};

            ObjectStatePacket() {
                type = Full_State; 
                size = sizeof(int) + sizeof(Vector3) * 3 + sizeof(Quaternion);
            }
        };

        struct HighScorePacket : public GamePacket {
            int playerID;
            int score;
            std::time_t timestamp;
            char playerName[32];

            HighScorePacket() {
                type = 40;  // New type for high scores (told to use this but removed since implementation crash)
                size = sizeof(int) * 2 + sizeof(std::time_t) + 32;
            }
        };

    }
}