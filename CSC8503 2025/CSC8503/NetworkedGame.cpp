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

// CRITICAL FIXES for NetworkedGame.cpp
// These changes prevent double-initialization and null pointer crashes

void NetworkedGame::StartAsServer() {
	std::cout << "\n<== Starting NetworkedGame as SERVER ==>" << std::endl;

	// CRITICAL FIX: Check if server already exists
	if (thisServer) {
		std::cout << "WARNING: Server already exists, skipping creation" << std::endl;
		return;
	}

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

	// CRITICAL FIX: Only create player2 if it doesn't exist
	if (!player2Object) {
		// Make sure spawn position is valid
		Vector3 spawnPos = Vector3(5, 6, -29);
		player2Object = AddPlayer2ToWorld(spawnPos);
		std::cout << "Created player2Object at spawn position" << std::endl;
	}
	else {
		std::cout << "Player2 already exists, skipping creation" << std::endl;
	}

	// HOST controls playerObject (Player 1)
	localPlayer = playerObject;

	// CRITICAL FIX: Check multiplayerManager exists before using
	if (multiplayerManager) {
		// Don't call InitializeAsHost again if already initialized
		if (multiplayerManager->GetMode() != MultiplayerGameManager::MULTIPLAYER_HOST) {
			multiplayerManager->InitializeAsHost();
		}

		// Ensure objects exist before setting them
		if (carryObject) multiplayerManager->SetCarryObject(carryObject);
		if (playerObject) multiplayerManager->SetPlayer1(playerObject);
		if (player2Object) multiplayerManager->SetPlayer2(player2Object);

		multiplayerManager->UpdateCarryObjectWeight();
		std::cout << "Multiplayer manager configured for HOST" << std::endl;
	}
	else {
		std::cout << "WARNING: multiplayerManager is null!" << std::endl;
	}

	// Update sub-objectives to track both players
	if (subObjectiveManager) {
		subObjectiveManager->SetPlayer2(player2Object);
		std::cout << "Sub-objectives now track both players" << std::endl;
	}

	networkInitialized = true;
	std::cout << "NetworkedGame server initialized successfully" << std::endl;
}

void NetworkedGame::StartAsClient(char a, char b, char c, char d) {
	std::cout << "\n<== Starting NetworkedGame as CLIENT ==>" << std::endl;
	std::cout << "Connecting to: " << (int)a << "." << (int)b << "." << (int)c << "." << (int)d << std::endl;

	// CRITICAL FIX: Check if client already exists
	if (thisClient) {
		std::cout << "WARNING: Client already exists, skipping creation" << std::endl;
		return;
	}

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

	// CRITICAL FIX: Only create player2 if it doesn't exist
	if (!player2Object) {
		Vector3 spawnPos = Vector3(5, 6, -29);
		player2Object = AddPlayer2ToWorld(spawnPos);
		std::cout << "Created player2Object at spawn position" << std::endl;
	}

	// CLIENT controls player2Object (Player 2)
	localPlayer = player2Object;

	// CRITICAL FIX: Check multiplayerManager exists
	if (multiplayerManager) {
		// Don't re-initialize if already a client
		if (multiplayerManager->GetMode() != MultiplayerGameManager::MULTIPLAYER_CLIENT) {
			std::string ipStr = std::to_string((int)a) + "." +
				std::to_string((int)b) + "." +
				std::to_string((int)c) + "." +
				std::to_string((int)d);
			multiplayerManager->InitializeAsClient(ipStr);
		}

		if (carryObject) multiplayerManager->SetCarryObject(carryObject);
		if (playerObject) multiplayerManager->SetPlayer1(playerObject);
		if (player2Object) multiplayerManager->SetPlayer2(player2Object);

		multiplayerManager->UpdateCarryObjectWeight();
		std::cout << "Multiplayer manager configured for CLIENT" << std::endl;
	}

	if (subObjectiveManager) {
		subObjectiveManager->SetPlayer2(player2Object);
		std::cout << "Sub-objectives now track both players" << std::endl;
	}

	networkInitialized = true;
	std::cout << "NetworkedGame client initialized successfully" << std::endl;
}

