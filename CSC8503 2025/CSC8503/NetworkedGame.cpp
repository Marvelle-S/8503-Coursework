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
#include "Debug.h"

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

	// MAX 1 CLIENT (2 players total: host + 1 client)
	thisServer = new GameServer(NetworkBase::GetDefaultPort(), 1);

	if (!thisServer) {
		std::cout << "ERROR: Failed to create server in NetworkedGame!" << std::endl;
		return;
	}

	thisServer->RegisterPacketHandler(Received_State, this);
	thisServer->RegisterPacketHandler(Game_State_Sync, this);
	thisServer->RegisterPacketHandler(Objective_Update, this);
	thisServer->RegisterPacketHandler(Player_Connected, this);
	thisServer->SetGameWorld(world);

	// Create BOTH player objects on the server
	// Player 1 (host controls this)
	if (!playerObject) {
		std::cout << "ERROR: playerObject not found! Make sure InitLevel_01() was called first!" << std::endl;
	}

	// Player 2 (client will control this) - spawn at different location
	if (!player2Object) {
		player2Object = AddPlayer2ToWorld(Vector3(5, 6, -29));
		std::cout << "Created player2Object at spawn position" << std::endl;
	}

	// HOST controls playerObject (Player 1)
	localPlayer = playerObject;

	networkInitialized = true;
	std::cout << "NetworkedGame server initialized successfully" << std::endl;
	std::cout << "Max clients: 1 (2 players total)" << std::endl;
	std::cout << "HOST controls Player 1 (playerObject)" << std::endl;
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

	// Create BOTH player objects on the client
	// Player 1 exists from InitLevel_01() - this is the REMOTE player (host controls it)

	// Player 2 (client controls this) - spawn at different location
	if (!player2Object) {
		player2Object = AddPlayer2ToWorld(Vector3(5, 6, -29));
		std::cout << "Created player2Object at spawn position" << std::endl;
	}

	// CLIENT controls player2Object (Player 2) - THIS IS YOUR LOCAL PLAYER
	localPlayer = player2Object;

	networkInitialized = true;
	std::cout << "NetworkedGame client initialized successfully" << std::endl;
	std::cout << "CLIENT controls Player 2 (player2Object)" << std::endl;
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

	// CRITICAL FIX: Override the locked object BEFORE calling base UpdateGame
	// This ensures TutorialGame uses the correct player for camera and movement
	if (networkInitialized && localPlayer) {
		// Force the base class to use our local player
		lockedObject = localPlayer;
		cameraFollowPlayer = true;

		// IMPORTANT: Also override playerObject temporarily so LockedObjectMovement works
		GameObject* originalPlayerObject = playerObject;

		// Make the base class think our localPlayer is the "playerObject"
		playerObject = localPlayer;

		// Call base game update with our substitution
		TutorialGame::UpdateGame(dt);

		// Restore the original playerObject
		playerObject = originalPlayerObject;
	}
	else {
		// Normal single-player behavior
		TutorialGame::UpdateGame(dt);
	}

	// Display which player you're controlling with clear visual feedback
	if (networkInitialized) {
		if (thisServer) {
			Debug::Print("YOU ARE: PLAYER 1 (HOST) - GREEN SPHERE", Vector2(5, 5), Debug::GREEN);
			Debug::Print("OTHER PLAYER: PLAYER 2 (CLIENT) - BLUE SPHERE", Vector2(5, 10), Debug::BLUE);

			// Color YOUR player (Player 1) green
			if (playerObject && playerObject->GetRenderObject()) {
				playerObject->GetRenderObject()->SetColour(Vector4(0.2f, 1.0f, 0.2f, 1.0f));
			}
			// Color OTHER player (Player 2) blue
			if (player2Object && player2Object->GetRenderObject()) {
				player2Object->GetRenderObject()->SetColour(Vector4(0.2f, 0.2f, 1.0f, 1.0f));
			}
		}
		else if (thisClient) {
			Debug::Print("YOU ARE: PLAYER 2 (CLIENT) - CYAN SPHERE", Vector2(5, 5), Debug::CYAN);
			Debug::Print("OTHER PLAYER: PLAYER 1 (HOST) - YELLOW SPHERE", Vector2(5, 10), Debug::YELLOW);

			// Color YOUR player (Player 2) cyan
			if (player2Object && player2Object->GetRenderObject()) {
				player2Object->GetRenderObject()->SetColour(Vector4(0.2f, 1.0f, 1.0f, 1.0f));
			}
			// Color OTHER player (Player 1) yellow
			if (playerObject && playerObject->GetRenderObject()) {
				playerObject->GetRenderObject()->SetColour(Vector4(1.0f, 1.0f, 0.2f, 1.0f));
			}
		}
	}
}

