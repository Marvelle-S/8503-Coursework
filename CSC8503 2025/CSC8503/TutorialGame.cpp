#include "TutorialGame.h"
#include "GameWorld.h"
#include "PhysicsSystem.h"
#include "PhysicsObject.h"
#include "RenderObject.h"
#include "TextureLoader.h"
#include "StateGameObject.h"
#include "MapCollisionData.h"

#include "PositionConstraint.h"
#include "OrientationConstraint.h"


#include "Window.h"
#include "Texture.h"
#include "Shader.h"
#include "Mesh.h"

#include "Debug.h"

#include "KeyboardMouseController.h"

#include "GameTechRendererInterface.h"

#include "Ray.h"

#include "AngryGoose.h"
#include "EnemyCourier.h"

using namespace NCL;
using namespace CSC8503;

TutorialGame::TutorialGame(GameWorld& inWorld, GameTechRendererInterface& inRenderer, PhysicsSystem& inPhysics)
	: world(inWorld),
	renderer(inRenderer),
	physics(inPhysics)
{

	forceMagnitude = 10.0f;
	useGravity = true;
	physics.UseGravity(useGravity);
	inSelectionMode = false;

	carryObject = nullptr;
	objectiveZone = nullptr;
	objectiveIndicator = nullptr;
	heldObject = nullptr;
	holdConstraint = nullptr;
	deliveryCount = 0;
	requiredDeliveries = 3;
	objectiveComplete = false;
	playerYaw = 0.0f;
	cameraOffset = Vector3(0, 10, 20);
	subObjectiveManager = nullptr;
	highScoreManager = new HighScoreManager("highscores.txt");


	multiplayerManager = new MultiplayerGameManager();
	multiplayerManager->SetGameWorld(&world);
	player2Object = nullptr;

	controller = new KeyboardMouseController(*Window::GetWindow()->GetKeyboard(), *Window::GetWindow()->GetMouse());

	world.GetMainCamera().SetController(*controller);

	world.SetSunPosition({ -200.0f, 60.0f, -200.0f });
	world.SetSunColour({ 0.8f, 0.8f, 0.5f });

	controller->MapAxis(0, "Sidestep");
	controller->MapAxis(1, "UpDown");
	controller->MapAxis(2, "Forward");

	controller->MapAxis(3, "XLook");
	controller->MapAxis(4, "YLook");

	cubeMesh = renderer.LoadMesh("cube.msh");
	sphereMesh = renderer.LoadMesh("sphere.msh");
	catMesh = renderer.LoadMesh("ORIGAMI_Chat.msh");
	kittenMesh = renderer.LoadMesh("Kitten.msh");

	enemyMesh = renderer.LoadMesh("Keeper.msh");
	gooseMesh = renderer.LoadMesh("goose.msh");

	bonusMesh = renderer.LoadMesh("19463_Kitten_Head_v1.msh");
	capsuleMesh = renderer.LoadMesh("capsule.msh");

	defaultTex = renderer.LoadTexture("Default.png");
	checkerTex = renderer.LoadTexture("checkerboardCustom.png");
	glassTex = renderer.LoadTexture("stainedglass.tga");

	checkerMaterial.type = MaterialType::Opaque;
	checkerMaterial.diffuseTex = checkerTex;

	glassMaterial.type = MaterialType::Transparent;
	glassMaterial.diffuseTex = glassTex;

	navGrid = new NavigationGrid("LevelGrid.txt");
	navGridMap = new NavigationMesh("NavMeshMap.txt");
	angryGoose = nullptr;
	enemyCourier = nullptr;

	InitCamera();
	InitWorld();

	lockedObject = playerObject;
	lockedOffset = Vector3(0, 5, 15);

	// Initialize high score flag
	scoreSaved = false;
}

TutorialGame::~TutorialGame() {
	delete navGrid;
	delete navGridMap;
	delete subObjectiveManager;
	delete multiplayerManager;
	delete highScoreManager;
}

