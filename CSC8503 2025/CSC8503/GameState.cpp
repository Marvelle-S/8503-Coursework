#include "GameState.h"
#include "GameWorld.h"
#include "MultiplayerGameManager.h"
#include "Debug.h"
#include "Window.h"
#include <iostream>

using namespace NCL;
using namespace CSC8503;

GameState::GameState(MultiplayerGameManager* manager, GameWorld* world) {
    multiplayerManager = manager;
    gameWorld = world;
    isInitialized = false;
}

GameState::~GameState() {
}

PushdownState::PushdownResult GameState::OnUpdate(float dt, PushdownState** newState) {
    if (!isInitialized) {
        InitializeGame();
        isInitialized = true;
    }

    UpdateGame(dt);
    HandleGameplayInput();
    RenderGameHUD();

    return PushdownResult::NoChange;
}

void GameState::OnAwake() {
    std::cout << "Game State Active" << std::endl;
}

void GameState::OnSleep() {
    std::cout << "Game State Paused" << std::endl;
}

void GameState::InitializeGame() {
    // Game initialization logic here
    // Create players, objects, etc.
    std::cout << "Initializing game in "
        << (multiplayerManager->IsMultiplayer() ? "Multiplayer" : "Single Player")
        << " mode" << std::endl;
}

void GameState::UpdateGame(float dt) {
    // Update multiplayer manager
    if (multiplayerManager) {
        multiplayerManager->Update(dt);
    }

    // Update game world
    if (gameWorld) {
        gameWorld->UpdateWorld(dt);
    }
}

void GameState::HandleGameplayInput() {
    // Handle player input
    Window* window = Window::GetWindow();

    // Example: Press ESC to return to menu
    if (window->GetKeyboard()->KeyPressed(KeyCodes::ESCAPE)) {
        // Could transition back to menu state
    }
}

void GameState::RenderGameHUD() {
    if (!multiplayerManager) return;

    // Display multiplayer info
    if (multiplayerManager->IsMultiplayer()) {
        Vector2 hudPos(5, 5);
        std::string modeText = multiplayerManager->IsHost() ? "HOST" : "CLIENT";
        Debug::Print("Mode: " + modeText, hudPos, Vector4(1, 1, 0, 1));

        Vector2 rulesPos(5, 10);
        Debug::Print("Both players required to carry object!", rulesPos, Vector4(1, 0, 0, 1));

        if (multiplayerManager->CanPickUpObject()) {
            Vector2 statusPos(5, 15);
            Debug::Print("Both players near object - Can pick up!", statusPos, Vector4(0, 1, 0, 1));
        }
    }
}