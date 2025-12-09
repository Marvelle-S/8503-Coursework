#include "Debug.h"

#include "StateMachine.h"
#include "StateTransition.h"
#include "State.h"

#include "GameServer.h"
#include "GameClient.h"

#include "NavigationGrid.h"
#include "NavigationMesh.h"

#include "TutorialGame.h"
#include "NetworkedGame.h"

#include "PushdownMachine.h"
#include "PushdownState.h"

#include "MainMenuState.h"

#include "BehaviourNode.h"
#include "BehaviourSelector.h"
#include "BehaviourSequence.h"
#include "BehaviourAction.h"

#include "PhysicsSystem.h"

#ifdef USEOPENGL
#include "GameTechRenderer.h"
#define CAN_COMPILE
#endif
#ifdef USEVULKAN
#include "GameTechVulkanRenderer.h"
#define CAN_COMPILE
#endif

using namespace NCL;
using namespace CSC8503;

#include <chrono>
#include <thread>
#include <sstream>

// Simple function to get local IP - just returns localhost for now
// User can check their actual IP using ipconfig/ifconfig externally
std::string GetLocalIPAddress() {
	// For now, just return localhost
	// Users can find their actual LAN IP using ipconfig (Windows) or ifconfig (Linux/Mac)
	return "127.0.0.1 (Use ipconfig/ifconfig to find your LAN IP)";
}