void TutorialGame::UpdateGame(float dt) {

	if (lockedObject) {
		LockedObjectMovement();
	}
	else {
		DebugObjectMovement();
	}

	// THEN update camera to follow
	if (cameraFollowPlayer && playerObject) {
		UpdateCameraFollowPlayer(dt);
	}
	else if (!inSelectionMode) {
		world.GetMainCamera().UpdateCamera(dt);
	}

	HandleObjectInteraction();
	UpdateObjective(dt);
	UpdateCarryObjectDamage(dt);  // May be deprecated

	UpdateSubObjectives(dt);

	if (angryGoose && angryGoose->GetRenderObject()) {
		angryGoose->Update(dt);
	}

	if (enemyCourier && enemyCourier->GetRenderObject()) {
		enemyCourier->Update(dt);
	}

	UpdateMultiplayer(dt);

	// Check and save high score when game ends
	if ((objectiveFailed || objectiveComplete) && !scoreSaved) {
		CheckAndSaveHighScore();
	}

	// Display objective info with timer
	if (objectiveFailed) {
		// GAME OVER - Show failure message and high scores
		Debug::Print("GAME OVER - TIME'S UP!", Vector2(35, 40), Debug::RED);

		// Display high scores
		DisplayHighScores(45);

		Debug::Print("Press F2 to restart", Vector2(38, 90), Debug::WHITE);
	}
	else if (objectiveComplete) {
		// VICTORY - Show completion message and high scores
		if (subObjectiveManager) {
			int finalScore = subObjectiveManager->GetCurrentScore();
			Debug::Print("OBJECTIVE COMPLETE!", Vector2(35, 35), Debug::GREEN);
			Debug::Print("Final Score: " + std::to_string(finalScore), Vector2(38, 40), Debug::YELLOW);

			// Display high scores
			DisplayHighScores(45);

			Debug::Print("Press F2 to restart", Vector2(38, 90), Debug::WHITE);
		}
		else {
			Debug::Print("OBJECTIVE COMPLETE!", Vector2(35, 40), Debug::GREEN);

			// Display high scores
			DisplayHighScores(45);

			Debug::Print("Press F2 to restart", Vector2(38, 90), Debug::WHITE);
		}
	}
	else {
		// GAME IN PROGRESS - Show all HUD elements
		Debug::Print("OBJECTIVE: Deliver object to green zone", Vector2(5, 10));

		// Show score system
		if (subObjectiveManager) {
			int score = subObjectiveManager->GetCurrentScore();
			float multiplier = subObjectiveManager->GetCurrentMultiplier();
			int collectiblesLeft = subObjectiveManager->GetCollectiblesRemaining();

			Debug::Print("Score: " + std::to_string(score), Vector2(5, 15));
			Debug::Print("Deliveries: " + std::to_string(deliveryCount) + "/" + std::to_string(requiredDeliveries) + " (3pts each)", Vector2(5, 20));
			Debug::Print("Collectibles: " + std::to_string(collectiblesLeft) + " remaining", Vector2(5, 25));

			if (multiplier > 1.0f) {
				Debug::Print("ACTIVE MULTIPLIER: x" + std::to_string((int)multiplier), Vector2(5, 30), Debug::YELLOW);
			}

			bool isHoldingObject = (heldObject != nullptr);

			if (subObjectiveManager->HasActiveMultiplierZone() && !isHoldingObject) {
				Debug::Print("Stand in BLUE zone and hold E to activate multiplier!", Vector2(5, 35), Debug::CYAN);
			}
		}
		else {
			Debug::Print("Deliveries: " + std::to_string(deliveryCount) + "/" + std::to_string(requiredDeliveries), Vector2(5, 15));
		}

		// Show pickup instruction
		if (heldObject) {
			Debug::Print("Press E to Drop Object", Vector2(5, 40), Debug::CYAN);
		}
		else {
			GameObject* nearbyObject = GetObjectInRange();
			if (nearbyObject && nearbyObject == carryObject) {
				Debug::Print("Press E to Pick Up Object", Vector2(5, 40), Debug::GREEN);
			}
			else {
				Debug::Print("Get near object to pick up (E)", Vector2(5, 40), Debug::WHITE);
			}
		}

		// Display timer
		int minutes = (int)(gameTimer / 60.0f);
		int seconds = (int)(gameTimer) % 60;
		Debug::Print("Time: " + std::to_string(minutes) + ":" +
			(seconds < 10 ? "0" : "") + std::to_string(seconds), Vector2(5, 45));

		// Update timer
		gameTimer -= dt;
		if (gameTimer <= 0.0f) {
			gameTimer = 0.0f;
			objectiveFailed = true;
		}
	}

	//if (lockedObject != nullptr) {
	//	Vector3 objPos = lockedObject->GetTransform().GetPosition();
	//	Vector3 camPos = objPos + lockedOffset;

	//	Matrix4 temp = Matrix::View(camPos, objPos, Vector3(0,1,0));

	//	Matrix4 modelMat = Matrix::Inverse(temp);

	//	Quaternion q(modelMat);
	//	Vector3 angles = q.ToEuler(); //nearly there now!

	//	world.GetMainCamera().SetPosition(camPos);
	//	world.GetMainCamera().SetPitch(angles.x);
	//	world.GetMainCamera().SetYaw(angles.y);
	//}

	if (Window::GetKeyboard()->KeyPressed(KeyCodes::V)) {
		if (navGridMap) {
			bool currentState = navGridMap->IsVisualizationEnabled();
			navGridMap->SetVisualizationEnabled(!currentState);

			if (!currentState) {
				std::cout << "NavMesh visualization ENABLED (Press M to toggle)" << std::endl;
				std::cout << "  Green lines = Triangle edges" << std::endl;
				std::cout << "  Cyan markers = Triangle centroids" << std::endl;
				std::cout << "  Yellow lines = Neighbor connections" << std::endl;
				std::cout << "  Red box = NavMesh bounds" << std::endl;
			}
			else {
				std::cout << "NavMesh visualization DISABLED" << std::endl;
			}
		}
	}

	// Draw NavMesh every frame if enabled
	if (navGridMap && navGridMap->IsVisualizationEnabled()) {
		navGridMap->DrawNavMesh(true, true);
	}

	// Press 'N' to toggle enemy path debug (existing functionality)
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::N)) {
		bool newState = false;

		if (angryGoose) {
			newState = !angryGoose->IsDebugPathVisible();
			angryGoose->SetDebugPathVisible(newState);
		}
		if (enemyCourier) {
			enemyCourier->SetDebugPathVisible(newState);
		}

		if (newState) {
			std::cout << "Enemy path debug ENABLED (Press N to toggle)" << std::endl;
			std::cout << "  Orange/Yellow = Goose path" << std::endl;
			std::cout << "  Red/Magenta = Courier path" << std::endl;
			std::cout << "  Cyan = Patrol points" << std::endl;
		}
		else {
			std::cout << "Enemy path debug DISABLED" << std::endl;
		}
	}

	// Press 'B' for position/bounds diagnostics (existing functionality)
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::B)) {
		std::cout << "\n=== MAP GEOMETRY vs NAVMESH ===" << std::endl;

		std::cout << "Map Floor:" << std::endl;
		std::cout << "  Position: (14.46, -1.35, 18.24)" << std::endl;
		std::cout << "  Size: (53.55, 0.35, 52.5)" << std::endl;
		std::cout << "  Bounds: X[-39 to +68], Z[-34 to +70]" << std::endl;

		if (playerObject) {
			Vector3 playerPos = playerObject->GetTransform().GetPosition();
			std::cout << "\nPlayer Position: (" << playerPos.x << ", "
				<< playerPos.y << ", " << playerPos.z << ")" << std::endl;
		}

		if (angryGoose) {
			Vector3 goosePos = angryGoose->GetTransform().GetPosition();
			std::cout << "Goose Position: (" << goosePos.x << ", "
				<< goosePos.y << ", " << goosePos.z << ")" << std::endl;
		}

		if (enemyCourier) {
			Vector3 courierPos = enemyCourier->GetTransform().GetPosition();
			std::cout << "Courier Position: (" << courierPos.x << ", "
				<< courierPos.y << ", " << courierPos.z << ")" << std::endl;
		}

		std::cout << "\nObjective Zone: (60, -1, 55)" << std::endl;
		std::cout << "================================\n" << std::endl;
	}

	// Display current visualization status in HUD
	if (navGridMap && navGridMap->IsVisualizationEnabled()) {
		Debug::Print("NavMesh Visible (M to toggle)", Vector2(5, 85), Debug::GREEN);
	}
	else {
		Debug::Print("Press M to show NavMesh", Vector2(5, 85), Debug::WHITE);
	}

	if ((angryGoose && angryGoose->IsDebugPathVisible()) ||
		(enemyCourier && enemyCourier->IsDebugPathVisible())) {
		Debug::Print("Enemy Paths Visible (N to toggle)", Vector2(5, 90), Debug::YELLOW);
	}
	else {
		Debug::Print("Press N to show enemy paths", Vector2(5, 90), Debug::WHITE);
	}

	Debug::Print("Press B for diagnostics", Vector2(5, 95), Debug::CYAN);

	//dggggggggggggggggggggggggebugging options!

	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F1)) {
		selectionObject = nullptr;
		InitWorld(); //We can reset the simulation at any time with F1
	}

	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F2)) {
		std::cout << "F2 pressed - Restarting level..." << std::endl;

		// Reset score saved flag
		scoreSaved = false;

		// Stop following player during restart
		cameraFollowPlayer = false;
		lockedObject = nullptr;
		selectionObject = nullptr;

		// Clear existing objects safely
		world.ClearAndErase();
		physics.Clear();

		// Reset all pointers
		playerObject = nullptr;
		player2Object = nullptr;
		carryObject = nullptr;
		objectiveZone = nullptr;
		objectiveIndicator = nullptr;
		heldObject = nullptr;
		testStateObject = nullptr;
		objClosest = nullptr;

		// Clear constraints
		if (holdConstraint) {
			holdConstraint = nullptr; // World already cleared it
		}

		// Reset game state
		deliveryCount = 0;
		objectiveComplete = false;
		objectiveFailed = false;
		gameTimer = 120.0f;

		// Delete and recreate sub-objectives
		if (subObjectiveManager) {
			delete subObjectiveManager;
			subObjectiveManager = nullptr;
		}

		// Delete and recreate enemies
		angryGoose = nullptr;
		enemyCourier = nullptr;

		// Reload the level
		std::cout << "Reloading level..." << std::endl;
		InitLevel_01();

		// Reset camera
		InitCamera();

		std::cout << "Level restarted successfully!" << std::endl;
	}

	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F5)) {
		InitCamera(); //F2 will reset the camera to a specific default place
	}

	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F6)) {
		Vector3 camPos = world.GetMainCamera().GetPosition();
		std::cout << "Vector3("
			<< camPos.x << "f, "
			<< camPos.y << "f, "
			<< camPos.z << "f)" << std::endl;
	}

	if (Window::GetKeyboard()->KeyPressed(KeyCodes::G)) {
		useGravity = !useGravity; //Toggle gravity!
		physics.UseGravity(useGravity);
	}
	//Running certain physics updates in a consistent order might cause some
	//bias in the calculations - the same objects might keep 'winning' the constraint
	//allowing the other one to stretch too much etc. Shuffling the order so that it
	//is random every frame can help reduce such bias.
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F9)) {
		world.ShuffleConstraints(true);
	}
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F10)) {
		world.ShuffleConstraints(false);
	}

	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F7)) {
		world.ShuffleObjects(true);
	}
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F8)) {
		world.ShuffleObjects(false);
	}
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F)) {
		cameraFollowPlayer = !cameraFollowPlayer;

		if (cameraFollowPlayer) {
			lockedObject = playerObject;
			lockedOffset = Vector3(0, 5, 15);   // camera offset behind player
		}
		else {
			lockedObject = nullptr;
		}
	}

	if (lockedObject != nullptr && !cameraFollowPlayer) {
		Vector3 objPos = lockedObject->GetTransform().GetPosition();
		Vector3 camPos = objPos + lockedOffset;
		Matrix4 temp = Matrix::View(camPos, objPos, Vector3(0, 1, 0));
		Matrix4 modelMat = Matrix::Inverse(temp);
		Quaternion q(modelMat);
		Vector3 angles = q.ToEuler();
		world.GetMainCamera().SetPosition(camPos);
		world.GetMainCamera().SetPitch(angles.x);
		world.GetMainCamera().SetYaw(angles.y);
	}

	if (testStateObject) {
		testStateObject->Update(dt);
	}

	RayCollision closestCollision;
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::K) && selectionObject) {
		Vector3 rayPos;
		Vector3 rayDir;

		rayDir = selectionObject->GetTransform().GetOrientation() * Vector3(0, 0, -1);

		rayPos = selectionObject->GetTransform().GetPosition();

		Ray r = Ray(rayPos, rayDir);

		if (world.Raycast(r, closestCollision, true, selectionObject)) {
			if (objClosest) {
				objClosest->GetRenderObject()->SetColour(Vector4(1, 1, 1, 1));
			}
			objClosest = (GameObject*)closestCollision.node;

			objClosest->GetRenderObject()->SetColour(Vector4(1, 0, 1, 1));
		}
	}

	//This year we can draw debug textures as well!
	// Debug::DrawTex(*defaultTex, Vector2(10, 10), Vector2(5, 5), Debug::WHITE);

	/*Debug::DrawLine(Vector3(), Vector3(0, 100, 0), Vector4(1, 0, 0, 1));
	if (useGravity) {
		Debug::Print("(G)ravity on", Vector2(5, 95), Debug::RED);
	}
	else {
		Debug::Print("(G)ravity off", Vector2(5, 95), Debug::RED);
	}*/

	// Display navigation debug status

	/*if ((angryGoose && angryGoose->IsDebugPathVisible()) ||
		(enemyCourier && enemyCourier->IsDebugPathVisible())) {
		Debug::Print("Navigation Debug: ON (Press N to toggle)", Vector2(5, 55), Debug::GREEN);
		Debug::Print("Orange/Yellow = Goose Path", Vector2(5, 60), Debug::YELLOW);
		Debug::Print("Red/Magenta = Courier Path", Vector2(5, 65), Debug::MAGENTA);
		Debug::Print("Cyan = Patrol Points", Vector2(5, 70), Debug::CYAN);
	}
	else {
		Debug::Print("Navigation Debug: OFF (Press N to toggle)", Vector2(5, 55), Debug::WHITE);
	}*/

	SelectObject();
	MoveSelectedObject();

	world.OperateOnContents(
		[dt](GameObject* o) {
			o->Update(dt);
		}
	);
}

