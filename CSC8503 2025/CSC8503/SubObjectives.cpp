#include "SubObjectives.h"
#include "GameWorld.h"
#include "PhysicsObject.h"
#include "RenderObject.h"
#include "Debug.h"
#include <cstdlib>
#include <cmath>

using namespace NCL;
using namespace CSC8503;

MovingObstacle::MovingObstacle(const Vector3& center, float radius, float speed)
    : GameObject(), circleCenter(center), circleRadius(radius), rotationSpeed(speed) {
    currentAngle = (rand() % 360) * (3.14159f / 180.0f);
}

MovingObstacle::~MovingObstacle() {
}

void MovingObstacle::Update(float dt) {
    currentAngle += rotationSpeed * dt;

    if (currentAngle > 6.28318f) {
        currentAngle -= 6.28318f;
    }

    float x = circleCenter.x + circleRadius * cos(currentAngle);
    float z = circleCenter.z + circleRadius * sin(currentAngle);

    GetTransform().SetPosition(Vector3(x, circleCenter.y, z));

    float facingAngle = currentAngle + 1.57079f;
    Quaternion rotation = Quaternion::EulerAnglesToQuaternion(0, facingAngle * (180.0f / 3.14159f), 0);
    GetTransform().SetOrientation(rotation);
}

CollectibleBall::CollectibleBall(int scoreVal)
    : GameObject(), scoreValue(scoreVal), collected(false) {
}

CollectibleBall::~CollectibleBall() {
}

void CollectibleBall::Collect() {
    collected = true;
    if (GetRenderObject()) {
        GetRenderObject()->SetColour(Vector4(0, 0, 0, 0));
    }
}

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

    return distance < 5.0f;
}

void MultiplierZone::StartInteraction() {
    if (!completed) {
        isInteracting = true;
    }
}

void MultiplierZone::StopInteraction() {
    isInteracting = false;
}

// UPDATED CONSTRUCTOR: Now takes NavigationMesh
SubObjectiveManager::SubObjectiveManager(GameWorld* world, NavigationMesh* navMeshMap, GameObject* player)
    : gameWorld(world), navMesh(navMeshMap), playerObject(player), player2Object(nullptr) {
    activeMultiplierZone = nullptr;
    currentScore = 0;
    currentMultiplier = 1.0f;
    multiplierZoneSpawnTimer = 0.0f;
}

SubObjectiveManager::~SubObjectiveManager() {
    Cleanup();

    for (CollectibleBall* ball : collectibles) {
        delete ball;
    }
    collectibles.clear();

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

    if (activeMultiplierZone && activeMultiplierZone->IsCompleted()) {
        currentMultiplier = activeMultiplierZone->GetMultiplier();

        if (activeMultiplierZone->GetRenderObject()) {
            activeMultiplierZone->GetRenderObject()->SetColour(Vector4(0, 0, 0, 0));
        }

        gameWorld->RemoveGameObject(activeMultiplierZone, false);
        completedZones.push_back(activeMultiplierZone);
        activeMultiplierZone = nullptr;
    }

    CheckCollectibles();
}

void SubObjectiveManager::SpawnMovingObstacles(int count, Rendering::Mesh* mesh, GameTechMaterial& material) {
    if (!navMesh) {
        std::cout << "ERROR: NavMesh is null, cannot spawn obstacles!" << std::endl;
        return;
    }

    // UPDATED: Use NavMesh center for obstacles
    // Calculate approximate center from the map (based on your Level_01 layout)
    Vector3 center = Vector3(15, 5, 15);  // Approximate map center

    std::cout << "Spawning " << count << " moving obstacles around center..." << std::endl;

    for (int i = 0; i < count; ++i) {
        float radius = 15.0f + (i * 8.0f);  // Smaller radii to fit within NavMesh
        float speed = 0.5f + ((rand() % 100) / 200.0f);

        MovingObstacle* obstacle = new MovingObstacle(center, radius, speed);

        Vector3 obstacleSize = Vector3(2, 4, 2);
        AABBVolume* volume = new AABBVolume(obstacleSize);
        obstacle->SetBoundingVolume(volume);

        obstacle->GetTransform().SetScale(obstacleSize * 2.0f);

        obstacle->SetRenderObject(new RenderObject(obstacle->GetTransform(), mesh, material));
        obstacle->GetRenderObject()->SetColour(Vector4(0.5f, 0.5f, 0.5f, 1));

        PhysicsObject* physObj = new PhysicsObject(obstacle->GetTransform(), obstacle->GetBoundingVolume());
        physObj->SetInverseMass(0);
        physObj->InitCubeInertia();
        obstacle->SetPhysicsObject(physObj);

        obstacles.push_back(obstacle);
        gameWorld->AddGameObject(obstacle);
    }

    std::cout << "Successfully spawned " << count << " moving obstacles" << std::endl;
}