void NetworkedGame::UpdateAsServer(float dt) {
	if (!thisServer) return;

	// Update server (process incoming packets)
	thisServer->UpdateServer();

	// Server doesn't need to apply local input here because UpdateGame already handled it
	// via the base class LockedObjectMovement() which now operates on localPlayer (playerObject)

	// NOTE: Server does NOT control player2Object - that's controlled by the client
	// The server just receives updates from the client about player2Object's position

	// Broadcast game state to all clients
	packetsToSnapshot--;
	if (packetsToSnapshot < 0) {
		BroadcastSnapshot(false);
		packetsToSnapshot = 5;
	}
	else {
		BroadcastSnapshot(true);
	}
}

void NetworkedGame::UpdateAsClient(float dt) {
	if (!thisClient) return;

	// Update client (receive packets from server)
	thisClient->UpdateClient();

	// Client doesn't need to apply local input here because UpdateGame already handled it
	// via the base class LockedObjectMovement() which now operates on localPlayer (player2Object)

	// Send Player 2 state to server
	if (player2Object) {
		PlayerPositionPacket packet;
		packet.playerID = 1; // Player 2
		packet.position = player2Object->GetTransform().GetPosition();
		packet.orientation = player2Object->GetTransform().GetOrientation();
		if (player2Object->GetPhysicsObject()) {
			packet.velocity = player2Object->GetPhysicsObject()->GetLinearVelocity();
		}
		thisClient->SendPacket(packet);
	}

	// NOTE: Client does NOT control playerObject - that's controlled by the host
	// The client just receives updates from the server about playerObject's position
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

	// Broadcast Player 1 position (host-controlled)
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

	// Broadcast Player 2 position (client-controlled, server echoes back to all clients)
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
		packet.objectID = 999;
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
		packet.objectID = 1000;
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
		packet.objectID = 1001;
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
		// Received game state update from server (clients only)
		if (thisClient) {
			GameStateSyncPacket* packet = (GameStateSyncPacket*)payload;
			deliveryCount = packet->deliveryCount;
			gameTimer = packet->gameTimer;
			objectiveComplete = packet->objectiveComplete;
			objectiveFailed = packet->objectiveFailed;
		}
		break;
	}

	case Player_Connected: {
		PlayerPositionPacket* packet = (PlayerPositionPacket*)payload;

		// SERVER: Receives Player 2 updates from client
		if (thisServer && packet->playerID == 1 && player2Object) {
			// Client is sending us their player2 position
			player2Object->GetTransform().SetPosition(packet->position);
			player2Object->GetTransform().SetOrientation(packet->orientation);
			if (player2Object->GetPhysicsObject()) {
				player2Object->GetPhysicsObject()->SetLinearVelocity(packet->velocity);
			}
		}
		// CLIENT: Receives Player 1 updates from server (the host's player)
		else if (thisClient && packet->playerID == 0 && playerObject) {
			// Server is sending us player1 position (the host's player)
			playerObject->GetTransform().SetPosition(packet->position);
			playerObject->GetTransform().SetOrientation(packet->orientation);
			if (playerObject->GetPhysicsObject()) {
				playerObject->GetPhysicsObject()->SetLinearVelocity(packet->velocity);
			}
		}
		// CLIENT: Also receives Player 2 echoed back (for smoothing, optional)
		else if (thisClient && packet->playerID == 1 && player2Object) {
			// Server echoing back our own position (we can use this for lag compensation)
			// For now, we'll trust our local simulation more than the echo
			// So we don't apply this update to avoid jitter
		}
		break;
	}

	case Full_State: {
		// Received object state update (only clients process this)
		if (!thisClient) break;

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

		if (targetObject) {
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