void TutorialGame::CheckAndSaveHighScore() {
	if (!subObjectiveManager) return;

	int finalScore = subObjectiveManager->GetCurrentScore();

	// Calculate time bonus (more time remaining = higher bonus)
	float timeBonus = gameTimer * 10; // 10 points per second remaining
	finalScore += (int)timeBonus;

	// Add delivery bonus
	finalScore += deliveryCount * 50;

	// Check if it's a high score
	if (highScoreManager->IsHighScore(finalScore)) {
		// Save the high score
		highScoreManager->AddScore(finalScore);
		Debug::Print("NEW HIGH SCORE! " + std::to_string(finalScore), Vector2(35, 85), Debug::YELLOW);
	}
	else {
		Debug::Print("Final Score: " + std::to_string(finalScore), Vector2(35, 85), Debug::WHITE);
	}

	scoreSaved = true;
}

void TutorialGame::DisplayHighScores(int startY) {
	if (!highScoreManager) return;

	auto topScores = highScoreManager->GetTopScores(3);

	Debug::Print("=== HIGH SCORES ===", Vector2(35, startY), Debug::CYAN);

	if (topScores.empty()) {
		Debug::Print("No high scores yet!", Vector2(35, startY + 5), Debug::WHITE);
		return;
	}

	for (size_t i = 0; i < topScores.size(); i++) {
		std::string rank;
		switch (i) {
		case 0: rank = "1st: "; break;
		case 1: rank = "2nd: "; break;
		case 2: rank = "3rd: "; break;
		default: rank = std::to_string(i + 1) + "th: ";
		}

		Debug::Print(rank + std::to_string(topScores[i].score),
			Vector2(35, startY + 5 + (int)i * 5),
			i == 0 ? Debug::YELLOW : Debug::WHITE);
	}
}

void TutorialGame::InitCamera() {
	world.GetMainCamera().SetNearPlane(0.1f);
	world.GetMainCamera().SetFarPlane(500.0f);
	world.GetMainCamera().SetPitch(-15.0f);
	world.GetMainCamera().SetYaw(315.0f);
	world.GetMainCamera().SetPosition(Vector3(-60, 40, 60));
	lockedObject = nullptr;
}

void TutorialGame::InitWorld() {
	world.ClearAndErase();
	physics.Clear();

	playerObject = nullptr;
	carryObject = nullptr;
	objectiveZone = nullptr;
	objectiveIndicator = nullptr;
	heldObject = nullptr;
	holdConstraint = nullptr;
	deliveryCount = 0;
	objectiveComplete = false;

	angryGoose = nullptr;
	enemyCourier = nullptr;
	subObjectiveManager = nullptr;

	CreatedMixedGrid(15, 15, 3.5f, 3.5f);

	InitGameExamples();

	AddFloorToWorld(Vector3(0, -2.85, 0));

	testStateObject = AddStateObjectToWorld(Vector3(0, 20, 0));

	BridgeConstraintTest();
}