void SubObjectiveManager::SpawnCollectibleBalls(int count, Rendering::Mesh* mesh, GameTechMaterial& material) {
    if (!navMesh) {
        std::cout << "ERROR: NavMesh is null, cannot spawn collectibles!" << std::endl;
        return;
    }

    std::cout << "Spawning " << count << " collectible balls on NavMesh..." << std::endl;

    int successfulSpawns = 0;

    for (int i = 0; i < count; ++i) {
        Vector3 position = GetRandomNavMeshPosition();
        position.y = 2.0f;  // Place balls slightly above NavMesh surface

        // Keep trying until we find a clear position
        int attempts = 0;
        while (!IsPositionClear(position, 3.0f) && attempts < 30) {
            position = GetRandomNavMeshPosition();
            position.y = 2.0f;
            attempts++;
        }

        if (attempts >= 30) {
            std::cout << "Warning: Could not find clear position for collectible " << i << " after 30 attempts" << std::endl;
            continue;
        }

        CollectibleBall* ball = new CollectibleBall(1);

        SphereVolume* volume = new SphereVolume(0.5f);
        ball->SetBoundingVolume(volume);

        ball->GetTransform()
            .SetScale(Vector3(1, 1, 1))
            .SetPosition(position);

        ball->SetRenderObject(new RenderObject(ball->GetTransform(), mesh, material));
        ball->GetRenderObject()->SetColour(Vector4(1, 1, 0, 1));

        PhysicsObject* physObj = new PhysicsObject(ball->GetTransform(), ball->GetBoundingVolume());
        physObj->SetInverseMass(0);
        physObj->InitSphereInertia();
        ball->SetPhysicsObject(physObj);

        collectibles.push_back(ball);
        gameWorld->AddGameObject(ball);

        successfulSpawns++;
        std::cout << "  Collectible " << successfulSpawns << " spawned at ("
            << position.x << ", " << position.y << ", " << position.z << ")" << std::endl;
    }

    std::cout << "Successfully spawned " << successfulSpawns << "/" << count << " collectibles" << std::endl;
}

void SubObjectiveManager::SpawnMultiplierZone(Rendering::Mesh* mesh, GameTechMaterial& material) {
    if (!navMesh || activeMultiplierZone) return;

    Vector3 position = GetRandomNavMeshPosition();
    position.y = -1.0f;  // Place zone at NavMesh height

    // Keep trying until we find a clear position
    int attempts = 0;
    while (!IsPositionClear(position, 6.0f) && attempts < 30) {
        position = GetRandomNavMeshPosition();
        position.y = -1.0f;
        attempts++;
    }

    if (attempts >= 30) {
        std::cout << "Warning: Could not find clear position for multiplier zone after 30 attempts" << std::endl;
        return;
    }

    float multiplier = 2.0f;
    activeMultiplierZone = new MultiplierZone(multiplier);

    Vector3 zoneSize = Vector3(4, 0.5f, 4);
    AABBVolume* volume = new AABBVolume(zoneSize);
    activeMultiplierZone->SetBoundingVolume(volume);

    activeMultiplierZone->GetTransform()
        .SetScale(zoneSize * 2.0f)
        .SetPosition(position);

    activeMultiplierZone->SetRenderObject(new RenderObject(activeMultiplierZone->GetTransform(), mesh, material));
    activeMultiplierZone->GetRenderObject()->SetColour(Vector4(0, 0, 1, 0.7f));

    PhysicsObject* physObj = new PhysicsObject(activeMultiplierZone->GetTransform(), activeMultiplierZone->GetBoundingVolume());
    physObj->SetInverseMass(0);
    physObj->InitCubeInertia();
    activeMultiplierZone->SetPhysicsObject(physObj);

    gameWorld->AddGameObject(activeMultiplierZone);

    std::cout << "Spawned multiplier zone at (" << position.x << ", " << position.y << ", " << position.z << ")" << std::endl;
}

