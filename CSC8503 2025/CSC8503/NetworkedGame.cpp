#include "NetworkedGame.h"
#include "NetworkPlayer.h"
#include "NetworkObject.h"
#include "GameServer.h"
#include "GameClient.h"
#include "GameWorld.h"
#include "Window.h"
#include "PhysicsObject.h"
#include "GameStatePackets.h"
#include "AngryGoose.h"
#include "EnemyCourier.h"

#define COLLISION_MSG 30
#define PLAYER_CONNECTED_MSG 31
#define PLAYER_DISCONNECTED_MSG 32

using namespace NCL;
using namespace CSC8503;

struct MessagePacket : public GamePacket {
	short playerID;
	short messageID;

	MessagePacket() {
		type = Message;
		size = sizeof(short) * 2;
	}
};

// Packet for syncing player positions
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

// Packet for syncing object positions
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

NetworkedGame::NetworkedGame(GameWorld& gameWorld, GameTechRendererInterface& renderer, PhysicsSystem& physics)
	: TutorialGame(gameWorld, renderer, physics)
{
	thisServer = nullptr;
	thisClient = nullptr;
	timeToNextPacket = 0.0f;
	packetsToSnapshot = 0;
	localPlayer = nullptr;
	networkInitialized = false;
}

NetworkedGame::~NetworkedGame() {
	if (thisServer) {
		delete thisServer;
		thisServer = nullptr;
	}
	if (thisClient) {
		delete thisClient;
		thisClient = nullptr;
	}
}

void NetworkedGame::StartAsServer() {
	std::cout << "\n=== Starting NetworkedGame as SERVER ===" << std::endl;

	thisServer = new GameServer(NetworkBase::GetDefaultPort(), 4);

	if (!thisServer) {
		std::cout << "ERROR: Failed to create server in NetworkedGame!" << std::endl;
		return;
	}

	thisServer->RegisterPacketHandler(Received_State, this);
	thisServer->RegisterPacketHandler(Game_State_Sync, this);
	thisServer->RegisterPacketHandler(Objective_Update, this);
	thisServer->SetGameWorld(world);

	networkInitialized = true;
	std::cout << "NetworkedGame server initialized successfully" << std::endl;
}

void NetworkedGame::StartAsClient(char a, char b, char c, char d) {
	std::cout << "\n=== Starting NetworkedGame as CLIENT ===" << std::endl;
	std::cout << "Connecting to: " << (int)a << "." << (int)b << "." << (int)c << "." << (int)d << std::endl;

	thisClient = new GameClient();

	if (!thisClient) {
		std::cout << "ERROR: Failed to create client in NetworkedGame!" << std::endl;
		return;
	}

	if (!thisClient->Connect(a, b, c, d, NetworkBase::GetDefaultPort())) {
		std::cout << "ERROR: Failed to connect to server!" << std::endl;
		delete thisClient;
		thisClient = nullptr;
		return;
	}

	thisClient->RegisterPacketHandler(Delta_State, this);
	thisClient->RegisterPacketHandler(Full_State, this);
	thisClient->RegisterPacketHandler(Player_Connected, this);
	thisClient->RegisterPacketHandler(Player_Disconnected, this);
	thisClient->RegisterPacketHandler(Game_State_Sync, this);
	thisClient->RegisterPacketHandler(Objective_Update, this);

	networkInitialized = true;
	std::cout << "NetworkedGame client initialized successfully" << std::endl;
}

void NetworkedGame::UpdateGame(float dt) {
	// Handle networking updates
	timeToNextPacket -= dt;
	if (timeToNextPacket < 0 && networkInitialized) {
		if (thisServer) {
			UpdateAsServer(dt);
		}
		else if (thisClient) {
			UpdateAsClient(dt);
		}
		timeToNextPacket += 1.0f / 20.0f; // 20hz update rate
	}

	// Call base game update
	TutorialGame::UpdateGame(dt);
}

void NetworkedGame::UpdateAsServer(float dt) {
	if (!thisServer) return;

	// Update server (process incoming packets)
	thisServer->UpdateServer();

	// Broadcast game state to all clients
	packetsToSnapshot--;
	if (packetsToSnapshot < 0) {
		BroadcastSnapshot(false); // Full snapshot
		packetsToSnapshot = 5;
	}
	else {
		BroadcastSnapshot(true); // Delta snapshot
	}
}

void NetworkedGame::UpdateAsClient(float dt) {
	if (!thisClient) return;

	// Update client (receive packets from server)
	thisClient->UpdateClient();

	// Send local player state to server
	if (playerObject) {
		PlayerPositionPacket packet;
		packet.playerID = 0; // Local player
		packet.position = playerObject->GetTransform().GetPosition();
		packet.orientation = playerObject->GetTransform().GetOrientation();
		if (playerObject->GetPhysicsObject()) {
			packet.velocity = playerObject->GetPhysicsObject()->GetLinearVelocity();
		}
		thisClient->SendPacket(packet);
	}
}

