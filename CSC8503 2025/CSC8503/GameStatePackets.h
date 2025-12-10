#pragma once
#include "NetworkBase.h"

namespace NCL::CSC8503 {

    struct GameStateSyncPacket : public GamePacket {
        int deliveryCount;
        float gameTimer;
        int currentScore;  // Already exists
        bool objectiveComplete;
        bool objectiveFailed;

        GameStateSyncPacket() {
            type = Game_State_Sync;
            size = sizeof(int) * 3 + sizeof(float) + sizeof(bool) * 2;
        }
    };

    // NEW: Score update packet for real-time score synchronization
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
            type = Player_Disconnected;  // Reusing unused packet type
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
        int objectID;
        Vector3 position;
        Quaternion orientation;
        Vector3 linearVelocity;
        Vector3 angularVelocity;

        ObjectStatePacket() {
            type = Full_State;
            size = sizeof(int) + sizeof(Vector3) * 3 + sizeof(Quaternion);
        }
    };
}