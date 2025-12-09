// Add this to your MultiplayerGameManager.cpp

#include "MultiplayerGameManager.h"
#include "GameServer.h"
#include "GameClient.h"
#include "GameObject.h"
#include "GameWorld.h"
#include "PhysicsObject.h"
#include "NetworkBase.h"

using namespace NCL;
using namespace CSC8503;

MultiplayerGameManager::MultiplayerGameManager() {
    mode = SINGLE_PLAYER;
    server = nullptr;
    client = nullptr;
    player1 = nullptr;
    player2 = nullptr;
    carryObject = nullptr;
    gameWorld = nullptr;
}

MultiplayerGameManager::~MultiplayerGameManager() {
    if (server) {
        delete server;
        server = nullptr;
    }
    if (client) {
        delete client;
        client = nullptr;
    }
}

void MultiplayerGameManager::InitializeSinglePlayer() {
    mode = SINGLE_PLAYER;
    std::cout << "Running in Single Player mode" << std::endl;
}

bool MultiplayerGameManager::InitializeAsHost() {
    std::cout << "\n=== Initializing as HOST ===" << std::endl;

    // Create server
    server = new GameServer(NetworkBase::GetDefaultPort(), 4);

    if (!server) {
        std::cout << "ERROR: Failed to create server!" << std::endl;
        return false;
    }

    if (gameWorld) {
        server->SetGameWorld(*gameWorld);
    }

    mode = MULTIPLAYER_HOST;
    std::cout << "Successfully initialized as HOST" << std::endl;
    return true;
}

bool MultiplayerGameManager::InitializeAsClient(const std::string& ipAddress) {
    std::cout << "\n=== Initializing as CLIENT ===" << std::endl;
    std::cout << "Connecting to: " << ipAddress << std::endl;

    // Parse IP address
    int a, b, c, d;
    if (sscanf_s(ipAddress.c_str(), "%d.%d.%d.%d", &a, &b, &c, &d) != 4) {
        std::cout << "ERROR: Invalid IP format!" << std::endl;
        return false;
    }

    // Create client
    client = new GameClient();

    if (!client) {
        std::cout << "ERROR: Failed to create client!" << std::endl;
        return false;
    }

    // Attempt connection
    std::cout << "Attempting to connect..." << std::endl;
    if (!client->Connect(a, b, c, d, NetworkBase::GetDefaultPort())) {
        std::cout << "ERROR: Failed to connect to server!" << std::endl;
        delete client;
        client = nullptr;
        return false;
    }

    mode = MULTIPLAYER_CLIENT;
    std::cout << "Successfully connected as CLIENT" << std::endl;
    return true;
}

void MultiplayerGameManager::Update(float dt) {
    if (mode == MULTIPLAYER_HOST && server) {
        server->UpdateServer();
    }
    else if (mode == MULTIPLAYER_CLIENT && client) {
        client->UpdateClient();
    }

    // Update carry object weight based on nearby players
    UpdateCarryObjectWeight();
}

bool MultiplayerGameManager::AreBothPlayersNearObject() {
    if (mode == SINGLE_PLAYER || !carryObject || !player1) {
        return false;
    }

    if (!player2) {
        return false; // No second player yet
    }

    Vector3 objectPos = carryObject->GetTransform().GetPosition();
    Vector3 p1Pos = player1->GetTransform().GetPosition();
    Vector3 p2Pos = player2->GetTransform().GetPosition();

    float pickupRange = 5.0f;

    Vector3 diff1 = objectPos - p1Pos;
    float dist1 = sqrt(diff1.x * diff1.x + diff1.y * diff1.y + diff1.z * diff1.z);

    Vector3 diff2 = objectPos - p2Pos;
    float dist2 = sqrt(diff2.x * diff2.x + diff2.y * diff2.y + diff2.z * diff2.z);

    return (dist1 <= pickupRange && dist2 <= pickupRange);
}

bool MultiplayerGameManager::CanPickUpObject() {
    if (mode == SINGLE_PLAYER) {
        return true; // In single player, always allow pickup
    }

    // In multiplayer, require both players near object
    return AreBothPlayersNearObject();
}

void MultiplayerGameManager::UpdateCarryObjectWeight() {
    if (!carryObject || !carryObject->GetPhysicsObject()) {
        return;
    }

    if (mode == SINGLE_PLAYER) {
        // Normal weight in single player
        carryObject->GetPhysicsObject()->SetInverseMass(2.5f);
    }
    else if (AreBothPlayersNearObject()) {
        // Lighter when both players are near (cooperative carrying)
        carryObject->GetPhysicsObject()->SetInverseMass(5.0f); // Half the weight
    }
    else {
        // Heavy when only one player
        carryObject->GetPhysicsObject()->SetInverseMass(1.25f); // Double the weight
    }
}

void MultiplayerGameManager::SetGameWorld(GameWorld* world) {
    gameWorld = world;
    if (server) {
        server->SetGameWorld(*world);
    }
}

void MultiplayerGameManager::SetPlayer1(GameObject* p) {
    player1 = p;
}

void MultiplayerGameManager::SetPlayer2(GameObject* p) {
    player2 = p;
}

void MultiplayerGameManager::SetCarryObject(GameObject* obj) {
    carryObject = obj;
}

bool MultiplayerGameManager::IsMultiplayer() const {
    return mode != SINGLE_PLAYER;
}

bool MultiplayerGameManager::IsHost() const {
    return mode == MULTIPLAYER_HOST;
}

bool MultiplayerGameManager::IsClient() const {
    return mode == MULTIPLAYER_CLIENT;
}