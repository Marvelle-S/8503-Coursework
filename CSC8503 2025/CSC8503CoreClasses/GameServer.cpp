#include "GameServer.h"
#include "GameWorld.h"
#include "./enet/enet.h"
using namespace NCL;
using namespace CSC8503;

GameServer::GameServer(int onPort, int maxClients)	{
	port		= onPort;
	clientMax	= maxClients;
	clientCount = 0;
	netHandle	= nullptr;
	Initialise();
}

GameServer::~GameServer()	{
	Shutdown();
}

void GameServer::Shutdown() {
	SendGlobalPacket(BasicNetworkMessages::Shutdown);
	enet_host_destroy(netHandle);
	netHandle = nullptr;
}

bool GameServer::Initialise() {
	// Debugging hosting failure (again again)

	std::cout << "GameServer::Initialise() - Starting..." << std::endl;
	std::cout << "Port: " << port << std::endl;
	std::cout << "Max clients: " << clientMax << std::endl;

	ENetAddress address;
	address.host = ENET_HOST_ANY;
	address.port = port;

	std::cout << "Calling enet_host_create..." << std::endl;
	netHandle = enet_host_create(&address, clientMax, 1, 0, 0);

	if (netHandle == nullptr) {
		std::cout << __FUNCTION__ << "Failed to create ENet server host (NULL)!" << std::endl;

		// Try to get more info about why it failed
		std::cout << "Trying alternative port 12345..." << std::endl;
		address.port = 12345;
		netHandle = enet_host_create(&address, clientMax, 1, 0, 0);

		if (netHandle == nullptr) {
			std::cout << "Alternative port also failed - likely ENet not initialized" << std::endl;
			return false;
		}
		else {
			std::cout << "SUCCESS on port 12345!" << std::endl;
			port = 12345;
			return true;
		}
	}

	std::cout << "Server initialized successfully!" << std::endl;
	return true;
}

bool GameServer::SendGlobalPacket(int msgID) {
	GamePacket packet;
	packet.type = msgID;
	return SendGlobalPacket(packet);
}

bool GameServer::SendGlobalPacket(GamePacket& packet) {
	ENetPacket* dataPacket = enet_packet_create(&packet, packet.GetTotalSize(), 0);
	enet_host_broadcast(netHandle, 0, dataPacket);
	return true;
}

void GameServer::UpdateServer() {
	if (!netHandle) {
		return;
	}
	ENetEvent event;
	while (enet_host_service(netHandle, &event, 0) > 0) {
		int type = event.type;
		ENetPeer* p = event.peer;
		int peer = p->incomingPeerID;

		switch (event.type) {
			case ENET_EVENT_TYPE_CONNECT: {
				std::cout << "A new client connected to the server!" << std::endl;
			}break;
			case ENET_EVENT_TYPE_RECEIVE: {
				GamePacket* packet = (GamePacket*)event.packet->data;
				ProcessPacket(packet, peer);
			}break;
			case ENET_EVENT_TYPE_DISCONNECT: {
				std::cout << "A client disconnected from the server!" << std::endl;
			}break;
		}
		enet_packet_destroy(event.packet);
	}
}

void GameServer::SetGameWorld(GameWorld &g) {
	gameWorld = &g;
}