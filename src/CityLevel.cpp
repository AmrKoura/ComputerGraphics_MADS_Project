/*
 * CityLevel.cpp
 * 
 * Implementation of City Level
 * 
 * ASSIGNED TO: AMR
 */

#include "CityLevel.h"
#include "ModelLoader.h"
#include <stdio.h>
#include <math.h>

// =============================================================================
// CONSTRUCTOR & DESTRUCTOR
// =============================================================================

CityLevel::CityLevel()
    : roadStraight(nullptr), roadCorner(nullptr), roadT(nullptr),
      roadX(nullptr), roadDriveway(nullptr),
      building(nullptr), streetLamp(nullptr), trafficLight(nullptr),
      tree(nullptr), cone(nullptr), barrier(nullptr),
      coinToken(nullptr), aiCarModel(nullptr), checkpointGate(nullptr),
      checkpointX(0.0f), checkpointY(0.0f), checkpointZ(0.0f),
      trafficLightTimer(0.0f), trafficLightState(2)  // Start with green
{
    printf("CityLevel created.\n");
}

CityLevel::~CityLevel() {
    // TODO: AMR - Clean up all models and objects
    // Delete all tokens
    for (Token* token : tokens) {
        delete token;
    }
    tokens.clear();
    
    // Delete all obstacles
    for (Obstacle* obstacle : obstacles) {
        delete obstacle;
    }
    obstacles.clear();
    
    // Delete all AI cars
    for (AICarPathFollower* car : aiCars) {
        delete car;
    }
    aiCars.clear();
    
    // Delete models (if dynamically allocated)
    // TODO: AMR - Delete model objects
    
    printf("CityLevel destroyed.\n");
}

// =============================================================================
// INITIALIZATION
// =============================================================================

void CityLevel::Initialize() {
    printf("Initializing City Level...\n");
    
    LoadModels();
    CreateRoadLayout();
    PlaceBuildingsAndObstacles();
    PlaceTokens();
    SetupAICars();
    PlaceCheckpoint();
    SetupLighting();
    
    printf("City Level initialized successfully.\n");
}

// =============================================================================
// UPDATE
// =============================================================================

void CityLevel::Update(float deltaTime) {
    UpdateTokens(deltaTime);
    UpdateAICars(deltaTime);
    UpdateTrafficLights(deltaTime);
}

// =============================================================================
// RENDER
// =============================================================================

void CityLevel::Render() {
    RenderRoads();
    RenderBuildings();
    RenderStreetFurniture();
    RenderObstacles();
    RenderTokens();
    RenderAICars();
    RenderCheckpoint();
}

// =============================================================================
// COLLISION HELPERS
// =============================================================================

void CityLevel::GetCheckpointPosition(float& x, float& y, float& z) {
    x = checkpointX;
    y = checkpointY;
    z = checkpointZ;
}

// =============================================================================
// TODO: AMR - IMPLEMENT ALL THESE FUNCTIONS
// =============================================================================

void CityLevel::LoadModels() {
    // TODO: AMR
    // Load all models using ModelLoader::LoadOBJ()
    //
    // Example:
    // roadStraight = ModelLoader::LoadOBJ("models/street/Road-2-Lane-Straight.obj");
    // roadCorner = ModelLoader::LoadOBJ("models/street/Road-2-Lane-Corner.obj");
    // roadT = ModelLoader::LoadOBJ("models/street/Road-2-Lane-T.obj");
    // roadX = ModelLoader::LoadOBJ("models/street/Road-2-Lane-X.obj");
    // roadDriveway = ModelLoader::LoadOBJ("models/street/Road-2-Lane-Driveway.obj");
    //
    // building = ModelLoader::LoadOBJ("models/building city/objBuilding.obj");
    // streetLamp = ModelLoader::LoadOBJ("models/street lamp/LAMP_OBJ.obj");
    // trafficLight = ModelLoader::LoadOBJ("models/traffic light/SemaforoFree.obj");
    // tree = ModelLoader::LoadOBJ("models/tree/autumn tree001-obj.obj");
    // cone = ModelLoader::LoadOBJ("models/cone/Traffic_Cone_MidPoly.obj");
    // barrier = ModelLoader::LoadOBJ("models/road barrier/barrier.obj");
    // coinToken = ModelLoader::LoadOBJ("models/coin token/3D_Coin_Gold.obj");
    // aiCarModel = ModelLoader::LoadOBJ("models/AI car/Nissan_350Z.obj");
    //
    // checkpointGate = ModelLoader::LoadOBJ("models/checkpoint/gate.obj");  // TODO: Find this model
    
    printf("TODO: AMR - Load all city models\n");
}

