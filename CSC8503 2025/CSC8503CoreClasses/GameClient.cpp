#include "GameClient.h"
#include "./enet/enet.h"
using namespace NCL;
using namespace CSC8503;

GameClient::GameClient()	{
	netHandle = enet_host_create(nullptr, 1, 1, 0, 0);
}

GameClient::~GameClient()	{
	enet_host_destroy(netHandle);
}

bool GameClient::Connect(uint8_t a, uint8_t b, uint8_t c, uint8_t d, int portNum) {
	ENetAddress address;
	address.port = portNum;
	address.host = (d << 24) | (c << 16) | (b << 8) | (a);

	netPeer = enet_host_connect(netHandle, &address, 2, 0);

	if (netPeer == nullptr) {
		return false;
	}

	// Wait for connection event (with timeout)
	ENetEvent event;
	if (enet_host_service(netHandle, &event, 3000) > 0 &&
		event.type == ENET_EVENT_TYPE_CONNECT) {
		std::cout << "Connection to server succeeded!" << std::endl;
		isConnected = true;
		return true;
	}

	std::cout << "Connection to server failed!" << std::endl;
	enet_peer_reset(netPeer);
	netPeer = nullptr;
	isConnected = false;
	return false;
}

void GameClient::UpdateClient() {
	if (netHandle == nullptr) {
		return;
	}
	// Handle all incoming events

	ENetEvent event;
	while (enet_host_service(netHandle, &event, 0) > 0) {
		switch (event.type) {
			case ENET_EVENT_TYPE_CONNECT: {
				std::cout << "Client connected to server!" << std::endl;
			}break;
			case ENET_EVENT_TYPE_RECEIVE: {
				GamePacket* packet = (GamePacket*)event.packet->data;
				ProcessPacket(packet);
			}break;
			case ENET_EVENT_TYPE_DISCONNECT: {
				std::cout << "Client disconnected from server!" << std::endl;
			}break;
		}
		enet_packet_destroy(event.packet);
	}
}

void GameClient::SendPacket(GamePacket&  payload) {
	ENetPacket* dataPacket = enet_packet_create(&payload,payload.GetTotalSize(), 0);
	enet_peer_send(netPeer, 0, dataPacket);
}