void TutorialGame::InitLevel_01() {
	std::cout << "<== Initializing Level 01 ==>" << std::endl;

	world.ClearAndErase();
	physics.Clear();

	deliveryCount = 0;
	objectiveComplete = false;
	objectiveFailed = false;
	gameTimer = 120.0f;
	heldObject = nullptr;
	holdConstraint = nullptr;

	angryGoose = nullptr;
	enemyCourier = nullptr;

	std::cout << "Loading map..." << std::endl;
	LoadMap();

	std::cout << "Creating player..." << std::endl;
	if (!playerObject) {
		playerObject = AddPlayerToWorld(Vector3(-5.13504f, 6.47239f, -29.7703f));
		std::cout << "Player created at spawn" << std::endl;
	}

	std::cout << "Initializing objective..." << std::endl;
	InitialiseObjective();

	if (!navGrid) {
		std::cout << "ERROR: navGrid is null! Cannot spawn enemies." << std::endl;
		return;
	}

	std::cout << "Initializing sub-objectives..." << std::endl;
	InitSubObjectives();

	if (multiplayerManager) {
		std::cout << "Configuring multiplayer manager..." << std::endl;

		if (carryObject) multiplayerManager->SetCarryObject(carryObject);
		if (playerObject) multiplayerManager->SetPlayer1(playerObject);

		if (!multiplayerManager->IsMultiplayer()) {
			multiplayerManager->UpdateCarryObjectWeight();
		}
	}

	std::cout << "Spawning enemies..." << std::endl;
	try {
		angryGoose = (AngryGoose*)AddAngryGooseToWorld(Vector3(60.0f, 0.05f, 30.0f));
		std::cout << "Angry Goose spawned" << std::endl;
	}
	catch (const std::exception& e) {
		std::cout << "ERROR spawning goose: " << e.what() << std::endl;
	}

	try {
		enemyCourier = (EnemyCourier*)AddEnemyCourierToWorld(Vector3(-5.0f, 0.05f, 35.0f));
		std::cout << "Enemy Courier spawned" << std::endl;
	}
	catch (const std::exception& e) {
		std::cout << "ERROR spawning courier: " << e.what() << std::endl;
	}

	std::cout << "Setting up camera..." << std::endl;
	lockedObject = playerObject;
	lockedOffset = Vector3(0, 5, 15);
	cameraFollowPlayer = true;

	std::cout << "=== Level 01 initialization complete ===" << std::endl;

	NavigationPath testPath;
	Vector3 start(-5, 6, -29);
	Vector3 end(60, 5, 55);

	if (navGridMap->FindPath(start, end, testPath)) {
		std::cout << "NavMesh pathfinding SUCCESS!" << std::endl;
	}
	else {
		std::cout << "NavMesh pathfinding FAILED!" << std::endl;
	}
}

/*

A single function to add a large immoveable cube to the bottom of our world

*/
GameObject* TutorialGame::AddFloorToWorld(const Vector3& position) {
	GameObject* floor = new GameObject();

	Vector3 floorSize = Vector3(200, 2, 200);
	AABBVolume* volume = new AABBVolume(floorSize);
	floor->SetBoundingVolume(volume);
	floor->GetTransform()
		.SetScale(floorSize * 2.0f)
		.SetPosition(position);

	floor->SetRenderObject(new RenderObject(floor->GetTransform(), cubeMesh, checkerMaterial));
	floor->SetPhysicsObject(new PhysicsObject(floor->GetTransform(), floor->GetBoundingVolume()));

	floor->GetPhysicsObject()->SetInverseMass(0);
	floor->GetPhysicsObject()->InitCubeInertia();

	world.AddGameObject(floor);

	return floor;
}



/*

Builds a game object that uses a sphere mesh for its graphics, and a bounding sphere for its
rigid body representation. This and the cube function will let you build a lot of 'simple' 
physics worlds. You'll probably need another function for the creation of OBB cubes too.

*/
GameObject* TutorialGame::AddSphereToWorld(const Vector3& position, float radius, float inverseMass) {
	GameObject* sphere = new GameObject();

	Vector3 sphereSize = Vector3(radius, radius, radius);
	SphereVolume* volume = new SphereVolume(radius);
	sphere->SetBoundingVolume(volume);

	sphere->GetTransform()
		.SetScale(sphereSize)
		.SetPosition(position);

	sphere->SetRenderObject(new RenderObject(sphere->GetTransform(), sphereMesh, checkerMaterial));
	sphere->SetPhysicsObject(new PhysicsObject(sphere->GetTransform(), sphere->GetBoundingVolume()));

	sphere->GetPhysicsObject()->SetInverseMass(inverseMass);
	sphere->GetPhysicsObject()->InitSphereInertia();

	world.AddGameObject(sphere);

	return sphere;
}

GameObject* TutorialGame::AddCubeToWorld(const Vector3& position, Vector3 dimensions, float inverseMass) {
	GameObject* cube = new GameObject();

	AABBVolume* volume = new AABBVolume(dimensions);
	cube->SetBoundingVolume(volume);

	cube->GetTransform()
		.SetPosition(position)
		.SetScale(dimensions * 2.0f);

	cube->SetRenderObject(new RenderObject(cube->GetTransform(), cubeMesh, checkerMaterial));
	cube->SetPhysicsObject(new PhysicsObject(cube->GetTransform(), cube->GetBoundingVolume()));

	cube->GetPhysicsObject()->SetInverseMass(inverseMass);
	cube->GetPhysicsObject()->InitCubeInertia();

	world.AddGameObject(cube);

	return cube;
}

GameObject* TutorialGame::AddPlayerToWorld(const Vector3& position) {
	float meshSize		= 1.0f;
	float inverseMass	= 0.5f;

	GameObject* character = new GameObject();
	SphereVolume* volume  = new SphereVolume(1.0f);

	character->SetBoundingVolume(volume);

	character->GetTransform()
		.SetScale(Vector3(meshSize, meshSize, meshSize))
		.SetPosition(position);

	character->SetRenderObject(new RenderObject(character->GetTransform(), sphereMesh, notexMaterial));
	character->SetPhysicsObject(new PhysicsObject(character->GetTransform(), character->GetBoundingVolume()));

	character->GetRenderObject()->SetColour(Vector4(0.4f, 0.2f, 1.0f, 1.0f));

	character->GetPhysicsObject()->SetInverseMass(inverseMass);
	character->GetPhysicsObject()->InitSphereInertia();

	world.AddGameObject(character);

	return character;
}

GameObject* TutorialGame::AddEnemyToWorld(const Vector3& position) {
	float meshSize		= 3.0f;
	float inverseMass	= 0.5f;

	GameObject* character = new GameObject();

	AABBVolume* volume = new AABBVolume(Vector3(0.3f, 0.9f, 0.3f) * meshSize);
	character->SetBoundingVolume(volume);

	character->GetTransform()
		.SetScale(Vector3(meshSize, meshSize, meshSize))
		.SetPosition(position);

	character->SetRenderObject(new RenderObject(character->GetTransform(), enemyMesh, notexMaterial));
	character->SetPhysicsObject(new PhysicsObject(character->GetTransform(), character->GetBoundingVolume()));

	character->GetPhysicsObject()->SetInverseMass(inverseMass);
	character->GetPhysicsObject()->InitSphereInertia();

	world.AddGameObject(character);

	return character;
}