void CityLevel::CreateRoadLayout() {
    // TODO: AMR
    // Design your city street layout
    //
    // Example: Simple grid layout
    // For a 5x5 grid of streets:
    //
    // for (int row = 0; row < 5; row++) {
    //     for (int col = 0; col < 5; col++) {
    //         float x = col * 10.0f;  // 10 units between roads
    //         float z = row * 10.0f;
    //         
    //         // Place straight road (or corner/T/X based on position)
    //         // Store road info for rendering
    //     }
    // }
    //
    // Or create a more interesting layout with turns and intersections
    
    printf("TODO: AMR - Create road layout\n");
}

void CityLevel::PlaceBuildingsAndObstacles() {
    // TODO: AMR
    // Place buildings along roads
    // Place obstacles (parked cars, barriers, cones, trees)
    //
    // Example:
    // Obstacle* parkedCar = new Obstacle();
    // parkedCar->x = 5.0f;
    // parkedCar->y = 0.0f;
    // parkedCar->z = 3.0f;
    // parkedCar->rotation = 0.0f;
    // parkedCar->radius = 2.0f;
    // parkedCar->model = aiCarModel;  // Reuse AI car model for parked cars
    // parkedCar->type = 0;  // Type 0 = parked car
    // obstacles.push_back(parkedCar);
    //
    // Repeat for barriers, cones, trees, etc.
    
    printf("TODO: AMR - Place buildings and obstacles\n");
}

void CityLevel::PlaceTokens() {
    // TODO: AMR
    // Place 10 tokens around the city
    // Make sure they're spaced out and accessible
    //
    // Example:
    // Token* token1 = new Token();
    // token1->x = 5.0f;
    // token1->y = 1.0f;  // Float above ground
    // token1->z = 5.0f;
    // token1->rotation = 0.0f;
    // token1->collected = false;
    // token1->radius = 0.5f;
    // tokens.push_back(token1);
    //
    // Repeat for 9 more tokens
    
    printf("TODO: AMR - Place 10 tokens\n");
}

void CityLevel::SetupAICars() {
    // TODO: AMR
    // Create AI cars that follow predefined paths
    //
    // Example:
    // AICarPathFollower* car1 = new AICarPathFollower();
    // car1->x = 0.0f;
    // car1->y = 0.0f;
    // car1->z = 0.0f;
    // car1->rotation = 0.0f;
    // car1->speed = 5.0f;
    // car1->radius = 1.5f;
    // car1->model = aiCarModel;
    // 
    // // Define simple circular path
    // car1->waypointX = {0, 10, 20, 10, 0};
    // car1->waypointZ = {0, 0, 10, 20, 20};
    // car1->currentWaypoint = 0;
    //
    // aiCars.push_back(car1);
    //
    // Create 2-3 AI cars for variety
    
    printf("TODO: AMR - Setup AI cars\n");
}

void CityLevel::PlaceCheckpoint() {
    // TODO: AMR
    // Set checkpoint position at the end of the city
    // This is where the player needs to reach to complete the level
    //
    // checkpointX = 50.0f;  // Far end of city
    // checkpointY = 0.0f;
    // checkpointZ = 50.0f;
    
    printf("TODO: AMR - Place checkpoint gate\n");
}

