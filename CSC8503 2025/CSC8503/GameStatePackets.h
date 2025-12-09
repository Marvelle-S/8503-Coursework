#pragma once
#include "NetworkBase.h"
#include "Quaternion.h"


using namespace NCL;
using namespace Maths;

namespace NCL::CSC8503 {

	// Packet types
	enum CustomPacketType {
		Game_State_Sync = 100,
		Objective_Update = 101,
		Collectible_Collected = 102,
		Enemy_State = 103
	};

	// Sync game state (score, timer, deliveries)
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

	// Notify when objective delivered
	struct ObjectiveUpdatePacket : public GamePacket {
		int deliveryCount;
		int scoreGained;

		ObjectiveUpdatePacket() {
			type = Objective_Update;
			size = sizeof(int) * 2;
		}
	};

	// Notify when collectible is collected
	struct CollectiblePacket : public GamePacket {
		int collectibleID;
		int playerID;

		CollectiblePacket() {
			type = Collectible_Collected;
			size = sizeof(int) * 2;
		}
	};

	// Sync enemy AI state
	struct EnemyStatePacket : public GamePacket {
		int enemyID;
		Vector3 position;
		Quaternion orientation;
		Vector3 targetPosition;
		int currentState; // 0 = patrol, 1 = chase, etc.

		EnemyStatePacket() {
			type = Enemy_State;
			size = sizeof(int) * 2 + sizeof(Vector3) * 2 + sizeof(Quaternion);
		}
	};

}