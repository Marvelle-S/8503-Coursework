#include "MultiplayerGameManager.h"
#include "GameWorld.h"
#include "PhysicsObject.h"
#include <iostream>
#include <cmath>

using namespace NCL;
using namespace CSC8503;
using namespace Maths;

MultiplayerGameManager::MultiplayerGameManager() {
    gameMode = SINGLE_PLAYER;
    server = nullptr;
    client = nullptr;
    gameWorld = nullptr;
    player1 = nullptr;
    player2 = nullptr;
    carryObject = nullptr;
    originalCarryObjectMass = 1.0f;
    bothPlayersNearObject = false;
    networkUpdateTimer = 0.0f;
    networkUpdateInterval = 0.05f; // 20Hz update rate
    player1NetworkID = 0;
    player2NetworkID = 1;
    isConnected = false;
    proximityThreshold = 8.0f; // Distance both players must be within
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

bool MultiplayerGameManager::InitializeSinglePlayer() {
    gameMode = SINGLE_PLAYER;
    isConnected = false;
    std::cout << "Initialized in Single Player mode" << std::endl;
    return true;
}

bool MultiplayerGameManager::InitializeAsHost(int port) {
    gameMode = MULTIPLAYER_HOST;

    std::cout << "Attempting to create server on port " << port << "..." << std::endl;

    server = new GameServer(port, 2); // Max 2 clients (host + 1 client)

    if (!server->Initialise()) {
        std::cout << "Failed to initialize server on port " << port << std::endl;
        std::cout << "Possible solutions:" << std::endl;
        std::cout << "1. Port " << port << " may already be in use" << std::endl;
        std::cout << "2. Try running as administrator" << std::endl;
        std::cout << "3. Check Windows Firewall settings" << std::endl;
        std::cout << "4. Ensure ENet is properly initialized" << std::endl;
        delete server;
        server = nullptr;

        // Fall back to single player mode
        std::cout << "Falling back to Single Player mode..." << std::endl;
        gameMode = SINGLE_PLAYER;
        isConnected = false;
        return false;
    }

    // Register packet handlers
    server->RegisterPacketHandler(BasicNetworkMessages::Delta_State, this);
    server->RegisterPacketHandler(BasicNetworkMessages::Full_State, this);
    server->RegisterPacketHandler(BasicNetworkMessages::Player_Connected, this);

    isConnected = true;
    std::cout << "Successfully initialized as Host on port " << port << std::endl;
    return true;
}

bool MultiplayerGameManager::InitializeAsClient(const std::string& ipAddress, int port) {
    gameMode = MULTIPLAYER_CLIENT;

    std::cout << "Attempting to connect to " << ipAddress << ":" << port << "..." << std::endl;

    client = new GameClient();

    // Parse IP address (assumes format: xxx.xxx.xxx.xxx)
    int a, b, c, d;
    if (sscanf_s(ipAddress.c_str(), "%d.%d.%d.%d", &a, &b, &c, &d) != 4) {
        std::cout << "Invalid IP address format: " << ipAddress << std::endl;
        std::cout << "Expected format: xxx.xxx.xxx.xxx (e.g., 127.0.0.1)" << std::endl;
        delete client;
        client = nullptr;

        // Fall back to single player
        std::cout << "Falling back to Single Player mode..." << std::endl;
        gameMode = SINGLE_PLAYER;
        isConnected = false;
        return false;
    }

    if (!client->Connect(a, b, c, d, port)) {
        std::cout << "Failed to connect to server at " << ipAddress << ":" << port << std::endl;
        std::cout << "Make sure the server is running and accessible." << std::endl;
        delete client;
        client = nullptr;

        // Fall back to single player
        std::cout << "Falling back to Single Player mode..." << std::endl;
        gameMode = SINGLE_PLAYER;
        isConnected = false;
        return false;
    }
    std::cout << "Waiting for connection confirmation..." << std::endl;

    bool connectionConfirmed = false;
    float timeout = 5.0f; // 5 second timeout
    float elapsed = 0.0f;

    while (elapsed < timeout && !connectionConfirmed) {
        client->UpdateClient();

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        elapsed += 0.1f;

        // Enough time has passed -> just connect
        if (elapsed > 1.0f) {
            connectionConfirmed = true;
        }
    }

    if (!connectionConfirmed) {
        std::cout << "Connection timeout - server may not be available" << std::endl;
        delete client;
        client = nullptr;
        gameMode = SINGLE_PLAYER;
        isConnected = false;
        return false;
    }

    // Register packet handlers
    client->RegisterPacketHandler(BasicNetworkMessages::Delta_State, this);
    client->RegisterPacketHandler(BasicNetworkMessages::Full_State, this);
    client->RegisterPacketHandler(BasicNetworkMessages::Player_Connected, this);

    // Send connection notification
    PlayerConnectPacket connectPacket;
    connectPacket.playerID = player2NetworkID;
    strcpy_s(connectPacket.playerName, 32, "Player2");
    client->SendPacket(connectPacket);

    isConnected = true;
    std::cout << "Successfully connected to server at " << ipAddress << ":" << port << std::endl;
    return true;
}

void MultiplayerGameManager::Update(float dt) {
    if (!IsMultiplayer() || !isConnected) {
        return;
    }

    networkUpdateTimer += dt;

    UpdateNetworking();

    // Send position updates at regular intervals
    if (networkUpdateTimer >= networkUpdateInterval) {
        SendPlayerPositionUpdate();

        if (IsHost()) {
            SyncCarryObjectState();
        }

        networkUpdateTimer = 0.0f;
    }

    // Update carry object weight based on multiplayer rules
    UpdateCarryObjectWeight();
}

void MultiplayerGameManager::UpdateNetworking() {
    if (IsHost() && server) {
        server->UpdateServer();
    }
    else if (gameMode == MULTIPLAYER_CLIENT && client) {
        client->UpdateClient();
    }
}

void MultiplayerGameManager::SetCarryObject(GameObject* obj) {
    carryObject = obj;
    if (obj && obj->GetPhysicsObject()) {
        float invMass = obj->GetPhysicsObject()->GetInverseMass();
        originalCarryObjectMass = invMass > 0.0f ? 1.0f / invMass : 1.0f;
    }
}

void MultiplayerGameManager::SetPlayer1(GameObject* player) {
    player1 = player;
}

void MultiplayerGameManager::SetPlayer2(GameObject* player) {
    player2 = player;
}

void MultiplayerGameManager::SetGameWorld(GameWorld* world) {
    gameWorld = world;
    if (server) {
        server->SetGameWorld(*world);
    }
}

bool MultiplayerGameManager::CanPickUpObject() const {
    if (!IsMultiplayer()) {
        return true; // Single player can always pick up
    }

    // In multiplayer, both players must be near the object
    return AreBothPlayersNearObject();
}

bool MultiplayerGameManager::AreBothPlayersNearObject() const {
    if (!player1 || !player2 || !carryObject) {
        return false;
    }

    Vector3 objPos = carryObject->GetTransform().GetPosition();
    Vector3 p1Pos = player1->GetTransform().GetPosition();
    Vector3 p2Pos = player2->GetTransform().GetPosition();

    // Calculate distance manually
    Vector3 diff1 = objPos - p1Pos;
    Vector3 diff2 = objPos - p2Pos;
    float dist1 = sqrt(diff1.x * diff1.x + diff1.y * diff1.y + diff1.z * diff1.z);
    float dist2 = sqrt(diff2.x * diff2.x + diff2.y * diff2.y + diff2.z * diff2.z);

    return (dist1 < proximityThreshold) && (dist2 < proximityThreshold);
}

void MultiplayerGameManager::UpdateCarryObjectWeight() {
    if (!carryObject || !carryObject->GetPhysicsObject()) {
        return;
    }

    if (IsMultiplayer()) {
        // Make object twice as heavy in multiplayer
        float newMass = originalCarryObjectMass * 2.0f;
        carryObject->GetPhysicsObject()->SetInverseMass(1.0f / newMass);

        // Update whether both players are near
        bothPlayersNearObject = AreBothPlayersNearObject();
    }
    else {
        // Single player - use original mass
        carryObject->GetPhysicsObject()->SetInverseMass(1.0f / originalCarryObjectMass);
    }
}

int MultiplayerGameManager::GetRequiredPlayersForCarry() const {
    return IsMultiplayer() ? 2 : 1;
}

void MultiplayerGameManager::SendPlayerPositionUpdate() {
    if (!player1) return;

    PlayerPositionPacket packet;
    packet.playerID = IsHost() ? player1NetworkID : player2NetworkID;

    Vector3 pos = player1->GetTransform().GetPosition();
    packet.posX = pos.x;
    packet.posY = pos.y;
    packet.posZ = pos.z;

    Quaternion orient = player1->GetTransform().GetOrientation();
    packet.orientX = orient.x;
    packet.orientY = orient.y;
    packet.orientZ = orient.z;
    packet.orientW = orient.w;

    if (player1->GetPhysicsObject()) {
        Vector3 vel = player1->GetPhysicsObject()->GetLinearVelocity();
        packet.velX = vel.x;
        packet.velY = vel.y;
        packet.velZ = vel.z;
    }

    if (IsHost() && server) {
        server->SendGlobalPacket(packet);
    }
    else if (client) {
        client->SendPacket(packet);
    }
}

void MultiplayerGameManager::HandlePlayerPositionPacket(GamePacket* payload, int source) {
    PlayerPositionPacket* packet = (PlayerPositionPacket*)payload;

    // Determine which player to update
    GameObject* targetPlayer = nullptr;

    if (IsHost()) {
        // Host receives client's player position (player 2)
        if (packet->playerID == player2NetworkID) {
            targetPlayer = player2;
        }
    }
    else {
        // Client receives host's player position (player 1)
        if (packet->playerID == player1NetworkID) {
            targetPlayer = player2; // From client's perspective, remote player is stored in player2
        }
    }

    if (targetPlayer) {
        Vector3 pos(packet->posX, packet->posY, packet->posZ);
        Quaternion orient(packet->orientX, packet->orientY, packet->orientZ, packet->orientW);

        targetPlayer->GetTransform().SetPosition(pos);
        targetPlayer->GetTransform().SetOrientation(orient);

        if (targetPlayer->GetPhysicsObject()) {
            Vector3 vel(packet->velX, packet->velY, packet->velZ);
            targetPlayer->GetPhysicsObject()->SetLinearVelocity(vel);
        }
    }
}

void MultiplayerGameManager::SyncCarryObjectState() {
    if (!IsHost() || !carryObject) return;

    CarryObjectStatePacket packet;

    Vector3 pos = carryObject->GetTransform().GetPosition();
    packet.posX = pos.x;
    packet.posY = pos.y;
    packet.posZ = pos.z;

    packet.requiresBothPlayers = true;
    packet.isBeingCarried = false; // Can be extended based on game logic
    packet.carrierID = -1;
    packet.objectMass = originalCarryObjectMass * 2.0f;

    if (server) {
        server->SendGlobalPacket(packet);
    }
}

void MultiplayerGameManager::HandleCarryObjectStatePacket(GamePacket* payload) {
    if (IsHost()) return; // Clients only receive this

    CarryObjectStatePacket* packet = (CarryObjectStatePacket*)payload;

    if (carryObject) {
        Vector3 pos(packet->posX, packet->posY, packet->posZ);
        carryObject->GetTransform().SetPosition(pos);

        if (carryObject->GetPhysicsObject()) {
            carryObject->GetPhysicsObject()->SetInverseMass(1.0f / packet->objectMass);
        }
    }
}

void MultiplayerGameManager::ReceivePacket(int type, GamePacket* payload, int source) {
    switch (type) {
    case BasicNetworkMessages::Delta_State: {
        HandlePlayerPositionPacket(payload, source);
        break;
    }
    case BasicNetworkMessages::Full_State: {
        HandleCarryObjectStatePacket(payload);
        break;
    }
    case BasicNetworkMessages::Player_Connected: {
        PlayerConnectPacket* packet = (PlayerConnectPacket*)payload;
        std::cout << "Player connected: " << packet->playerName
            << " (ID: " << packet->playerID << ")" << std::endl;
        break;
    }
    case BasicNetworkMessages::String_Message: {
        StringPacket* strPacket = (StringPacket*)payload;
        std::cout << "Received message: " << strPacket->GetStringFromData() << std::endl;
        break;
    }
    default:
        std::cout << "Unhandled packet type: " << type << std::endl;
        break;
    }
}