// NEW METHOD: Print connected clients
void NetworkedGame::PrintConnectedClients() {
	std::cout << "\n<== NETWORK STATUS ==>" << std::endl;

	if (thisServer) {
		std::cout << "ROLE: SERVER (HOST)" << std::endl;
		std::cout << "Port: " << NetworkBase::GetDefaultPort() << std::endl;

		std::cout << "Connected Clients: 1 (Player 2)" << std::endl;
		std::cout << "Max Players: 2" << std::endl;

		std::cout << "\nConnected Players:" << std::endl;
		std::cout << "1. Player 1 (HOST) - Local" << std::endl;
		std::cout << "   Position: ";
		if (playerObject) {
			Vector3 pos = playerObject->GetTransform().GetPosition();
			std::cout << "(" << pos.x << ", " << pos.y << ", " << pos.z << ")";
		}
		std::cout << std::endl;

		std::cout << "2. Player 2 (CLIENT) - Remote" << std::endl;
		std::cout << "   Position: ";
		if (player2Object) {
			Vector3 pos = player2Object->GetTransform().GetPosition();
			std::cout << "(" << pos.x << ", " << pos.y << ", " << pos.z << ")";
		}
		std::cout << std::endl;

		std::cout << "\nServer Stats:" << std::endl;
		std::cout << "Packets Sent: " << packetsToSnapshot << std::endl;
		std::cout << "Time to next packet: " << timeToNextPacket << "s" << std::endl;

	}
	else if (thisClient) {
		std::cout << "ROLE: CLIENT" << std::endl;
		std::cout << "Connected to Server: Yes" << std::endl;

		std::cout << "\nPlayers in Game:" << std::endl;
		std::cout << "1. Player 1 (HOST) - Remote" << std::endl;
		std::cout << "   Position: ";
		if (playerObject) {
			Vector3 pos = playerObject->GetTransform().GetPosition();
			std::cout << "(" << pos.x << ", " << pos.y << ", " << pos.z << ")";
		}
		std::cout << std::endl;

		std::cout << "2. Player 2 (CLIENT) - Local" << std::endl;
		std::cout << "   Position: ";
		if (player2Object) {
			Vector3 pos = player2Object->GetTransform().GetPosition();
			std::cout << "(" << pos.x << ", " << pos.y << ", " << pos.z << ")";
		}
		std::cout << std::endl;

	}
	else {

		//OLD CODE
		std::cout << "Not connected to network" << std::endl;
		std::cout << "Start as Server (F9) or Client (F10)" << std::endl;
	}

	std::cout << "<==================>\n" << std::endl;
}

void NetworkedGame::UpdateGame(float dt) {
	timeToNextPacket -= dt;
	if (timeToNextPacket < 0 && networkInitialized) {
		if (thisServer) {
			UpdateAsServer(dt);
		}
		else if (thisClient) {
			UpdateAsClient(dt);
		}
		timeToNextPacket += 1.0f / 20.0f;
	}

	if (networkInitialized && subObjectiveManager) {
		// Sync scores more frequently for better multiplayer experience
		static float scoreSyncTimer = 0.0f;
		scoreSyncTimer += dt;

		if (scoreSyncTimer >= 0.5f) {  // Sync every 0.5 seconds
			ScoreUpdatePacket scorePacket;
			scorePacket.newScore = subObjectiveManager->GetCurrentScore();
			scorePacket.currentMultiplier = subObjectiveManager->GetCurrentMultiplier();
			scorePacket.collectiblesRemaining = subObjectiveManager->GetCollectiblesRemaining();

			if (thisServer) {
				thisServer->SendGlobalPacket(scorePacket);
			}
			else if (thisClient) {
				thisClient->SendPacket(scorePacket);
			}

			scoreSyncTimer = 0.0f;
		}
	}


	// Override playerObject for base class to use correct local player
	if (networkInitialized && localPlayer) {
		lockedObject = localPlayer;
		cameraFollowPlayer = true;

		GameObject* originalPlayerObject = playerObject;

		if (networkInitialized && localPlayer) {
			playerObject = localPlayer;  // Let each player control their own object
			lockedObject = localPlayer;
			cameraFollowPlayer = true;

			TutorialGame::UpdateGame(dt);

			playerObject = originalPlayerObject;  // Restore
		}
	}
	else {
		TutorialGame::UpdateGame(dt);
	}

	// Visual feedback
	if (networkInitialized) {
		if (thisServer) {
			Debug::Print("YOU ARE: PLAYER 1 (HOST) - GREEN SPHERE", Vector2(5, 90), Debug::GREEN);
			Debug::Print("OTHER PLAYER: PLAYER 2 (CLIENT) - BLUE SPHERE", Vector2(5, 95), Debug::BLUE);

			if (playerObject && playerObject->GetRenderObject()) {
				playerObject->GetRenderObject()->SetColour(Vector4(0.2f, 1.0f, 0.2f, 1.0f));
			}
			if (player2Object && player2Object->GetRenderObject()) {
				player2Object->GetRenderObject()->SetColour(Vector4(0.2f, 0.2f, 1.0f, 1.0f));
			}
		}
		else if (thisClient) {
			Debug::Print("YOU ARE: PLAYER 2 (CLIENT) - CYAN SPHERE", Vector2(5, 90), Debug::CYAN);
			Debug::Print("OTHER PLAYER: PLAYER 1 (HOST) - YELLOW SPHERE", Vector2(5, 95), Debug::YELLOW);

			if (player2Object && player2Object->GetRenderObject()) {
				player2Object->GetRenderObject()->SetColour(Vector4(0.2f, 1.0f, 1.0f, 1.0f));
			}
			if (playerObject && playerObject->GetRenderObject()) {
				playerObject->GetRenderObject()->SetColour(Vector4(1.0f, 1.0f, 0.2f, 1.0f));
			}
		}
		Debug::Print("Press M for client list", Vector2(5, 100), Debug::CYAN);
	}

	// ADD THIS: Check for 'M' key press to print connected clients
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::M)) {
		PrintConnectedClients();
	}
}

