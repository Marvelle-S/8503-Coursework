#include "SubObjectives.h"
#include "GameWorld.h"
#include "PhysicsObject.h"
#include "RenderObject.h"
#include "Debug.h"
#include <cstdlib>
#include <cmath>

using namespace NCL;
using namespace CSC8503;

// ============================================================================
// MovingObstacle Implementation
// ============================================================================

MovingObstacle::MovingObstacle(const Vector3& center, float radius, float speed)
    : GameObject(), circleCenter(center), circleRadius(radius), rotationSpeed(speed) {
    currentAngle = (rand() % 360) * (3.14159f / 180.0f); // Random starting angle
}

MovingObstacle::~MovingObstacle() {
}

void MovingObstacle::Update(float dt) {
    currentAngle += rotationSpeed * dt;

    // Keep angle in range [0, 2*PI]
    if (currentAngle > 6.28318f) {
        currentAngle -= 6.28318f;
    }

    // Calculate new position on circle
    float x = circleCenter.x + circleRadius * cos(currentAngle);
    float z = circleCenter.z + circleRadius * sin(currentAngle);

    GetTransform().SetPosition(Vector3(x, circleCenter.y, z));

    // Rotate the obstacle to face movement direction
    float facingAngle = currentAngle + 1.57079f; // +90 degrees
    Quaternion rotation = Quaternion::EulerAnglesToQuaternion(0, facingAngle * (180.0f / 3.14159f), 0);
    GetTransform().SetOrientation(rotation);
}

// ============================================================================
// CollectibleBall Implementation
// ============================================================================

CollectibleBall::CollectibleBall(int scoreVal)
    : GameObject(), scoreValue(scoreVal), collected(false) {
}

CollectibleBall::~CollectibleBall() {
}

void CollectibleBall::Collect() {
    collected = true;
    // Make invisible
    if (GetRenderObject()) {
        GetRenderObject()->SetColour(Vector4(0, 0, 0, 0));
    }
}

// ============================================================================
// MultiplierZone Implementation
// ============================================================================

MultiplierZone::MultiplierZone(float multiplier)
    : GameObject(), scoreMultiplier(multiplier), interactionProgress(0.0f),
    interactionDuration(3.0f), isInteracting(false), completed(false) {
}

MultiplierZone::~MultiplierZone() {
}

void MultiplierZone::Update(float dt) {
    if (isInteracting && !completed) {
        interactionProgress += dt;

        if (interactionProgress >= interactionDuration) {
            completed = true;
            interactionProgress = interactionDuration;
        }

        // Update color from blue to green based on progress
        float progress = interactionProgress / interactionDuration;
        Vector4 color = Vector4(0, progress, 1.0f - progress, 0.7f);
        if (GetRenderObject()) {
            GetRenderObject()->SetColour(color);
        }
    }
}

bool MultiplierZone::IsPlayerInZone(GameObject* player) {
    if (!player) return false;

    Vector3 diff = player->GetTransform().GetPosition() - GetTransform().GetPosition();
    float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);

    return distance < 5.0f; // Zone radius
}

void MultiplierZone::StartInteraction() {
    if (!completed) {
        isInteracting = true;
    }
}

void MultiplierZone::StopInteraction() {
    isInteracting = false;
}


SubObjectiveManager::SubObjectiveManager(GameWorld* world, NavigationGrid* navGrid, GameObject* player)
    : gameWorld(world), navGrid(navGrid), playerObject(player) {
    activeMultiplierZone = nullptr;
    currentScore = 0;
    currentMultiplier = 1.0f;
    multiplierZoneSpawnTimer = 0.0f;
}

SubObjectiveManager::~SubObjectiveManager() {
    Cleanup();

    // Clean up any remaining collectibles
    for (CollectibleBall* ball : collectibles) {
        delete ball;
    }
    collectibles.clear();

    // Clean up obstacles
    for (MovingObstacle* obs : obstacles) {
        delete obs;
    }
    obstacles.clear();
}

void SubObjectiveManager::Update(float dt) {
    multiplierZoneSpawnTimer += dt;
    if (multiplierZoneSpawnTimer >= MULTIPLIER_SPAWN_INTERVAL && !HasActiveMultiplierZone()) {
        if (cachedCubeMesh && cachedGlassMaterial) {
            SpawnMultiplierZone(cachedCubeMesh, *cachedGlassMaterial);
        }
        multiplierZoneSpawnTimer = 0.0f;
    }

    // FIX: Use deferred deletion instead of immediate deletion
    if (activeMultiplierZone && activeMultiplierZone->IsCompleted()) {
        currentMultiplier = activeMultiplierZone->GetMultiplier();

        // Option 1: Just make it invisible and mark as inactive (safest)
        if (activeMultiplierZone->GetRenderObject()) {
            activeMultiplierZone->GetRenderObject()->SetColour(Vector4(0, 0, 0, 0));
        }

        // Remove it from world WITHOUT deleting (pass false)
        gameWorld->RemoveGameObject(activeMultiplierZone, false);

        // Store pointer for later deletion
        completedZones.push_back(activeMultiplierZone);
        activeMultiplierZone = nullptr;
    }

    CheckCollectibles();
}

