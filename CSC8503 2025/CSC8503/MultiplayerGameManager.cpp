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
    std::cout << "\n=== Initializing MultiplayerGameManager as HOST ===" << std::endl;

    mode = MULTIPLAYER_HOST;

    std::cout << "MultiplayerGameManager set to HOST mode" << std::endl;
    std::cout << "NOTE: Actual server will be created by NetworkedGame" << std::endl;

    return true;
}

bool MultiplayerGameManager::InitializeAsClient(const std::string& ipAddress) {
    std::cout << "\n=== Initializing MultiplayerGameManager as CLIENT ===" << std::endl;

    mode = MULTIPLAYER_CLIENT;

    std::cout << "MultiplayerGameManager set to CLIENT mode" << std::endl;
    std::cout << "NOTE: Actual client connection will be handled by NetworkedGame" << std::endl;

    return true;
}

void MultiplayerGameManager::Update(float dt) {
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