GameObject* TutorialGame::AddBonusToWorld(const Vector3& position) {
	GameObject* apple = new GameObject();

	SphereVolume* volume = new SphereVolume(0.5f);
	apple->SetBoundingVolume(volume);
	apple->GetTransform()
		.SetScale(Vector3(2, 2, 2))
		.SetPosition(position);

	apple->SetRenderObject(new RenderObject(apple->GetTransform(), bonusMesh, glassMaterial));
	apple->SetPhysicsObject(new PhysicsObject(apple->GetTransform(), apple->GetBoundingVolume()));

	apple->GetPhysicsObject()->SetInverseMass(1.0f);
	apple->GetPhysicsObject()->InitSphereInertia();

	world.AddGameObject(apple);

	return apple;
}

StateGameObject* TutorialGame::AddStateObjectToWorld(const Vector3& position) {
	StateGameObject* apple = new StateGameObject();

	SphereVolume* volume = new SphereVolume(0.5f);
	apple->SetBoundingVolume(volume);
	apple->GetTransform()
		.SetScale(Vector3(2, 2, 2))
		.SetPosition(position);

	apple->SetRenderObject(new RenderObject(apple->GetTransform(), bonusMesh, glassMaterial));
	apple->SetPhysicsObject(new PhysicsObject(apple->GetTransform(), apple->GetBoundingVolume()));

	apple->GetPhysicsObject()->SetInverseMass(1.0f);
	apple->GetPhysicsObject()->InitSphereInertia();

	world.AddGameObject(apple);

	return apple;
}

void TutorialGame::InitGameExamples() {
	AddPlayerToWorld(Vector3(1, 3, 0));
	AddEnemyToWorld(Vector3(5, 5, 0));
	AddBonusToWorld(Vector3(10, 5, 0));
}

void TutorialGame::InitEnvironment() {
	

}

void TutorialGame::CreateSphereGrid(int numRows, int numCols, float rowSpacing, float colSpacing, float radius) {
	for (int x = 0; x < numCols; ++x) {
		for (int z = 0; z < numRows; ++z) {
			Vector3 position = Vector3(x * colSpacing, 10.0f, z * rowSpacing);
			AddSphereToWorld(position, radius, 1.0f);
		}
	}
	AddFloorToWorld(Vector3(0, -200, 0));
}

void TutorialGame::CreatedMixedGrid(int numRows, int numCols, float rowSpacing, float colSpacing) {
	float sphereRadius = 1.0f;
	Vector3 cubeDims = Vector3(1, 1, 1);

	for (int x = 0; x < numCols; ++x) {
		for (int z = 0; z < numRows; ++z) {
			Vector3 position = Vector3(x * colSpacing, 10.0f, z * rowSpacing);

			if (rand() % 2) {
				AddCubeToWorld(position, cubeDims);
			}
			else {
				AddSphereToWorld(position, sphereRadius);
			}
		}
	}
}

void TutorialGame::CreateAABBGrid(int numRows, int numCols, float rowSpacing, float colSpacing, const Vector3& cubeDims) {
	for (int x = 1; x < numCols+1; ++x) {
		for (int z = 1; z < numRows+1; ++z) {
			Vector3 position = Vector3(x * colSpacing, 10.0f, z * rowSpacing);
			AddCubeToWorld(position, cubeDims, 1.0f);
		}
	}
}

/*
Every frame, this code will let you perform a raycast, to see if there's an object
underneath the cursor, and if so 'select it' into a pointer, so that it can be 
manipulated later. Pressing Q will let you toggle between this behaviour and instead
letting you move the camera around. 

*/
bool TutorialGame::SelectObject() {
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::Q)) {
		inSelectionMode = !inSelectionMode;
		if (inSelectionMode) {
			Window::GetWindow()->ShowOSPointer(true);
			Window::GetWindow()->LockMouseToWindow(false);
		}
		else {
			Window::GetWindow()->ShowOSPointer(false);
			Window::GetWindow()->LockMouseToWindow(true);
		}
	}
	if (inSelectionMode) {
		// Debug::Print("Press Q to change to camera mode!", Vector2(5, 85));

		if (Window::GetMouse()->ButtonDown(NCL::MouseButtons::Left)) {
			if (selectionObject) {	//set colour to deselected;
				selectionObject->GetRenderObject()->SetColour(Vector4(1, 1, 1, 1));
				selectionObject = nullptr;
			}

			Ray ray = CollisionDetection::BuildRayFromMouse(world.GetMainCamera());

			RayCollision closestCollision;
			if (world.Raycast(ray, closestCollision, true)) {
				selectionObject = (GameObject*)closestCollision.node;

				selectionObject->GetRenderObject()->SetColour(Vector4(0, 1, 0, 1));
				return true;
			}
			else {
				return false;
			}
		}
		if (Window::GetKeyboard()->KeyPressed(NCL::KeyCodes::L)) {
			if (selectionObject) {
				if (lockedObject == selectionObject) {
					lockedObject = nullptr;
				}
				else {
					lockedObject = selectionObject;
				}
			}
		}
	}
	else {
		// Debug::Print("Press Q to change to select mode!", Vector2(5, 85));
	}
	return false;
}

/*
If an object has been clicked, it can be pushed with the right mouse button, by an amount
determined by the scroll wheel. In the first tutorial this won't do anything, as we haven't
added linear motion into our physics system. After the second tutorial, objects will move in a straight
line - after the third, they'll be able to twist under torque aswell.
*/

void TutorialGame::MoveSelectedObject() {
	// Debug::Print("Click Force:" + std::to_string(forceMagnitude), Vector2(5, 90));
	forceMagnitude += Window::GetMouse()->GetWheelMovement() * 100.0f;

	if (!selectionObject) {
		return;//we haven't selected anything!
	}
	//Push the selected object!
	if (Window::GetMouse()->ButtonPressed(NCL::MouseButtons::Right)) {
		Ray ray = CollisionDetection::BuildRayFromMouse(world.GetMainCamera());

		RayCollision closestCollision;
		if (world.Raycast(ray, closestCollision, true)) {
			if (closestCollision.node == selectionObject) {
				selectionObject->GetPhysicsObject()->AddForceAtPosition(ray.GetDirection() * forceMagnitude, closestCollision.collidedAt);
			}
		}
	}
}