void NetworkedGame::UpdateAsServer(float dt) {
	if (!thisServer) return;
	thisServer->UpdateServer();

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
	thisClient->UpdateClient();

	if (subObjectiveManager) {
		ScoreUpdatePacket scorePacket;
		scorePacket.newScore = subObjectiveManager->GetCurrentScore();
		scorePacket.currentMultiplier = subObjectiveManager->GetCurrentMultiplier();
		scorePacket.collectiblesRemaining = subObjectiveManager->GetCollectiblesRemaining();
		thisClient->SendPacket(scorePacket);
	}

	// Send Player 2 state to server
	if (player2Object) {
		PlayerPositionPacket packet;
		packet.playerID = 1;
		packet.position = player2Object->GetTransform().GetPosition();
		packet.orientation = player2Object->GetTransform().GetOrientation();
		if (player2Object->GetPhysicsObject()) {
			packet.velocity = player2Object->GetPhysicsObject()->GetLinearVelocity();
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

	// Broadcast Player 1 position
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

	// Broadcast Player 2 position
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

	if (subObjectiveManager) {
		ScoreUpdatePacket scorePacket;
		scorePacket.newScore = subObjectiveManager->GetCurrentScore();
		scorePacket.currentMultiplier = subObjectiveManager->GetCurrentMultiplier();
		scorePacket.collectiblesRemaining = subObjectiveManager->GetCollectiblesRemaining();
		thisServer->SendGlobalPacket(scorePacket);
	}

	if (subObjectiveManager && subObjectiveManager->HasActiveMultiplierZone()) {
		MultiplierZone* activeMultiplierZone = subObjectiveManager->activeMultiplierZone;
		MultiplierZonePacket zonePacket;
		zonePacket.playerID = -1; // Or track which player is interacting

		// Get zone state from subObjectiveManager
		if (activeMultiplierZone) {
			zonePacket.isInteracting = activeMultiplierZone->IsInteracting();
			zonePacket.completed = activeMultiplierZone->IsCompleted();
			zonePacket.progress = activeMultiplierZone->GetProgress();
		}

		thisServer->SendGlobalPacket(zonePacket);
	}
}

void NetworkedGame::UpdateMinimumState() {
}

void NetworkedGame::SpawnPlayer() {
}

void NetworkedGame::StartLevel() {
	InitLevel_01();
}

void NetworkedGame::ReceivePacket(int type, GamePacket* payload, int source) {
	switch (type) {
	case Game_State_Sync: {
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
			player2Object->GetTransform().SetPosition(packet->position);
			player2Object->GetTransform().SetOrientation(packet->orientation);
			if (player2Object->GetPhysicsObject()) {
				player2Object->GetPhysicsObject()->SetLinearVelocity(packet->velocity);
			}
		}
		// CLIENT: Receives Player 1 updates from server
		else if (thisClient && packet->playerID == 0 && playerObject) {
			playerObject->GetTransform().SetPosition(packet->position);
			playerObject->GetTransform().SetOrientation(packet->orientation);
			if (playerObject->GetPhysicsObject()) {
				playerObject->GetPhysicsObject()->SetLinearVelocity(packet->velocity);
			}
		}
		break;
	}

	case Full_State: {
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

	case Objective_Update: {
		ScoreUpdatePacket* packet = (ScoreUpdatePacket*)payload;

		if (thisClient && subObjectiveManager) {
			subObjectiveManager->SetScore(packet->newScore);
		}
		else if (thisServer && subObjectiveManager) {
			int clientScore = packet->newScore;
			int serverScore = subObjectiveManager->GetCurrentScore();
			if (clientScore > serverScore) {
				subObjectiveManager->SetScore(clientScore);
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

void NavigationMesh::DrawNavMesh(bool drawTriangles, bool drawConnections) {
	if (!visualizationEnabled) {
		return;
	}

	// Calculate bounds for visualization
	if (allVerts.empty()) {
		return;
	}

	Vector3 minBounds = allVerts[0];
	Vector3 maxBounds = allVerts[0];

	for (const auto& vert : allVerts) {
		minBounds.x = std::min(minBounds.x, vert.x);
		minBounds.y = std::min(minBounds.y, vert.y);
		minBounds.z = std::min(minBounds.z, vert.z);

		maxBounds.x = std::max(maxBounds.x, vert.x);
		maxBounds.y = std::max(maxBounds.y, vert.y);
		maxBounds.z = std::max(maxBounds.z, vert.z);
	}

	// Draw navigation mesh bounds (red box)
	Debug::DrawLine(Vector3(minBounds.x, 0.1f, minBounds.z), Vector3(maxBounds.x, 0.1f, minBounds.z), Vector4(1, 0, 0, 1));
	Debug::DrawLine(Vector3(maxBounds.x, 0.1f, minBounds.z), Vector3(maxBounds.x, 0.1f, maxBounds.z), Vector4(1, 0, 0, 1));
	Debug::DrawLine(Vector3(maxBounds.x, 0.1f, maxBounds.z), Vector3(minBounds.x, 0.1f, maxBounds.z), Vector4(1, 0, 0, 1));
	Debug::DrawLine(Vector3(minBounds.x, 0.1f, maxBounds.z), Vector3(minBounds.x, 0.1f, minBounds.z), Vector4(1, 0, 0, 1));

	// Draw triangles
	if (drawTriangles) {
		for (const auto& tri : allTris) {
			if (tri.indices[0] >= 0 && tri.indices[0] < (int)allVerts.size() &&
				tri.indices[1] >= 0 && tri.indices[1] < (int)allVerts.size() &&
				tri.indices[2] >= 0 && tri.indices[2] < (int)allVerts.size()) {

				// Draw triangle edges in green
				Vector3 v0 = allVerts[tri.indices[0]];
				Vector3 v1 = allVerts[tri.indices[1]];
				Vector3 v2 = allVerts[tri.indices[2]];

				// Raise slightly above ground for visibility
				v0.y = 0.1f;
				v1.y = 0.1f;
				v2.y = 0.1f;

				Debug::DrawLine(v0, v1, Vector4(0, 1, 0, 1));
				Debug::DrawLine(v1, v2, Vector4(0, 1, 0, 1));
				Debug::DrawLine(v2, v0, Vector4(0, 1, 0, 1));

				// Draw small cross at triangle centroid
				Vector3 center = tri.centroid;
				center.y = 0.1f;

				Debug::DrawLine(center - Vector3(0.2f, 0, 0), center + Vector3(0.2f, 0, 0), Vector4(0, 1, 1, 1));
				Debug::DrawLine(center - Vector3(0, 0, 0.2f), center + Vector3(0, 0, 0.2f), Vector4(0, 1, 1, 1));
				Debug::DrawLine(center - Vector3(0, 0.2f, 0), center + Vector3(0, 0.2f, 0), Vector4(0, 1, 1, 1));
			}
		}
	}

	// Draw connections between triangles
	if (drawConnections) {
		for (const auto& tri : allTris) {
			for (int i = 0; i < 3; ++i) {
				if (tri.neighbours[i]) {
					// Draw connections in yellow (slightly above ground)
					Vector3 start = tri.centroid;
					Vector3 end = tri.neighbours[i]->centroid;
					start.y = 0.2f;
					end.y = 0.2f;

					Debug::DrawLine(start, end, Vector4(1, 1, 0, 0.5f));
				}
			}
		}
	}
}