void NetworkedGame::BroadcastSnapshot(bool deltaFrame) {
	if (!thisServer) return;

	// Broadcast game state
	GameStateSyncPacket statePacket;
	statePacket.deliveryCount = deliveryCount;
	statePacket.gameTimer = gameTimer;
	statePacket.currentScore = subObjectiveManager ? subObjectiveManager->GetCurrentScore() : 0;
	statePacket.objectiveComplete = objectiveComplete;
	statePacket.objectiveFailed = objectiveFailed;
	thisServer->SendGlobalPacket(statePacket);

	// Broadcast player positions
	if (playerObject) {
		PlayerPositionPacket packet;
		packet.playerID = 0;
		packet.position = playerObject->GetTransform().GetPosition();
		packet.orientation = playerObject->GetTransform().GetOrientation();
		if (playerObject->GetPhysicsObject()) {
			packet.velocity = playerObject->GetPhysicsObject()->GetLinearVelocity();
		}
		thisServer->SendGlobalPacket(packet);
	}

	if (player2Object) {
		PlayerPositionPacket packet;
		packet.playerID = 1;
		packet.position = player2Object->GetTransform().GetPosition();
		packet.orientation = player2Object->GetTransform().GetOrientation();
		if (player2Object->GetPhysicsObject()) {
			packet.velocity = player2Object->GetPhysicsObject()->GetLinearVelocity();
		}
		thisServer->SendGlobalPacket(packet);
	}

	// Broadcast carry object state
	if (carryObject) {
		ObjectStatePacket packet;
		packet.objectID = 999; // Special ID for carry object
		packet.position = carryObject->GetTransform().GetPosition();
		packet.orientation = carryObject->GetTransform().GetOrientation();
		if (carryObject->GetPhysicsObject()) {
			packet.linearVelocity = carryObject->GetPhysicsObject()->GetLinearVelocity();
			packet.angularVelocity = carryObject->GetPhysicsObject()->GetAngularVelocity();
		}
		thisServer->SendGlobalPacket(packet);
	}

	// Sync enemies
	if (angryGoose) {
		ObjectStatePacket packet;
		packet.objectID = 1000; // Goose ID
		packet.position = angryGoose->GetTransform().GetPosition();
		packet.orientation = angryGoose->GetTransform().GetOrientation();
		if (angryGoose->GetPhysicsObject()) {
			packet.linearVelocity = angryGoose->GetPhysicsObject()->GetLinearVelocity();
			packet.angularVelocity = angryGoose->GetPhysicsObject()->GetAngularVelocity();
		}
		thisServer->SendGlobalPacket(packet);
	}

	if (enemyCourier) {
		ObjectStatePacket packet;
		packet.objectID = 1001; // Courier ID
		packet.position = enemyCourier->GetTransform().GetPosition();
		packet.orientation = enemyCourier->GetTransform().GetOrientation();
		if (enemyCourier->GetPhysicsObject()) {
			packet.linearVelocity = enemyCourier->GetPhysicsObject()->GetLinearVelocity();
			packet.angularVelocity = enemyCourier->GetPhysicsObject()->GetAngularVelocity();
		}
		thisServer->SendGlobalPacket(packet);
	}
}

void NetworkedGame::UpdateMinimumState() {
	// Not needed for basic implementation
}

void NetworkedGame::SpawnPlayer() {
	// Called when a player connects
}

void NetworkedGame::StartLevel() {
	// Initialize level for networked game
	InitLevel_01();
}

void NetworkedGame::ReceivePacket(int type, GamePacket* payload, int source) {
	switch (type) {
	case Game_State_Sync: {
		// Received game state update from server
		if (thisClient) {
			GameStateSyncPacket* packet = (GameStateSyncPacket*)payload;
			deliveryCount = packet->deliveryCount;
			gameTimer = packet->gameTimer;
			objectiveComplete = packet->objectiveComplete;
			objectiveFailed = packet->objectiveFailed;

			if (subObjectiveManager) {
				// Update score (if it exists in your SubObjectiveManager)
				// subObjectiveManager->SetScore(packet->currentScore);
			}
		}
		break;
	}

	case Player_Connected: {
		// Received player position update
		PlayerPositionPacket* packet = (PlayerPositionPacket*)payload;

		GameObject* targetPlayer = nullptr;
		if (packet->playerID == 0) {
			targetPlayer = playerObject;
		}
		else if (packet->playerID == 1) {
			targetPlayer = player2Object;
		}

		if (targetPlayer && thisClient) {
			// Only update remote players (not local player)
			targetPlayer->GetTransform().SetPosition(packet->position);
			targetPlayer->GetTransform().SetOrientation(packet->orientation);
			if (targetPlayer->GetPhysicsObject()) {
				targetPlayer->GetPhysicsObject()->SetLinearVelocity(packet->velocity);
			}
		}
		break;
	}

	case Full_State: {
		// Received object state update
		ObjectStatePacket* packet = (ObjectStatePacket*)payload;

		GameObject* targetObject = nullptr;

		if (packet->objectID == 999) {
			targetObject = carryObject;
		}
		else if (packet->objectID == 1000) {
			targetObject = (GameObject*)angryGoose;
		}
		else if (packet->objectID == 1001) {
			targetObject = (GameObject*)enemyCourier;
		}

		if (targetObject && thisClient) {
			targetObject->GetTransform().SetPosition(packet->position);
			targetObject->GetTransform().SetOrientation(packet->orientation);
			if (targetObject->GetPhysicsObject()) {
				targetObject->GetPhysicsObject()->SetLinearVelocity(packet->linearVelocity);
				targetObject->GetPhysicsObject()->SetAngularVelocity(packet->angularVelocity);
			}
		}
		break;
	}

	default:
		break;
	}
}

void NetworkedGame::OnPlayerCollision(NetworkPlayer* a, NetworkPlayer* b) {
	if (thisServer) {
		MessagePacket newPacket;
		newPacket.messageID = COLLISION_MSG;
		newPacket.playerID = a->GetPlayerNum();
		thisServer->SendGlobalPacket(newPacket);

		newPacket.playerID = b->GetPlayerNum();
		thisServer->SendGlobalPacket(newPacket);
	}
}