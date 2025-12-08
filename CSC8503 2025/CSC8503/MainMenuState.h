#pragma once
#include "PushdownState.h"
#include "Vector.h"
#include <string>

namespace NCL {
    namespace CSC8503 {
        class MainMenuState : public PushdownState {
        public:
            enum MenuOption {
                SINGLE_PLAYER = 0,
                HOST_GAME,
                JOIN_GAME,
                EXIT,
                NUM_OPTIONS
            };

            MainMenuState();
            ~MainMenuState();

            PushdownResult OnUpdate(float dt, PushdownState** newState) override;
            void OnAwake() override;
            void OnSleep() override;

            MenuOption GetSelectedOption() const { return selectedOption; }
            std::string GetEnteredIP() const { return ipAddress; }
            bool IsIPConfirmed() const { return ipConfirmed; }
            bool IsEnteringIP() const { return enteringIP; }

        protected:
            void HandleInput();
            void RenderMenu();
            void UpdateIPInput();

            MenuOption selectedOption;
            bool enteringIP;
            std::string ipAddress;
            int cursorPosition;
            float ipEntryTimer;
            bool ipConfirmed;

            // Colors for rendering
            Maths::Vector4 normalColor;
            Maths::Vector4 selectedColor;
            Maths::Vector4 backgroundColor;
        };
    }
}