void SubObjectiveManager::SpawnMovingObstacles(int count, Rendering::Mesh* mesh, GameTechMaterial& material) {
    if (!navGrid) return;

    Vector3 offset = navGrid->GetWorldOffset();
    int nodeSize = navGrid->GetNodeSize();
    int gridWidth = navGrid->GetGridWidth();
    int gridHeight = navGrid->GetGridHeight();

    float centerX = (gridWidth * nodeSize) / 2.0f + offset.x;
    float centerZ = (gridHeight * nodeSize) / 2.0f + offset.z;

    for (int i = 0; i < count; ++i) {
        float radius = 30.0f + (i * 15.0f);
        float speed = 0.5f + ((rand() % 100) / 200.0f);

        Vector3 center = Vector3(centerX, 5, centerZ);
        MovingObstacle* obstacle = new MovingObstacle(center, radius, speed);

        Vector3 obstacleSize = Vector3(2, 4, 2);
        AABBVolume* volume = new AABBVolume(obstacleSize);
        obstacle->SetBoundingVolume(volume);

        obstacle->GetTransform().SetScale(obstacleSize * 2.0f);

        // Set up rendering with provided mesh and material
        obstacle->SetRenderObject(new RenderObject(obstacle->GetTransform(), mesh, material));
        obstacle->GetRenderObject()->SetColour(Vector4(0.5f, 0.5f, 0.5f, 1)); // Gray

        PhysicsObject* physObj = new PhysicsObject(obstacle->GetTransform(), obstacle->GetBoundingVolume());
        physObj->SetInverseMass(0);
        physObj->InitCubeInertia();
        obstacle->SetPhysicsObject(physObj);

        obstacles.push_back(obstacle);
        gameWorld->AddGameObject(obstacle);
    }
}

void SubObjectiveManager::SpawnCollectibleBalls(int count, Rendering::Mesh* mesh, GameTechMaterial& material) {
    if (!navGrid) return;

    for (int i = 0; i < count; ++i) {
        Vector3 position = GetRandomNavGridPosition();
        position.y = 2.0f; // Hover slightly above ground

        while (!IsPositionClear(position, 3.0f)) {
            position = GetRandomNavGridPosition();
            position.y = 2.0f;
        }

        CollectibleBall* ball = new CollectibleBall(1);

        SphereVolume* volume = new SphereVolume(0.5f);
        ball->SetBoundingVolume(volume);

        ball->GetTransform()
            .SetScale(Vector3(1, 1, 1))
            .SetPosition(position);

        // Set up rendering
        ball->SetRenderObject(new RenderObject(ball->GetTransform(), mesh, material));
        ball->GetRenderObject()->SetColour(Vector4(1, 1, 0, 1)); // Yellow

        PhysicsObject* physObj = new PhysicsObject(ball->GetTransform(), ball->GetBoundingVolume());
        physObj->SetInverseMass(0);
        physObj->InitSphereInertia();
        ball->SetPhysicsObject(physObj);

        collectibles.push_back(ball);
        gameWorld->AddGameObject(ball);
    }
}

void SubObjectiveManager::SpawnMultiplierZone(Rendering::Mesh* mesh, GameTechMaterial& material) {
    if (!navGrid || activeMultiplierZone) return;

    Vector3 position = GetRandomNavGridPosition();
    position.y = -1.0f; // Slightly below ground level

    while (!IsPositionClear(position, 6.0f)) {
        position = GetRandomNavGridPosition();
        position.y = -1.0f;
    }

    float multiplier = 2.0f;
    activeMultiplierZone = new MultiplierZone(multiplier);

    Vector3 zoneSize = Vector3(4, 0.5f, 4);
    AABBVolume* volume = new AABBVolume(zoneSize);
    activeMultiplierZone->SetBoundingVolume(volume);

    activeMultiplierZone->GetTransform()
        .SetScale(zoneSize * 2.0f)
        .SetPosition(position);

    // Set up rendering with transparency
    activeMultiplierZone->SetRenderObject(new RenderObject(activeMultiplierZone->GetTransform(), mesh, material));
    activeMultiplierZone->GetRenderObject()->SetColour(Vector4(0, 0, 1, 0.7f)); // Blue transparent

    PhysicsObject* physObj = new PhysicsObject(activeMultiplierZone->GetTransform(), activeMultiplierZone->GetBoundingVolume());
    physObj->SetInverseMass(0);
    physObj->InitCubeInertia();
    activeMultiplierZone->SetPhysicsObject(physObj);

    gameWorld->AddGameObject(activeMultiplierZone);
}

