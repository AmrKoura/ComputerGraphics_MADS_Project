/*
 * CityLevel.h
 * 
 * City environment - roads, buildings, obstacles, tokens
 * 
 * ASSIGNED TO: AMR
 */

#ifndef CITYLEVEL_H
#define CITYLEVEL_H

#include <stdlib.h>  // Include BEFORE glut.h to avoid exit() redefinition
#include <glut.h>
#include <vector>
#include "LevelCommon.h"

// Forward declarations
class Model;
struct AICarPathFollower;

// =============================================================================
// AI CAR (SIMPLE PATHFOLLOWER)
// =============================================================================

struct AICarPathFollower {
    float x, y, z;
    float rotation;
    float speed;
    float radius;      // For collision detection
    Model* model;
    
    // Simple path (waypoints)
    std::vector<float> waypointX;
    std::vector<float> waypointZ;
    int currentWaypoint;
};

// =============================================================================
// CITY LEVEL CLASS
// =============================================================================

class CityLevel {
public:
    // Constructor & Destructor
    CityLevel();
    ~CityLevel();
    
    // Initialize level (load models, place objects)
    void Initialize();
    
    // Update (animations, AI cars)
    void Update(float deltaTime);
    
    // Render the entire level
    void Render();
    
    // Collision detection helpers
    std::vector<Token*>& GetTokens() { return tokens; }
    std::vector<Obstacle*>& GetObstacles() { return obstacles; }
    std::vector<AICarPathFollower*>& GetAICars() { return aiCars; }
    
    // Checkpoint
    void GetCheckpointPosition(float& x, float& y, float& z);
    float GetCheckpointRadius() { return 3.0f; }
    
private:
    // Models
    Model* roadStraight;
    Model* roadCorner;
    Model* roadT;
    Model* roadX;
    Model* roadDriveway;
    
    Model* building;
    Model* streetLamp;
    Model* trafficLight;
    Model* tree;
    Model* cone;
    Model* barrier;
    Model* coinToken;
    Model* aiCarModel;
    Model* checkpointGate;  // TODO: AMR - Find/create this model
    
    // Level objects
    std::vector<Token*> tokens;
    std::vector<Obstacle*> obstacles;
    std::vector<AICarPathFollower*> aiCars;
    
    // Checkpoint position
    float checkpointX, checkpointY, checkpointZ;
    
    // Traffic light animation
    float trafficLightTimer;
    int trafficLightState;  // 0=red, 1=yellow, 2=green
    
    // =============================================================================
    // TODO: AMR - IMPLEMENT THESE FUNCTIONS
    // =============================================================================
    
    /*
     * TODO: AMR
     * Load all 3D models for the city level
     * Use ModelLoader::LoadOBJ() for each model
     * 
     * Models to load:
     * - Road pieces: straight, corner, T, X, driveway
     * - Building
     * - Street lamp
     * - Traffic light
     * - Tree
     * - Cone
     * - Barrier
     * - Coin token
     * - AI car (Nissan)
     * - Checkpoint gate (TODO: find this model)
     */
    void LoadModels();
    
    /*
     * TODO: AMR
     * Create the city layout using road pieces
     * Place roads to form streets, intersections
     * 
     * Example:
     * - Place straight roads in a grid pattern
     * - Use corner pieces for turns
     * - Use T and X pieces for intersections
     * 
     * Render roads in RenderRoads()
     */
    void CreateRoadLayout();
    
    /*
     * TODO: AMR
     * Place buildings along the roads
     * Position obstacles (parked cars, barriers, cones, trees)
     * 
     * Add to obstacles vector:
     * obstacles.push_back(new Obstacle{x, y, z, rot, radius, model, type});
     */
    void PlaceBuildingsAndObstacles();
    
    /*
     * TODO: AMR
     * Place 10 collectible tokens around the city
     * Space them out along roads and near corners
     * 
     * Add to tokens vector:
     * tokens.push_back(new Token{x, y, z, 0, false, 0.5f});
     */
    void PlaceTokens();
    
    /*
     * TODO: AMR
     * Set up AI cars with simple path following
     * Each AI car follows a predefined path (waypoints)
     * 
     * Example:
     * AICarPathFollower* car = new AICarPathFollower();
     * car->waypointX = {0, 10, 20, 10, 0};  // Simple loop
     * car->waypointZ = {0, 0, 10, 20, 20};
     * car->currentWaypoint = 0;
     * car->speed = 5.0f;
     * aiCars.push_back(car);
     */
    void SetupAICars();
    
    /*
     * TODO: AMR
     * Place the checkpoint gate at the end of the city
     */
    void PlaceCheckpoint();
    
    /*
     * TODO: AMR
     * Render all road pieces
     * Loop through road layout and draw each piece
     */
    void RenderRoads();
    
    /*
     * TODO: AMR
     * Render all buildings
     */
    void RenderBuildings();
    
    /*
     * TODO: AMR
     * Render street furniture (lamps, traffic lights, trees)
     * Set up lighting for street lamps
     */
    void RenderStreetFurniture();
    
    /*
     * TODO: AMR
     * Render all obstacles (parked cars, barriers, cones)
     */
    void RenderObstacles();
    
    /*
     * TODO: AMR
     * Render all tokens (spinning animation)
     * Skip tokens that are collected (collected == true)
     * 
     * Animation:
     * - Rotate each token around Y-axis
     * - Maybe add bobbing motion (sin wave on Y position)
     */
    void RenderTokens();
    
    /*
     * TODO: AMR
     * Render AI cars
     */
    void RenderAICars();
    
    /*
     * TODO: AMR
     * Render checkpoint gate
     */
    void RenderCheckpoint();
    
    /*
     * TODO: AMR
     * Update token animations (rotation, bobbing)
     */
    void UpdateTokens(float deltaTime);
    
    /*
     * TODO: AMR
     * Update AI cars (move along path)
     * For each AI car:
     * - Move towards current waypoint
     * - When reached, go to next waypoint
     * - Loop back to first waypoint at end
     */
    void UpdateAICars(float deltaTime);
    
    /*
     * TODO: AMR
     * Update traffic light animation
     * Cycle through: Green (5s) ? Yellow (2s) ? Red (5s) ? repeat
     * Update trafficLightState (0=red, 1=yellow, 2=green)
     * 
     * Set light color based on state:
     * - Red: GL_LIGHT1 = red color
     * - Yellow: GL_LIGHT1 = yellow color
     * - Green: GL_LIGHT1 = green color
     */
    void UpdateTrafficLights(float deltaTime);
    
    /*
     * TODO: AMR
     * Set up lighting for the city
     * - Ambient light (overall illumination)
     * - Directional light (sun)
     * - Point lights for street lamps
     */
    void SetupLighting();
};

#endif // CITYLEVEL_H