void CityLevel::RenderRoads() {
    // TODO: AMR
    // Render all road pieces based on your layout from CreateRoadLayout()
    //
    // Example:
    // for (each road piece in layout) {
    //     glPushMatrix();
    //     glTranslatef(road.x, road.y, road.z);
    //     glRotatef(road.rotation, 0, 1, 0);
    //     if (road.type == STRAIGHT) roadStraight->Draw();
    //     else if (road.type == CORNER) roadCorner->Draw();
    //     // ... etc
    //     glPopMatrix();
    // }
    
    // Placeholder: Draw a simple ground plane
    glColor3f(0.3f, 0.3f, 0.3f);  // Gray asphalt
    glBegin(GL_QUADS);
        glVertex3f(-100, 0, -100);
        glVertex3f(100, 0, -100);
        glVertex3f(100, 0, 100);
        glVertex3f(-100, 0, 100);
    glEnd();
    
    printf("TODO: AMR - Render roads\n");
}

void CityLevel::RenderBuildings() {
    // TODO: AMR
    // Render all buildings
    //
    // Example:
    // for (each building position) {
    //     glPushMatrix();
    //     glTranslatef(x, y, z);
    //     glRotatef(rotation, 0, 1, 0);
    //     if (building) building->Draw();
    //     glPopMatrix();
    // }
    
    printf("TODO: AMR - Render buildings\n");
}

void CityLevel::RenderStreetFurniture() {
    // TODO: AMR
    // Render street lamps, traffic lights, trees
    //
    // Also set up point lights for street lamps:
    // glEnable(GL_LIGHT2);
    // GLfloat lampPosition[] = {lampX, lampY, lampZ, 1.0f};
    // GLfloat lampColor[] = {1.0f, 0.9f, 0.7f, 1.0f};  // Warm yellow light
    // glLightfv(GL_LIGHT2, GL_POSITION, lampPosition);
    // glLightfv(GL_LIGHT2, GL_DIFFUSE, lampColor);
    
    printf("TODO: AMR - Render street furniture\n");
}

void CityLevel::RenderObstacles() {
    // TODO: AMR
    // Render all obstacles
    //
    // for (Obstacle* obstacle : obstacles) {
    //     glPushMatrix();
    //     glTranslatef(obstacle->x, obstacle->y, obstacle->z);
    //     glRotatef(obstacle->rotation, 0, 1, 0);
    //     if (obstacle->model) obstacle->model->Draw();
    //     glPopMatrix();
    // }
    
    printf("TODO: AMR - Render obstacles\n");
}

void CityLevel::RenderTokens() {
    // TODO: AMR
    // Render all tokens with spinning animation
    //
    // for (Token* token : tokens) {
    //     if (token->collected) continue;  // Skip collected tokens
    //     
    //     glPushMatrix();
    //     glTranslatef(token->x, token->y, token->z);
    //     glRotatef(token->rotation, 0, 1, 0);  // Spin around Y-axis
    //     
    //     // Optional: Add bobbing motion
    //     // float bob = sin(glutGet(GLUT_ELAPSED_TIME) * 0.003f) * 0.2f;
    //     // glTranslatef(0, bob, 0);
    //     
    //     if (coinToken) coinToken->Draw();
    //     glPopMatrix();
    // }
    
    printf("TODO: AMR - Render tokens\n");
}

void CityLevel::RenderAICars() {
    // TODO: AMR
    // Render all AI cars
    //
    // for (AICarPathFollower* car : aiCars) {
    //     glPushMatrix();
    //     glTranslatef(car->x, car->y, car->z);
    //     glRotatef(car->rotation, 0, 1, 0);
    //     if (car->model) car->model->Draw();
    //     glPopMatrix();
    // }
    
    printf("TODO: AMR - Render AI cars\n");
}

void CityLevel::RenderCheckpoint() {
    // TODO: AMR
    // Render checkpoint gate
    //
    // glPushMatrix();
    // glTranslatef(checkpointX, checkpointY, checkpointZ);
    // if (checkpointGate) checkpointGate->Draw();
    // glPopMatrix();
    
    // Placeholder: Draw a simple colored cube as checkpoint
    glPushMatrix();
    glTranslatef(checkpointX, checkpointY + 2.0f, checkpointZ);
    glColor3f(0.0f, 1.0f, 0.0f);  // Green
    glutSolidCube(4.0f);
    glPopMatrix();
    
    printf("TODO: AMR - Render checkpoint\n");
}