void TutorialGame::LockedObjectMovement() {
	GameObject* controlObject = nullptr;

	if (cameraFollowPlayer && playerObject) {
		controlObject = playerObject;
	}
	else if (lockedObject) {
		controlObject = lockedObject;
	}

	if (!controlObject) return;

	// Get player's current rotation
	Quaternion currentRot = controlObject->GetTransform().GetOrientation();
	Vector3 currentEuler = currentRot.ToEuler();
	float currentYaw = currentEuler.y;

	// Calculate player's forward and right directions
	Vector3 playerForward = currentRot * Vector3(0, 0, -1);
	Vector3 playerRight = currentRot * Vector3(1, 0, 0);

	// Flatten to horizontal plane for movement
	playerForward.y = 0.0f;
	playerRight.y = 0.0f;
	playerForward = Vector::Normalise(playerForward);
	playerRight = Vector::Normalise(playerRight);

	// Forward
	if (Window::GetKeyboard()->KeyDown(KeyCodes::UP)) {
		controlObject->GetPhysicsObject()->AddForce(playerForward * 75.0f);
	}

	// Backward
	if (Window::GetKeyboard()->KeyDown(KeyCodes::DOWN)) {
		controlObject->GetPhysicsObject()->AddForce(-playerForward * 75.0f);
	}

	// Turn left
	if (Window::GetKeyboard()->KeyDown(KeyCodes::LEFT)) {
		float turnSpeed = 0.7f;
		currentYaw += turnSpeed;
		Quaternion newRot = Quaternion::EulerAnglesToQuaternion(0, currentYaw, 0);
		controlObject->GetTransform().SetOrientation(newRot);
	}

	// Turn right
	if (Window::GetKeyboard()->KeyDown(KeyCodes::RIGHT)) {
		float turnSpeed = 0.7f;
		currentYaw -= turnSpeed;
		Quaternion newRot = Quaternion::EulerAnglesToQuaternion(0, currentYaw, 0);
		controlObject->GetTransform().SetOrientation(newRot);
	}

	// Down
	if (Window::GetKeyboard()->KeyDown(KeyCodes::NEXT)) {
		controlObject->GetPhysicsObject()->AddForce(Vector3(0, -100, 0));
	}

	// Jump
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::SPACE)) {
		controlObject->GetPhysicsObject()->AddForce(Vector3(0, 2000, 0));
	}
}


void TutorialGame::DebugObjectMovement() {
	//If we've selected an object, we can manipulate it with some key presses
	if (inSelectionMode && selectionObject) {
		//Twist the selected object!
		if (Window::GetKeyboard()->KeyDown(KeyCodes::LEFT)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(-10, 0, 0));
		}

		/*if (Window::GetKeyboard()->KeyDown(KeyCodes::RIGHT)) {
			selectionObject->GetPhysicsObject()->AddTorque(Vector3(10, 0, 0));
		}*/

		if (Window::GetKeyboard()->KeyDown(KeyCodes::NUM7)) {
			selectionObject->GetPhysicsObject()->AddTorque(Vector3(0, 10, 0));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::NUM8)) {
			selectionObject->GetPhysicsObject()->AddTorque(Vector3(0, -10, 0));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::RIGHT)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(10, 0, 0));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::UP)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(0, 0, -10));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::DOWN)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(0, 0, 10));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::NUM5)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(0, -10, 0));
		}
		if (Window::GetKeyboard()->KeyPressed(KeyCodes::SPACE)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(0, 2000, 0));
		}
	}
}

void TutorialGame::BridgeConstraintTest() {
	Vector3 cubeSize = Vector3(1, 1, 1);

	float invCubeMass = 25;
	int numLinks = 10;
	float maxDistance = 6;
	float cubeDistance = 5;

	Vector3 startPos = Vector3(50, 20, 50);

	GameObject* start = AddCubeToWorld(startPos + Vector3(0,0,0), cubeSize, 0);
	GameObject* end = AddCubeToWorld(startPos + Vector3((numLinks + 2) * cubeDistance, 0, 0), cubeSize, 0);

	GameObject* previous = start;

	for (int i = 0; i < numLinks; ++i) {
		GameObject* block = AddCubeToWorld(startPos + Vector3((i + 1) * cubeDistance, 0, 0), cubeSize, invCubeMass);
		PositionConstraint* constraint = new PositionConstraint(previous, block, maxDistance);
		world.AddConstraint(constraint);
		previous = block;
	}

	PositionConstraint* constraint = new PositionConstraint(
		previous, end, maxDistance);
	world.AddConstraint(constraint);
}

void TutorialGame::InitialiseObjective() {
	carryObjectHealth = 100.0f;
	maxCarryObjectHealth = 100.0f;
	carryObjectRespawning = false;
	respawnTimer = 0.0f;
	carryObjectSpawnPos = Vector3(-5.487828f, 1.0f, -17.4212f);
	gameTimer = 120.0f;  // 3 minutes
	objectiveFailed = false;

	// Create carry object (red sphere)
	carryObject = AddSphereToWorld(carryObjectSpawnPos, 1.5f, 2.5f);
	carryObject->GetRenderObject()->SetColour(Vector4(0.1, 1, 0, 1));

	// Create objective zone (green platform)
	objectiveZone = AddCubeToWorld(Vector3(60, -1, 55), Vector3(4, 1, 4), 0.0f);
	objectiveZone->GetRenderObject()->SetColour(Vector4(0, 1, 0, 1));

	// Create indicator (yellow capsule)
	objectiveIndicator = AddCapsuleToWorld(Vector3(60, 15, 55), 1.0f, 5.0f, 0.0f);
	objectiveIndicator->GetRenderObject()->SetColour(Vector4(1, 1, 0, 0.6f));
}

void TutorialGame::UpdateObjective(float dt) {
	if (objectiveComplete) return;

	CheckObjectiveCompletion();

	// Animate indicator
	if (objectiveIndicator) {
		static float timer = 0.0f;
		timer += dt;
		float bobHeight = 15.0f + sin(timer * 3.0f) * 3.0f;
		Vector3 pos = objectiveIndicator->GetTransform().GetPosition();
		pos.y = bobHeight;
		objectiveIndicator->GetTransform().SetPosition(pos);

		Quaternion currentRot = objectiveIndicator->GetTransform().GetOrientation();
		Quaternion rotation = Quaternion::AxisAngleToQuaterion(Vector3(0, 1, 0), dt * 50.0f);
		objectiveIndicator->GetTransform().SetOrientation(rotation * currentRot);
	}
}

void TutorialGame::CheckObjectiveCompletion() {
	if (!carryObject || !objectiveZone || !heldObject) return;

	Vector3 objectPos = carryObject->GetTransform().GetPosition();
	Vector3 zonePos = objectiveZone->GetTransform().GetPosition();

	// Calculating distance manually
	Vector3 diff = objectPos - zonePos;
	float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
	float zoneRadius = 10.0f;

	if (distance < zoneRadius && heldObject == carryObject) {
		deliveryCount++;

		if (subObjectiveManager) {
			subObjectiveManager->AddScore(3);
		}

		Debug::Print("DELIVERY COMPLETE! " + std::to_string(deliveryCount) + "/" +
			std::to_string(requiredDeliveries), Vector2(5, 30));

		DropObject();
		if (angryGoose) {
			angryGoose->ReleaseObject();
		}
		carryObject->GetTransform().SetPosition(Vector3(15, 5, 15));
		carryObject->GetPhysicsObject()->SetLinearVelocity(Vector3(0, 0, 0));
		carryObject->GetPhysicsObject()->SetAngularVelocity(Vector3(0, 0, 0));

		if (deliveryCount >= requiredDeliveries) {
			objectiveComplete = true;
		}
	}
}

void TutorialGame::HandleObjectInteraction() {
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::E)) {
		if (heldObject) {
			DropObject();
		}
		else {
			HandleMultiplayerPickup();
		}
	}
}

void TutorialGame::PickupObject() {
	if (!playerObject) return;

	GameObject* nearbyObject = GetObjectInRange();

	if (nearbyObject && nearbyObject == carryObject) {
		heldObject = nearbyObject;

		holdConstraint = new PositionConstraint(playerObject, heldObject, 3.0f);
		world.AddConstraint(holdConstraint);

		Debug::Print("Picked up object!", Vector2(5, 35));
	}
}

