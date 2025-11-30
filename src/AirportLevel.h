/*
 * AirportLevel.h
 * 
 * Airport environment - runways, hangars, airplanes, luggage carts
 * 
 * ASSIGNED TO: MARWAN
 */

#ifndef AIRPORTLEVEL_H
#define AIRPORTLEVEL_H

#include <stdlib.h>  // Include BEFORE glut.h to avoid exit() redefinition
#include <glut.h>
#include <vector>
#include "LevelCommon.h"

// Forward declarations
class Model;
struct LuggageCart;

// =============================================================================
// LUGGAGE CART (MOVING OBSTACLE)
// =============================================================================

struct LuggageCart {
    float x, y, z;
    float rotation;
    float speed;
    float radius;
    Model* model;
    
    // Simple path (waypoints)
    std::vector<float> waypointX;
    std::vector<float> waypointZ;
    int currentWaypoint;
};

// =============================================================================
// AIRPORT LEVEL CLASS
// =============================================================================

class AirportLevel {
public:
    // Constructor & Destructor
    AirportLevel();
    ~AirportLevel();
    
    // Initialize level (load models, place objects)
    void Initialize();
    
    // Update (animations, luggage carts, runway lights)
    void Update(float deltaTime);
    
    // Render the entire level
    void Render();
    
    // Collision detection helpers
    std::vector<Token*>& GetTokens() { return tokens; }
    std::vector<Obstacle*>& GetObstacles() { return obstacles; }
    std::vector<LuggageCart*>& GetLuggageCarts() { return luggageCarts; }
    
    // Checkpoint
    void GetCheckpointPosition(float& x, float& y, float& z);
    float GetCheckpointRadius() { return 3.0f; }
    
private:
    // Models
    Model* runway;
    Model* hangar;
    Model* controlTower;
    Model* airplane;
    Model* luggageCartModel;
    Model* cone;
    Model* barrier;
    Model* fuelTank;
    Model* crate;
    Model* coinToken;  // Reuse from city
    Model* checkpointGate;  // Reuse from city
    
    // Level objects
    std::vector<Token*> tokens;
    std::vector<Obstacle*> obstacles;
    std::vector<LuggageCart*> luggageCarts;
    
    // Checkpoint position
    float checkpointX, checkpointY, checkpointZ;
    
    // Runway lights animation (blinking sequence)
    float runwayLightTimer;
    int currentRunwayLight;  // Which light in sequence is on
    int totalRunwayLights;
    
    // Control tower beacon (rotating spotlight)
    float beaconRotation;
    float beaconRotationSpeed;
    
    // =============================================================================
    // TODO: MARWAN - IMPLEMENT THESE FUNCTIONS
    // =============================================================================
    
    /*
     * TODO: MARWAN
     * Load all 3D models for the airport level
     * Use ModelLoader::LoadOBJ() for each model
     * 
     * Models you need to find/create:
     * - Runway/taxiway pieces
     * - Hangar building
     * - Control tower
     * - Airplane (parked)
     * - Luggage cart
     * - Fuel tank
     * - Cargo crates
     * 
     * Models you can reuse from city:
     * - Cone (models/cone/Traffic_Cone_MidPoly.obj)
     * - Barrier (models/road barrier/barrier.obj)
     * - Coin token (models/coin token/3D_Coin_Gold.obj)
     * - Checkpoint gate (if Amr finds one)
     */
    void LoadModels();
    
    /*
     * TODO: MARWAN
     * Create the runway layout
     * Place runways with markings
     * Create taxiways connecting different areas
     * 
     * Runway should be long and wide (for player to drive fast)
     */
    void CreateRunwayLayout();
    
    /*
     * TODO: MARWAN
     * Place airport buildings (hangars, control tower, terminal parts)
     * Place static obstacles:
     * - Parked airplanes
     * - Fuel tanks
     * - Cargo crates
     * - Cones and barriers
     * 
     * Add to obstacles vector similar to CityLevel
     */
    void PlaceBuildingsAndObstacles();
    