void SubObjectiveManager::CheckCollectibles() {
    std::vector<GameObject*> players;
    if (playerObject) players.push_back(playerObject);
    if (player2Object) players.push_back(player2Object);

    std::vector<CollectibleBall*> toRemove;

    for (GameObject* player : players) {
        if (!player) continue;

        Vector3 playerPos = player->GetTransform().GetPosition();

        for (CollectibleBall* ball : collectibles) {
            if (ball && !ball->IsCollected()) {
                Vector3 ballPos = ball->GetTransform().GetPosition();
                Vector3 diff = playerPos - ballPos;
                float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);

                if (distance < 2.0f) {
                    ball->Collect();
                    int points = ball->GetScoreValue();
                    AddScore(points);

                    gameWorld->RemoveGameObject(ball, false);

                    if (std::find(toRemove.begin(), toRemove.end(), ball) == toRemove.end()) {
                        toRemove.push_back(ball);
                    }
                }
            }
        }
    }

    for (CollectibleBall* ball : toRemove) {
        auto it = std::find(collectibles.begin(), collectibles.end(), ball);
        if (it != collectibles.end()) {
            collectibles.erase(it);
        }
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

    bool anyPlayerInZoneAndInteracting = false;

    if (playerObject) {
        bool inZone = activeMultiplierZone->IsPlayerInZone(playerObject);
        if (inZone && interactPressed) {
            anyPlayerInZoneAndInteracting = true;
        }
    }

    if (player2Object) {
        bool inZone = activeMultiplierZone->IsPlayerInZone(player2Object);
        if (inZone && interactPressed) {
            anyPlayerInZoneAndInteracting = true;
        }
    }

    if (anyPlayerInZoneAndInteracting) {
        activeMultiplierZone->StartInteraction();
    }
    else {
        activeMultiplierZone->StopInteraction();
    }
}

void SubObjectiveManager::AddScore(int points) {
    int actualPoints = (int)(points * currentMultiplier);
    currentScore += actualPoints;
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

// NEW METHOD: Get random position from NavMesh
Vector3 SubObjectiveManager::GetRandomNavMeshPosition() {
    if (!navMesh) {
        std::cout << "ERROR: NavMesh is null!" << std::endl;
        return Vector3(0, 0.05f, 0);
    }

    // Get all triangles from the NavMesh
    const std::vector<NavTri>& triangles = navMesh->GetAllTris();

    if (triangles.empty()) {
        std::cout << "ERROR: NavMesh has no triangles!" << std::endl;
        return Vector3(0, 0.05f, 0);
    }

    // Pick a random triangle
    int randomTriIndex = rand() % triangles.size();
    const NavTri& triangle = triangles[randomTriIndex];

    // Use the triangle's centroid as spawn position
    Vector3 position = triangle.centroid;
    position.y = 0.05f;  // Set to NavMesh surface height

    return position;
}

bool SubObjectiveManager::IsPositionClear(const Vector3& position, float clearanceRadius) {
    // Check against player 1
    if (playerObject) {
        Vector3 diff = playerObject->GetTransform().GetPosition() - position;
        float distance = sqrt(diff.x * diff.x + diff.z * diff.z);
        if (distance < clearanceRadius + 5.0f) return false;
    }

    // Check against player 2
    if (player2Object) {
        Vector3 diff = player2Object->GetTransform().GetPosition() - position;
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

void SubObjectiveManager::SetPlayer2(GameObject* player2) {
    player2Object = player2;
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