int main() {
	WindowInitialisation initInfo;
	initInfo.width = 1280;
	initInfo.height = 720;
	initInfo.windowTitle = "CSC8503 Glass Ball Game!";

	Window* w = Window::CreateGameWindow(initInfo);

	if (!w->HasInitialised()) {
		return -1;
	}

	// IMPORTANT: Only initialize NetworkBase ONCE at the start
	std::cout << "Initializing NetworkBase..." << std::endl;
	NetworkBase::Initialise();
	std::cout << "NetworkBase initialized successfully" << std::endl;

	// Creating temporary world and renderer for menu rendering
	GameWorld* menuWorld = new GameWorld();
	PhysicsSystem* menuPhysics = new PhysicsSystem(*menuWorld);

#ifdef USEOPENGL
	GameTechRenderer* menuRenderer = new GameTechRenderer(*menuWorld);
#endif

	// Create main menu state
	MainMenuState* mainMenu = new MainMenuState();

	// Simple menu loop
	bool inMenu = true;
	bool gameStarted = false;
	MultiplayerGameManager::GameMode selectedMode = MultiplayerGameManager::SINGLE_PLAYER;
	std::string selectedIP = "";

	std::cout << "=== MAIN MENU Initialized===" << std::endl;
	std::cout << "Use up/down arrows to navigate" << std::endl;
	std::cout << "Press ENTER to select" << std::endl;

	w->GetTimer().GetTimeDeltaSeconds(); // Reset timer

	while (w->UpdateWindow() && inMenu) {
		float dt = w->GetTimer().GetTimeDeltaSeconds();

		// Update menu state
		PushdownState* dummyState = nullptr;
		mainMenu->OnUpdate(dt, &dummyState);

		// Render the menu
		menuRenderer->Update(dt);
		menuRenderer->Render();
		Debug::UpdateRenderables(dt);

		// Check for menu selection - ONLY process if not currently entering IP
		if (w->GetKeyboard()->KeyPressed(KeyCodes::RETURN) && !mainMenu->IsEnteringIP()) {
			MainMenuState::MenuOption option = mainMenu->GetSelectedOption();

			switch (option) {
			case MainMenuState::SINGLE_PLAYER:
				selectedMode = MultiplayerGameManager::SINGLE_PLAYER;
				gameStarted = true;
				inMenu = false;
				std::cout << "Starting Single Player..." << std::endl;
				break;

			case MainMenuState::HOST_GAME:
				selectedMode = MultiplayerGameManager::MULTIPLAYER_HOST;
				gameStarted = true;
				inMenu = false;
				std::cout << "\n========================================" << std::endl;
				std::cout << "    HOSTING MULTIPLAYER GAME" << std::endl;
				std::cout << "========================================" << std::endl;
				std::cout << "Port: " << NetworkBase::GetDefaultPort() << std::endl;
				std::cout << "\nTo find your IP address:" << std::endl;
				std::cout << "  Windows: Open Command Prompt and type 'ipconfig'" << std::endl;
				std::cout << "  Linux/Mac: Open Terminal and type 'ifconfig'" << std::endl;
				std::cout << "\nLook for 'IPv4 Address' on your active network adapter" << std::endl;
				std::cout << "Share that IP with other players to connect!" << std::endl;
				std::cout << "\nFor testing on the same PC, use: 127.0.0.1" << std::endl;
				std::cout << "========================================\n" << std::endl;
				break;

			case MainMenuState::JOIN_GAME:
				if (mainMenu->IsIPConfirmed()) {
					selectedIP = mainMenu->GetEnteredIP();
					if (!selectedIP.empty()) {
						selectedMode = MultiplayerGameManager::MULTIPLAYER_CLIENT;
						gameStarted = true;
						inMenu = false;
						std::cout << "Connecting to " << selectedIP << "..." << std::endl;
					}
				}
				break;

			case MainMenuState::EXIT:
				std::cout << "Exiting game..." << std::endl;
				delete mainMenu;
				delete menuRenderer;
				delete menuPhysics;
				delete menuWorld;
				Window::DestroyGameWindow();
				NetworkBase::Destroy();
				return 0;
			}
		}

		// Allow ESC to exit from menu
		if (w->GetKeyboard()->KeyPressed(KeyCodes::ESCAPE)) {
			std::cout << "Exiting game..." << std::endl;
			delete mainMenu;
			delete menuRenderer;
			delete menuPhysics;
			delete menuWorld;
			Window::DestroyGameWindow();
			NetworkBase::Destroy();
			return 0;
		}
	}

	delete mainMenu;

	// Clean up menu renderer
	delete menuRenderer;
	delete menuPhysics;
	delete menuWorld;

	if (!gameStarted) {
		Window::DestroyGameWindow();
		NetworkBase::Destroy();
		return 0;
	}

	// Now start the actual game
	std::cout << "Initializing game world..." << std::endl;
	w->ShowOSPointer(false);
	w->LockMouseToWindow(true);

	GameWorld* world = new GameWorld();
	PhysicsSystem* physics = new PhysicsSystem(*world);

#ifdef USEOPENGL
	GameTechRenderer* renderer = new GameTechRenderer(*world);
#endif

	// Use NetworkedGame instead of TutorialGame for multiplayer support
	NetworkedGame* g = new NetworkedGame(*world, *renderer, *physics);

	// IMPORTANT: Initialize the level BEFORE multiplayer
	std::cout << "Loading level..." << std::endl;
	g->InitLevel_01();

	// Initialize multiplayer networking AFTER level is loaded
	std::cout << "Initializing multiplayer networking..." << std::endl;

	if (selectedMode == MultiplayerGameManager::MULTIPLAYER_HOST) {
		g->StartAsServer();
	}
	else if (selectedMode == MultiplayerGameManager::MULTIPLAYER_CLIENT) {
		// Parse IP string
		int a, b, c, d;
		if (sscanf_s(selectedIP.c_str(), "%d.%d.%d.%d", &a, &b, &c, &d) == 4) {
			g->StartAsClient(a, b, c, d);
		}
		else {
			std::cout << "ERROR: Invalid IP format!" << std::endl;
		}
	}

	std::cout << "Game started! Press ESC to exit." << std::endl;

	w->GetTimer().GetTimeDeltaSeconds(); // Reset delta time

	// Main game loop
	while (w->UpdateWindow() && !Window::GetKeyboard()->KeyDown(KeyCodes::ESCAPE)) {
		float dt = w->GetTimer().GetTimeDeltaSeconds();
		if (dt > 0.1f) {
			std::cout << "Warning: Frame took too long: " << dt << "s" << std::endl;
			continue;
		}

		g->UpdateGame(dt);
		world->UpdateWorld(dt);
		physics->Update(dt);
		renderer->Update(dt);
		renderer->Render();

		Debug::UpdateRenderables(dt);
	}

	std::cout << "Cleaning up..." << std::endl;

	delete g;
	delete renderer;
	delete physics;
	delete world;

	Window::DestroyGameWindow();
	NetworkBase::Destroy();

	std::cout << "Game closed successfully." << std::endl;
	return 0;
}