    /*
     * TODO: MARWAN
     * Place 10 collectible tokens around the airport
     * Consider placing some near:
     * - Runway edges
     * - Between obstacles (for challenge)
     * - Near hangars
     */
    void PlaceTokens();
    
    /*
     * TODO: MARWAN
     * Set up luggage carts that move along fixed paths
     * Similar to AI cars in city level
     * 
     * Example:
     * LuggageCart* cart = new LuggageCart();
     * cart->waypointX = {0, 20, 40, 20, 0};
     * cart->waypointZ = {0, 0, 20, 40, 40};
     * cart->currentWaypoint = 0;
     * cart->speed = 3.0f;  // Slower than cars
     * luggageCarts.push_back(cart);
     */
    void SetupLuggageCarts();
    
    /*
     * TODO: MARWAN
     * Place the checkpoint gate at the end of the runway
     */
    void PlaceCheckpoint();
    
    /*
     * TODO: MARWAN
     * Set up runway edge lights (positions for blinking animation)
     * These will be simple point lights along the runway
     * totalRunwayLights = number of lights (e.g., 20)
     */
    void SetupRunwayLights();
    
    /*
     * TODO: MARWAN
     * Render runway and taxiways
     */
    void RenderRunways();
    
    /*
     * TODO: MARWAN
     * Render airport buildings (hangars, control tower)
     */
    void RenderBuildings();
    
    /*
     * TODO: MARWAN
     * Render all obstacles (airplanes, crates, cones, barriers)
     */
    void RenderObstacles();
    
    /*
     * TODO: MARWAN
     * Render all tokens (same spinning animation as city)
     */
    void RenderTokens();
    
    /*
     * TODO: MARWAN
     * Render luggage carts
     */
    void RenderLuggageCarts();
    
    /*
     * TODO: MARWAN
     * Render checkpoint gate
     */
    void RenderCheckpoint();
    
    /*
     * TODO: MARWAN
     * Render runway lights
     * Highlight the current light in the blinking sequence
     */
    void RenderRunwayLights();
    
    /*
     * TODO: MARWAN
     * Render control tower beacon (rotating spotlight)
     * Use glLight with GL_SPOT_CUTOFF and GL_SPOT_DIRECTION
     */
    void RenderBeacon();
    
    /*
     * TODO: MARWAN
     * Update token rotation (same as city)
     */
    void UpdateTokens(float deltaTime);
    
    /*
     * TODO: MARWAN
     * Update luggage cart positions along paths
     * Similar to UpdateAICars in CityLevel
     */
    void UpdateLuggageCarts(float deltaTime);
    
    /*
     * TODO: MARWAN
     * Update runway light blinking animation
     * Cycle through lights in sequence (like a "chase" effect)
     * 
     * runwayLightTimer += deltaTime;
     * if (runwayLightTimer >= 0.2f) {  // Change every 0.2 seconds
     *     currentRunwayLight++;
     *     if (currentRunwayLight >= totalRunwayLights) currentRunwayLight = 0;
     *     runwayLightTimer = 0.0f;
     * }
     */
    void UpdateRunwayLights(float deltaTime);
    
    /*
     * TODO: MARWAN
     * Update control tower beacon rotation
     * beaconRotation += beaconRotationSpeed * deltaTime;
     * if (beaconRotation >= 360.0f) beaconRotation -= 360.0f;
     * 
     * Then update spotlight direction based on rotation
     */
    void UpdateBeacon(float deltaTime);
    
    /*
     * TODO: MARWAN
     * Set up lighting for the airport
     * - Ambient light
     * - Directional light (sun/moonlight)
     * - Runway lights (point lights)
     * - Beacon (spotlight)
     */
    void SetupLighting();
};

#endif // AIRPORTLEVEL_H