void SubObjectiveManager::CheckCollectibles() {
    if (!playerObject) return;

    Vector3 playerPos = playerObject->GetTransform().GetPosition();
    std::vector<CollectibleBall*> toRemove;

    for (CollectibleBall* ball : collectibles) {
        if (ball && !ball->IsCollected()) {
            Vector3 ballPos = ball->GetTransform().GetPosition();
            Vector3 diff = playerPos - ballPos;
            float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);

            if (distance < 2.0f) { // Collection radius
                ball->Collect();
                int points = ball->GetScoreValue();
                AddScore(points);

                // Remove from game world WITHOUT deleting yet (safe removal)
                gameWorld->RemoveGameObject(ball, false);
                toRemove.push_back(ball);
            }
        }
    }

    // Remove collected balls from our tracking list
    for (CollectibleBall* ball : toRemove) {
        auto it = std::find(collectibles.begin(), collectibles.end(), ball);
        if (it != collectibles.end()) {
            collectibles.erase(it);
        }
        // Store for cleanup later
        collectedBalls.push_back(ball);
    }
}

void SubObjectiveManager::CheckMultiplierInteraction(bool interactPressed, bool isCarryingObject) {
    if (!activeMultiplierZone || activeMultiplierZone->IsCompleted() || isCarryingObject) {
        if (activeMultiplierZone) {
            activeMultiplierZone->StopInteraction();
        }
        return;
    }

    bool inZone = activeMultiplierZone->IsPlayerInZone(playerObject);

    if (inZone && interactPressed) {
        activeMultiplierZone->StartInteraction();
    }
    else {
        activeMultiplierZone->StopInteraction();
    }
}

void SubObjectiveManager::AddScore(int points) {
    int actualPoints = (int)(points * currentMultiplier);
    currentScore += actualPoints;

    // Reset multiplier after use
    if (currentMultiplier > 1.0f) {
        currentMultiplier = 1.0f;
    }
}

int SubObjectiveManager::GetCollectiblesRemaining() const {
    int count = 0;
    for (CollectibleBall* ball : collectibles) {
        if (ball && !ball->IsCollected()) {
            count++;
        }
    }
    return count;
}

bool SubObjectiveManager::HasActiveMultiplierZone() const {
    return activeMultiplierZone != nullptr && !activeMultiplierZone->IsCompleted();
}

Vector3 SubObjectiveManager::GetRandomNavGridPosition() {
    if (!navGrid) return Vector3(0, 0, 0);

    int nodeSize = navGrid->GetNodeSize();
    int gridWidth = navGrid->GetGridWidth();
    int gridHeight = navGrid->GetGridHeight();
    Vector3 offset = navGrid->GetWorldOffset();

    float maxX = (gridWidth - 1) * nodeSize;
    float maxZ = (gridHeight - 1) * nodeSize;

    float x = (rand() % (int)maxX);
    float z = (rand() % (int)maxZ);

    return Vector3(x, 0, z) + offset;
}

bool SubObjectiveManager::IsPositionClear(const Vector3& position, float clearanceRadius) {
    // Check against player
    if (playerObject) {
        Vector3 diff = playerObject->GetTransform().GetPosition() - position;
        float distance = sqrt(diff.x * diff.x + diff.z * diff.z);
        if (distance < clearanceRadius + 5.0f) return false;
    }

    // Check against obstacles
    for (MovingObstacle* obs : obstacles) {
        if (obs) {
            Vector3 diff = obs->GetTransform().GetPosition() - position;
            float distance = sqrt(diff.x * diff.x + diff.z * diff.z);
            if (distance < clearanceRadius + 5.0f) return false;
        }
    }

    // Check against other collectibles
    for (CollectibleBall* ball : collectibles) {
        if (ball && !ball->IsCollected()) {
            Vector3 diff = ball->GetTransform().GetPosition() - position;
            float distance = sqrt(diff.x * diff.x + diff.z * diff.z);
            if (distance < clearanceRadius) return false;
        }
    }

    return true;
}

void SubObjectiveManager::SetMeshReferences(Rendering::Mesh* cube, GameTechMaterial& glass) {
    cachedCubeMesh = cube;
    cachedGlassMaterial = &glass;
}


void SubObjectiveManager::Cleanup() {
    for (MultiplierZone* zone : completedZones) {
        delete zone;
    }
    completedZones.clear();

    for (CollectibleBall* ball : collectedBalls) {
        delete ball;
    }
    collectedBalls.clear();
}