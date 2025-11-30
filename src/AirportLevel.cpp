/*
 * AirportLevel.cpp
 * 
 * Implementation of Airport Level
 * 
 * ASSIGNED TO: MARWAN
 */

#include "AirportLevel.h"
#include "ModelLoader.h"
#include <stdio.h>
#include <math.h>

// =============================================================================
// CONSTRUCTOR & DESTRUCTOR
// =============================================================================

AirportLevel::AirportLevel()
    : runway(nullptr), hangar(nullptr), controlTower(nullptr),
      airplane(nullptr), luggageCartModel(nullptr),
      cone(nullptr), barrier(nullptr), fuelTank(nullptr), crate(nullptr),
      coinToken(nullptr), checkpointGate(nullptr),
      checkpointX(0.0f), checkpointY(0.0f), checkpointZ(0.0f),
      runwayLightTimer(0.0f), currentRunwayLight(0), totalRunwayLights(20),
      beaconRotation(0.0f), beaconRotationSpeed(30.0f)  // 30 degrees/second
{
    printf("AirportLevel created.\n");
}

AirportLevel::~AirportLevel() {
    // Clean up
    for (Token* token : tokens) delete token;
    tokens.clear();
    
    for (Obstacle* obstacle : obstacles) delete obstacle;
    obstacles.clear();
    
    for (LuggageCart* cart : luggageCarts) delete cart;
    luggageCarts.clear();
    
    printf("AirportLevel destroyed.\n");
}

// =============================================================================
// INITIALIZATION
// =============================================================================

void AirportLevel::Initialize() {
    printf("Initializing Airport Level...\n");
    
    LoadModels();
    CreateRunwayLayout();
    PlaceBuildingsAndObstacles();
    PlaceTokens();
    SetupLuggageCarts();
    PlaceCheckpoint();
    SetupRunwayLights();
    SetupLighting();
    
    printf("Airport Level initialized successfully.\n");
}

// =============================================================================
// UPDATE
// =============================================================================

void AirportLevel::Update(float deltaTime) {
    UpdateTokens(deltaTime);
    UpdateLuggageCarts(deltaTime);
    UpdateRunwayLights(deltaTime);
    UpdateBeacon(deltaTime);
}

// =============================================================================
// RENDER
// =============================================================================

void AirportLevel::Render() {
    RenderRunways();
    RenderBuildings();
    RenderObstacles();
    RenderTokens();
    RenderLuggageCarts();
    RenderCheckpoint();
    RenderRunwayLights();
    RenderBeacon();
}

// =============================================================================
// COLLISION HELPERS
// =============================================================================

void AirportLevel::GetCheckpointPosition(float& x, float& y, float& z) {
    x = checkpointX;
    y = checkpointY;
    z = checkpointZ;
}

// =============================================================================
// TODO: MARWAN - IMPLEMENT ALL THESE FUNCTIONS
// Follow the same pattern as CityLevel.cpp (check that file for examples)
// =============================================================================

void AirportLevel::LoadModels() {
    // TODO: MARWAN
    // Load airport models
    // Reuse cone, barrier, and coin token from city:
    // cone = ModelLoader::LoadOBJ("models/cone/Traffic_Cone_MidPoly.obj");
    // barrier = ModelLoader::LoadOBJ("models/road barrier/barrier.obj");
    // coinToken = ModelLoader::LoadOBJ("models/coin token/3D_Coin_Gold.obj");
    
    printf("TODO: MARWAN - Load airport models\n");
    printf("  You need to find/add: runway, hangar, control tower, airplane, luggage cart, fuel tank, crate\n");
}

void AirportLevel::CreateRunwayLayout() {
    // TODO: MARWAN
    printf("TODO: MARWAN - Create runway layout\n");
}

void AirportLevel::PlaceBuildingsAndObstacles() {
    // TODO: MARWAN
    printf("TODO: MARWAN - Place buildings and obstacles\n");
}

void AirportLevel::PlaceTokens() {
    // TODO: MARWAN
    // Place 10 tokens (same pattern as CityLevel)
    printf("TODO: MARWAN - Place 10 tokens\n");
}

void AirportLevel::SetupLuggageCarts() {
    // TODO: MARWAN
    printf("TODO: MARWAN - Setup luggage carts with paths\n");
}

void AirportLevel::PlaceCheckpoint() {
    // TODO: MARWAN
    // checkpointX = 100.0f;  // End of runway
    // checkpointZ = 0.0f;
    printf("TODO: MARWAN - Place checkpoint\n");
}

void AirportLevel::SetupRunwayLights() {
    // TODO: MARWAN
    printf("TODO: MARWAN - Setup runway light positions\n");
}

void AirportLevel::RenderRunways() {
    // TODO: MARWAN
    
    // Placeholder: Gray ground
    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_QUADS);
        glVertex3f(-100, 0, -100);
        glVertex3f(100, 0, -100);
        glVertex3f(100, 0, 100);
        glVertex3f(-100, 0, 100);
    glEnd();
    
    printf("TODO: MARWAN - Render runways\n");
}

void AirportLevel::RenderBuildings() {
    // TODO: MARWAN
    printf("TODO: MARWAN - Render buildings\n");
}

void AirportLevel::RenderObstacles() {
    // TODO: MARWAN
    printf("TODO: MARWAN - Render obstacles\n");
}

void AirportLevel::RenderTokens() {
    // TODO: MARWAN
    // Same as CityLevel::RenderTokens()
    printf("TODO: MARWAN - Render tokens\n");
}

void AirportLevel::RenderLuggageCarts() {
    // TODO: MARWAN
    printf("TODO: MARWAN - Render luggage carts\n");
}

void AirportLevel::RenderCheckpoint() {
    // TODO: MARWAN
    
    // Placeholder
    glPushMatrix();
    glTranslatef(checkpointX, checkpointY + 2.0f, checkpointZ);
    glColor3f(0.0f, 1.0f, 0.0f);
    glutSolidCube(4.0f);
    glPopMatrix();
    
    printf("TODO: MARWAN - Render checkpoint\n");
}

void AirportLevel::RenderRunwayLights() {
    // TODO: MARWAN
    printf("TODO: MARWAN - Render runway lights (blinking sequence)\n");
}

void AirportLevel::RenderBeacon() {
    // TODO: MARWAN
    printf("TODO: MARWAN - Render rotating beacon spotlight\n");
}

void AirportLevel::UpdateTokens(float deltaTime) {
    // TODO: MARWAN
    // Same as CityLevel::UpdateTokens()
    printf("TODO: MARWAN - Update token animations\n");
}

void AirportLevel::UpdateLuggageCarts(float deltaTime) {
    // TODO: MARWAN
    // Same pattern as CityLevel::UpdateAICars()
    printf("TODO: MARWAN - Update luggage cart movement\n");
}

void AirportLevel::UpdateRunwayLights(float deltaTime) {
    // TODO: MARWAN
    printf("TODO: MARWAN - Update runway light blinking\n");
}

void AirportLevel::UpdateBeacon(float deltaTime) {
    // TODO: MARWAN
    beaconRotation += beaconRotationSpeed * deltaTime;
    if (beaconRotation >= 360.0f) beaconRotation -= 360.0f;
    
    printf("TODO: MARWAN - Update beacon rotation and spotlight direction\n");
}

void AirportLevel::SetupLighting() {
    // TODO: MARWAN
    printf("TODO: MARWAN - Setup lighting\n");
}