void TutorialGame::DropObject() {
	if (heldObject && holdConstraint) {
		world.RemoveConstraint(holdConstraint, true);
		holdConstraint = nullptr;
		heldObject = nullptr;

		Debug::Print("Dropped object!", Vector2(5, 35));
	}
}

GameObject* TutorialGame::GetObjectInRange() {
	GameObject* controllingPlayer = playerObject; 

	if (!controllingPlayer || !carryObject) return nullptr;

	Vector3 playerPos = controllingPlayer->GetTransform().GetPosition();
	Vector3 objectPos = carryObject->GetTransform().GetPosition();

	// Calculate distance manually
	Vector3 diff = objectPos - playerPos;
	float distance = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
	float pickupRange = 5.0f;

	if (distance <= pickupRange) {
		return carryObject;
	}

	return nullptr;
}

void TutorialGame::UpdateCameraFollowPlayer(float dt) {
	if (!playerObject) return;

	Vector3 playerPos = playerObject->GetTransform().GetPosition();
	Quaternion playerRot = playerObject->GetTransform().GetOrientation();

	// Use player's rotation to position camera around them
	Vector3 rotatedOffset = playerRot * cameraOffset;
	Vector3 camPos = playerPos + rotatedOffset;

	world.GetMainCamera().SetPosition(camPos);

	
	Vector3 playerForward = playerRot * Vector3(0, 0, -1);
	Vector3 lookTarget = camPos + playerForward;

	// Build proper view matrix
	Matrix4 view = Matrix::View(camPos, lookTarget, Vector3(0, 1, 0));
	Matrix4 modelMat = Matrix::Inverse(view);

	Quaternion q(modelMat);
	Vector3 angles = q.ToEuler();

	world.GetMainCamera().SetPitch(-15.0f);
	world.GetMainCamera().SetYaw(angles.y);
}



GameObject* TutorialGame::AddCapsuleToWorld(const Vector3& position, float radius, float halfHeight, float inverseMass) {
	GameObject* capsule = new GameObject();

	CapsuleVolume* volume = new CapsuleVolume(halfHeight, radius);
	capsule->SetBoundingVolume(volume);
	capsule->GetTransform()
		.SetScale(Vector3(radius * 2, halfHeight, radius * 2))
		.SetPosition(position);

	capsule->SetRenderObject(new RenderObject(capsule->GetTransform(), capsuleMesh, glassMaterial));
	capsule->SetPhysicsObject(new PhysicsObject(capsule->GetTransform(), capsule->GetBoundingVolume()));

	capsule->GetPhysicsObject()->SetInverseMass(inverseMass);
	capsule->GetPhysicsObject()->InitSphereInertia();

	world.AddGameObject(capsule);

	return capsule;
}


void TutorialGame::UpdateCarryObjectDamage(float dt) {
	if (!carryObject || objectiveFailed) return;

	// Handle respawn timer
	if (carryObjectRespawning) {
		respawnTimer -= dt;

		if (respawnTimer <= 0.0f) {
			// Respawn the object
			carryObject->GetTransform().SetPosition(carryObjectSpawnPos);
			carryObject->GetPhysicsObject()->SetLinearVelocity(Vector3(0, 0, 0));
			carryObject->GetPhysicsObject()->SetAngularVelocity(Vector3(0, 0, 0));
			carryObject->GetRenderObject()->SetColour(Vector4(0.1, 1, 0, 1)); // Back to green

			carryObjectHealth = maxCarryObjectHealth;
			carryObjectRespawning = false;

			// Drop if player was holding it
			if (heldObject == carryObject) {
				DropObject();
			}
			if (angryGoose) {
				angryGoose->ReleaseObject();
			}
		}
		return;
	}

	// Check velocity/force damage
	Vector3 velocity = carryObject->GetPhysicsObject()->GetLinearVelocity();
	float speed = sqrt(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);

	// Damage threshold
	float damageThreshold = 15.0f;
	if (speed > damageThreshold) {
		float damage = (speed - damageThreshold) * dt * 10.0f; // Scale damage
		carryObjectHealth -= damage;

		// Visual feedback - interpolate to red as health decreases
		float healthPercent = carryObjectHealth / maxCarryObjectHealth;
		carryObject->GetRenderObject()->SetColour(Vector4(1.0f - healthPercent * 0.9f, healthPercent, 0, 1));
	}
	else if (carryObjectHealth < maxCarryObjectHealth) {
		// Slowly regenerate health when not taking damage
		carryObjectHealth += dt * 20.0f;
		if (carryObjectHealth > maxCarryObjectHealth) {
			carryObjectHealth = maxCarryObjectHealth;
		}

		float healthPercent = carryObjectHealth / maxCarryObjectHealth;
		carryObject->GetRenderObject()->SetColour(Vector4(1.0f - healthPercent * 0.9f, healthPercent, 0, 1));
	}

	// Object broken!
	if (carryObjectHealth <= 0.0f) {
		carryObject->GetRenderObject()->SetColour(Vector4(1, 0, 0, 1)); // Turn bright red
		carryObject->GetPhysicsObject()->SetLinearVelocity(Vector3(0, 0, 0));
		carryObject->GetPhysicsObject()->SetAngularVelocity(Vector3(0, 0, 0));

		carryObjectRespawning = true;
		respawnTimer = 1.0f; // 1 second respawn delay so it inndicates damage

		Debug::Print("OBJECT DAMAGED! RESPAWNING...", Vector2(5, 40));
	}
}

GameObject* TutorialGame::AddAngryGooseToWorld(const Vector3& position) {
	AngryGoose* goose = new AngryGoose(navGridMap, carryObject, &world);

	float meshSize = 2.0f;
	float inverseMass = 0.5f;

	SphereVolume* volume = new SphereVolume(1.5f);
	goose->SetBoundingVolume(volume);

	// Spawn at NavMesh height + radius to sit on surface
	Vector3 spawnPos = position;
	spawnPos.y = 0.05f + 1.5f;  // NavMesh height + sphere radius

	goose->GetTransform()
		.SetScale(Vector3(meshSize, meshSize, meshSize))
		.SetPosition(spawnPos);

	goose->SetRenderObject(new RenderObject(goose->GetTransform(), gooseMesh, notexMaterial));
	goose->SetPhysicsObject(new PhysicsObject(goose->GetTransform(), goose->GetBoundingVolume()));

	goose->GetRenderObject()->SetColour(Vector4(1.0f, 0.8f, 0.0f, 1.0f));

	goose->GetPhysicsObject()->SetInverseMass(inverseMass);
	goose->GetPhysicsObject()->InitSphereInertia();

	// Lock Y movement to keep on NavMesh plane
	goose->GetPhysicsObject()->SetLinearVelocity(Vector3(0, 0, 0));

	world.AddGameObject(goose);

	return goose;
}