void CityLevel::UpdateTokens(float deltaTime) {
    // TODO: AMR
    // Update token rotation for spinning animation
    //
    // for (Token* token : tokens) {
    //     if (!token->collected) {
    //         token->rotation += 90.0f * deltaTime;  // 90 degrees per second
    //         if (token->rotation > 360.0f) token->rotation -= 360.0f;
    //     }
    // }
    
    printf("TODO: AMR - Update token animations\n");
}

void CityLevel::UpdateAICars(float deltaTime) {
    // TODO: AMR
    // Update AI car positions along their paths
    //
    // for (AICarPathFollower* car : aiCars) {
    //     // Get current waypoint
    //     float targetX = car->waypointX[car->currentWaypoint];
    //     float targetZ = car->waypointZ[car->currentWaypoint];
    //     
    //     // Calculate direction to waypoint
    //     float dx = targetX - car->x;
    //     float dz = targetZ - car->z;
    //     float distance = sqrt(dx*dx + dz*dz);
    //     
    //     if (distance < 1.0f) {
    //         // Reached waypoint, move to next
    //         car->currentWaypoint++;
    //         if (car->currentWaypoint >= car->waypointX.size()) {
    //             car->currentWaypoint = 0;  // Loop back
    //         }
    //     } else {
    //         // Move towards waypoint
    //         car->x += (dx / distance) * car->speed * deltaTime;
    //         car->z += (dz / distance) * car->speed * deltaTime;
    //         
    //         // Update rotation to face direction
    //         car->rotation = atan2(dx, dz) * 180.0f / 3.14159f;
    //     }
    // }
    
    printf("TODO: AMR - Update AI cars\n");
}

void CityLevel::UpdateTrafficLights(float deltaTime) {
    // TODO: AMR
    // Update traffic light color cycle
    //
    // trafficLightTimer += deltaTime;
    //
    // // Green (5 seconds)
    // if (trafficLightState == 2 && trafficLightTimer >= 5.0f) {
    //     trafficLightState = 1;  // Change to yellow
    //     trafficLightTimer = 0.0f;
    // }
    // // Yellow (2 seconds)
    // else if (trafficLightState == 1 && trafficLightTimer >= 2.0f) {
    //     trafficLightState = 0;  // Change to red
    //     trafficLightTimer = 0.0f;
    // }
    // // Red (5 seconds)
    // else if (trafficLightState == 0 && trafficLightTimer >= 5.0f) {
    //     trafficLightState = 2;  // Change to green
    //     trafficLightTimer = 0.0f;
    // }
    //
    // // Set traffic light color (GL_LIGHT1)
    // GLfloat lightColor[4];
    // if (trafficLightState == 0) {  // Red
    //     lightColor[0] = 1.0f; lightColor[1] = 0.0f; lightColor[2] = 0.0f; lightColor[3] = 1.0f;
    // } else if (trafficLightState == 1) {  // Yellow
    //     lightColor[0] = 1.0f; lightColor[1] = 1.0f; lightColor[2] = 0.0f; lightColor[3] = 1.0f;
    // } else {  // Green
    //     lightColor[0] = 0.0f; lightColor[1] = 1.0f; lightColor[2] = 0.0f; lightColor[3] = 1.0f;
    // }
    // glLightfv(GL_LIGHT1, GL_DIFFUSE, lightColor);
    
    printf("TODO: AMR - Update traffic lights\n");
}

void CityLevel::SetupLighting() {
    // TODO: AMR
    // Set up lighting for the city
    //
    // // Ambient light (overall illumination)
    // GLfloat ambientLight[] = {0.3f, 0.3f, 0.3f, 1.0f};
    // glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientLight);
    //
    // // Directional light (sun)
    // GLfloat sunPosition[] = {100.0f, 200.0f, 100.0f, 0.0f};  // 0.0f = directional
    // GLfloat sunColor[] = {0.8f, 0.8f, 0.7f, 1.0f};  // Warm sunlight
    // glLightfv(GL_LIGHT0, GL_POSITION, sunPosition);
    // glLightfv(GL_LIGHT0, GL_DIFFUSE, sunColor);
    //
    // // Enable GL_LIGHT1 for traffic lights (updated in UpdateTrafficLights)
    // glEnable(GL_LIGHT1);
    
    printf("TODO: AMR - Setup lighting\n");
}
