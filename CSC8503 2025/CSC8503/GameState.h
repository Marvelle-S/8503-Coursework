#pragma once
#include "PushdownState.h"

namespace NCL {
    namespace CSC8503 {
        class MultiplayerGameManager;
        class GameWorld;

        class GameState : public PushdownState {
        public:
            GameState(MultiplayerGameManager* manager, GameWorld* world);
            ~GameState();

            PushdownResult OnUpdate(float dt, PushdownState** newState) override;
            void OnAwake() override;
            void OnSleep() override;

        protected:
            void InitializeGame();
            void UpdateGame(float dt);
            void HandleGameplayInput();
            void RenderGameHUD();

            MultiplayerGameManager* multiplayerManager;
            GameWorld* gameWorld;
            bool isInitialized;
        };
    }
}