#include "MainMenuState.h"
#include "Window.h"
#include "Debug.h"

using namespace NCL;
using namespace CSC8503;
using namespace Maths;

MainMenuState::MainMenuState() {
    selectedOption = SINGLE_PLAYER;
    enteringIP = false;
    ipAddress = "127.0.0.1";
    cursorPosition = 0;
    ipEntryTimer = 0.0f;
    ipConfirmed = false;

    normalColor = Vector4(0.0f, 0.0f, 0.0f, 1.0f);      // Black
    selectedColor = Vector4(1.0f, 0.0f, 0.0f, 1.0f);    // Red
    backgroundColor = Vector4(1.0f, 1.0f, 1.0f, 1.0f);  // White
}

MainMenuState::~MainMenuState() {
}

PushdownState::PushdownResult MainMenuState::OnUpdate(float dt, PushdownState** newState) {
    HandleInput();
    RenderMenu();

    if (enteringIP) {
        UpdateIPInput();
    }

    return PushdownResult::NoChange;
}

void MainMenuState::OnAwake() {
    std::cout << "Main Menu Loaded" << std::endl;
}

void MainMenuState::OnSleep() {
    std::cout << "Main Menu Closed" << std::endl;
}

void MainMenuState::HandleInput() {
    if (enteringIP) {
        return; // Handle IP input separately
    }

    Window* window = Window::GetWindow();

    // Navigate menu with arrow keys
    if (window->GetKeyboard()->KeyPressed(KeyCodes::DOWN)) {
        selectedOption = (MenuOption)((selectedOption + 1) % NUM_OPTIONS);
    }

    if (window->GetKeyboard()->KeyPressed(KeyCodes::UP)) {
        selectedOption = (MenuOption)((selectedOption - 1 + NUM_OPTIONS) % NUM_OPTIONS);
    }

    // Select option with Enter
    if (window->GetKeyboard()->KeyPressed(KeyCodes::RETURN)) {
        if (selectedOption == JOIN_GAME) {
            enteringIP = true;
            ipEntryTimer = 0.0f; // Reset timer when entering IP mode
            ipConfirmed = false; // Reset confirmation flag
        }
        else if (selectedOption == EXIT) {
            // Game will handle exit
        }
    }
}

void MainMenuState::UpdateIPInput() {
    Window* window = Window::GetWindow();

    // Allow backspace to delete characters
    if (window->GetKeyboard()->KeyPressed(KeyCodes::BACK)) {
        if (!ipAddress.empty()) {
            ipAddress.pop_back();
        }
    }

    // Allow Enter to confirm IP
    if (window->GetKeyboard()->KeyPressed(KeyCodes::RETURN) && ipEntryTimer >= 1.0f) {
		ipConfirmed = true;
        enteringIP = false;
    }

    // Allow ESC to cancel IP entry
    if (window->GetKeyboard()->KeyPressed(KeyCodes::ESCAPE)) {
        enteringIP = false;
        ipAddress = "127.0.0.1";
    }

    // Number input (main keyboard only to avoid KeyCodes issues)
    if (window->GetKeyboard()->KeyPressed(KeyCodes::NUM0)) ipAddress += "0";
    if (window->GetKeyboard()->KeyPressed(KeyCodes::NUM1)) ipAddress += "1";
    if (window->GetKeyboard()->KeyPressed(KeyCodes::NUM2)) ipAddress += "2";
    if (window->GetKeyboard()->KeyPressed(KeyCodes::NUM3)) ipAddress += "3";
    if (window->GetKeyboard()->KeyPressed(KeyCodes::NUM4)) ipAddress += "4";
    if (window->GetKeyboard()->KeyPressed(KeyCodes::NUM5)) ipAddress += "5";
    if (window->GetKeyboard()->KeyPressed(KeyCodes::NUM6)) ipAddress += "6";
    if (window->GetKeyboard()->KeyPressed(KeyCodes::NUM7)) ipAddress += "7";
    if (window->GetKeyboard()->KeyPressed(KeyCodes::NUM8)) ipAddress += "8";
    if (window->GetKeyboard()->KeyPressed(KeyCodes::NUM9)) ipAddress += "9";

    // Period
    if (window->GetKeyboard()->KeyPressed(KeyCodes::PERIOD)) {
        if (ipAddress.length() < 15) {
            ipAddress += ".";
        }
    }
}

void MainMenuState::RenderMenu() {
    // Menu title
    Debug::Print("GLASS DELIVERY GAME MENU", Vector2(35.0f, 20.0f), Vector4(0.0f, 0.0f, 0.0f, 1.0f));

    // Menu options
    std::string options[NUM_OPTIONS] = {
        "Single Player",
        "Host Game",
        "Join Game",
        "Exit"
    };

    for (int i = 0; i < NUM_OPTIONS; ++i) {
        Vector2 optionPos(40.0f, 35.0f + (i * 8.0f));
        Vector4 color = (i == selectedOption) ? selectedColor : normalColor;

        std::string displayText = options[i];
        if (i == selectedOption) {
            displayText = "> " + displayText;
        }

        Debug::Print(displayText, optionPos, color);
    }

    // Display IP input if entering
    if (enteringIP) {
        ipEntryTimer += 0.001f;
        Debug::Print("Enter IP Address:", Vector2(30.0f, 65.0f), Vector4(0.0f, 0.0f, 0.0f, 1.0f));
        Debug::Print(ipAddress + "_", Vector2(30.0f, 72.0f), Vector4(0.0f, 0.0f, 1.0f, 1.0f));

        // Show different message based on timer
        if (ipEntryTimer < 1.0f) {
            float remaining = 1.0f - ipEntryTimer;
            Debug::Print("Please wait " + std::to_string((int)remaining + 1) + " seconds...",
                Vector2(25.0f, 80.0f), Vector4(1.0f, 0.5f, 0.0f, 1.0f));
        }
        else {
            Debug::Print("Press ENTER to confirm, ESC to cancel",
                Vector2(25.0f, 80.0f), Vector4(0.5f, 0.5f, 0.5f, 1.0f));
        }
    }
}