GameObject* TutorialGame::AddEnemyCourierToWorld(const Vector3& position) {
	EnemyCourier* courier = new EnemyCourier(navGridMap, playerObject, &world);

	float meshSize = 3.0f;
	float inverseMass = 0.3f;

	AABBVolume* volume = new AABBVolume(Vector3(0.3f, 0.9f, 0.3f) * meshSize);
	courier->SetBoundingVolume(volume);

	// Spawn at NavMesh height + half height to sit on surface
	Vector3 spawnPos = position;
	spawnPos.y = 0.05f + (0.9f * meshSize);  // NavMesh height + half height

	courier->GetTransform()
		.SetScale(Vector3(meshSize, meshSize, meshSize))
		.SetPosition(spawnPos);

	courier->SetRenderObject(new RenderObject(courier->GetTransform(), enemyMesh, notexMaterial));
	courier->SetPhysicsObject(new PhysicsObject(courier->GetTransform(), courier->GetBoundingVolume()));

	courier->GetRenderObject()->SetColour(Vector4(0.8f, 0.1f, 0.1f, 1.0f));

	courier->GetPhysicsObject()->SetInverseMass(inverseMass);
	courier->GetPhysicsObject()->InitCubeInertia();

	// Lock Y movement
	courier->GetPhysicsObject()->SetLinearVelocity(Vector3(0, 0, 0));

	world.AddGameObject(courier);

	return courier;
}

void TutorialGame::InitSubObjectives() {
	if (subObjectiveManager) {
		delete subObjectiveManager;
	}

	std::cout << "Initializing SubObjectiveManager with NavigationMesh..." << std::endl;

	if (!navGridMap) {
		std::cout << "ERROR: navGridMap is null! Cannot initialize sub-objectives." << std::endl;
		return;
	}

	subObjectiveManager = new SubObjectiveManager(&world, navGridMap, playerObject);

	subObjectiveManager->SetMeshReferences(cubeMesh, glassMaterial);

	subObjectiveManager->SpawnMovingObstacles(3, cubeMesh, checkerMaterial);

	subObjectiveManager->SpawnCollectibleBalls(10, sphereMesh, glassMaterial);

	std::cout << "Sub-objectives initialization complete!" << std::endl;
}

void TutorialGame::UpdateSubObjectives(float dt) {
	if (!subObjectiveManager) return;

	subObjectiveManager->Update(dt);

	// Check if player is holding object
	bool isHoldingObject = (heldObject != nullptr);

	// Check interaction button (E key)
	bool interactPressed = Window::GetKeyboard()->KeyDown(KeyCodes::E);

	subObjectiveManager->CheckMultiplierInteraction(interactPressed, isHoldingObject);
}

void TutorialGame::InitializeMultiplayer(MultiplayerGameManager::GameMode mode, const std::string& ip) {
	switch (mode) {
	case MultiplayerGameManager::SINGLE_PLAYER:
		multiplayerManager->InitializeSinglePlayer();
		break;

	case MultiplayerGameManager::MULTIPLAYER_HOST:
		if (multiplayerManager->InitializeAsHost()) {
			std::cout << "Hosting multiplayer game..." << std::endl;

			// Create player 2 object for the connecting client
			player2Object = AddPlayer2ToWorld(Vector3(10, 5, 10));
			multiplayerManager->SetPlayer2(player2Object);
		}
		break;

	case MultiplayerGameManager::MULTIPLAYER_CLIENT:
		if (multiplayerManager->InitializeAsClient(ip)) {
			std::cout << "Connected to multiplayer game..." << std::endl;

			// In client mode, player2Object represents the remote host's player
			player2Object = AddPlayer2ToWorld(Vector3(10, 5, 10));
			multiplayerManager->SetPlayer2(player2Object);
		}
		break;
	}

	// Set up carry object for multiplayer
	if (carryObject) {
		multiplayerManager->SetCarryObject(carryObject);
		multiplayerManager->SetPlayer1(playerObject);
	}
}

GameObject* TutorialGame::AddPlayer2ToWorld(const Vector3& position) {
	float meshSize = 1.0f;
	float inverseMass = 0.5f;

	GameObject* character = new GameObject("Player2");
	SphereVolume* volume = new SphereVolume(1.0f);

	character->SetBoundingVolume(volume);

	character->GetTransform()
		.SetScale(Vector3(meshSize, meshSize, meshSize))
		.SetPosition(position);

	character->SetRenderObject(new RenderObject(character->GetTransform(), sphereMesh, notexMaterial));
	character->SetPhysicsObject(new PhysicsObject(character->GetTransform(), character->GetBoundingVolume()));

	// bluue colour for player 2oo
	character->GetRenderObject()->SetColour(Vector4(0.2f, 0.2f, 1.0f, 1.0f));

	character->GetPhysicsObject()->SetInverseMass(inverseMass);
	character->GetPhysicsObject()->InitSphereInertia();

	world.AddGameObject(character);

	return character;
}

void TutorialGame::UpdateMultiplayer(float dt) {
	if (multiplayerManager) {
		multiplayerManager->Update(dt);

		// Display multiplayer status
		if (multiplayerManager->IsMultiplayer()) {
			std::string modeText = multiplayerManager->IsHost() ? "HOST" : "CLIENT";
			Debug::Print("Multiplayer Mode: " + modeText, Vector2(5, 75), Debug::CYAN);

			// Show if both players are near object
			if (multiplayerManager->AreBothPlayersNearObject()) {
				Debug::Print("BOTH PLAYERS NEAR OBJECT!", Vector2(5, 80), Debug::GREEN);
			}
			else {
				Debug::Print("Need both players near object to pick up!", Vector2(5, 80), Debug::RED);
			}
		}
	}
}

void TutorialGame::HandleMultiplayerPickup() {
	if (!playerObject || !multiplayerManager) return;

	GameObject* nearbyObject = GetObjectInRange();

	if (nearbyObject && nearbyObject == carryObject) {
		// Check if can pick up in multiplayer
		if (multiplayerManager->IsMultiplayer() && !multiplayerManager->CanPickUpObject()) {
			Debug::Print("Both players must be near object!", Vector2(5, 50), Debug::RED);
			return;
		}

		heldObject = nearbyObject;
		holdConstraint = new PositionConstraint(playerObject, heldObject, 3.0f);
		world.AddConstraint(holdConstraint);

		Debug::Print("Picked up object!", Vector2(5, 35));
	}
}

void TutorialGame::LoadMap() {
	MapData::AddMapToWorld(this);
}

// Pain

GameObject* TutorialGame::AddRotatedCubeToWorld(const Vector3& position, Vector3 dimensions, const Quaternion& orientation, float inverseMass) {
	GameObject* cube = new GameObject();

	// Using OBBVolume for rotated objects
	OBBVolume* volume = new OBBVolume(dimensions);
	cube->SetBoundingVolume(volume);

	cube->GetTransform()
		.SetPosition(position)
		.SetScale(dimensions * 2.0f)
		.SetOrientation(orientation);

	cube->SetRenderObject(new RenderObject(cube->GetTransform(), cubeMesh, checkerMaterial));
	cube->SetPhysicsObject(new PhysicsObject(cube->GetTransform(), cube->GetBoundingVolume()));

	cube->GetPhysicsObject()->SetInverseMass(inverseMass);
	cube->GetPhysicsObject()->InitCubeInertia();

	// Update broadphase AABB
	cube->UpdateBroadphaseAABB();

	world.AddGameObject(cube);

	return cube;
}