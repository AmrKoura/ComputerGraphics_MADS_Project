/*
 * Game.h
 * 
 * Main game manager class that handles:
 * - Game states (menu, playing, paused, game over)
 * - Level management (switching between city and airport)
 * - Scoring and timer system
 * - Game loop coordination
 * 
 * TODOS DISTRIBUTED TO ALL TEAM MEMBERS
 */

#ifndef GAME_H
#define GAME_H

#include <stdlib.h>  // Include BEFORE glut.h to avoid exit() redefinition
#include <glut.h>

// Forward declarations
class Player;
class Camera;
class CityLevel;
class AirportLevel;
class HUD;

// =============================================================================
// GAME STATES
// =============================================================================

enum GameState {
    STATE_MAIN_MENU,        // Main menu screen
    STATE_CAR_SELECT,       // Car selection screen
    STATE_CITY_LEVEL,       // Playing city level
    STATE_AIRPORT_LEVEL,    // Playing airport level
    STATE_SCORE_SCREEN,     // Score screen between levels
    STATE_FINAL_RESULTS,    // Final results after both levels
    STATE_PAUSED            // Game paused
};

// =============================================================================
// GAME CLASS
// =============================================================================

class Game {
public:
    // Constructor & Destructor
    Game(int width, int height);
    ~Game();
    
    // Main game loop functions
    void Update();
    void Render();
    
    // Input handling
    void HandleKeyboard(unsigned char key, int x, int y, bool isPressed);
    void HandleSpecialKey(int key, int x, int y, bool isPressed);
    void HandleMouse(int button, int state, int x, int y);
    void HandleMouseMotion(int x, int y);
    void HandlePassiveMouseMotion(int x, int y);
    void HandleResize(int width, int height);
    
    // Game state management
    void ChangeState(GameState newState);
    GameState GetCurrentState() const { return currentState; }
    
    // Level management
    void StartCityLevel();
    void StartAirportLevel();
    void CompleteLevel();
    void RetryLevel();
    void RestartGame();
    
    // Scoring system
    void AddScore(int points);
    int GetScore() const { return totalScore; }
    void CollectToken();
    int GetTokensCollected() const { return tokensCollected; }
    int GetCurrentLevelTokens() const;
    
    // Timer system
    float GetRemainingTime() const { return remainingTime; }
    bool IsTimeUp() const { return remainingTime <= 0.0f; }
    
    // Car unlocking
    bool HasUnlockedNewCar() const { return tokensCollected >= 15; }
    
    // Getters for subsystems
    Player* GetPlayer() const { return player; }
    Camera* GetCamera() const { return camera; }
    
private:
    // Window dimensions
    int windowWidth;
    int windowHeight;
    
    // Game state
    GameState currentState;
    GameState previousState;  // For pause/resume
    
    // Subsystems
    Player* player;
    Camera* camera;
    CityLevel* cityLevel;
    AirportLevel* airportLevel;
    HUD* hud;
    
    // Game data
    int totalScore;
    int tokensCollected;
    int cityLevelTokens;
    int airportLevelTokens;
    float remainingTime;
    float levelTimeLimit;
    
    // Selected car (0 = blue car, 1 = audi, etc.)
    int selectedCarIndex;
    
    // Delta time for smooth updates
    float deltaTime;
    int lastUpdateTime;
    
    // =============================================================================
    // TODO: SALMA - Implement these timer functions
    // =============================================================================
    
    /*
     * TODO: SALMA
     * Update the game timer. This should:
     * 1. Decrease remainingTime by deltaTime
     * 2. Check if time has run out
     * 3. If time is up, call OnTimeUp()
     * 4. Only update timer when in STATE_CITY_LEVEL or STATE_AIRPORT_LEVEL
     */
    void UpdateTimer();
    
    /*
     * TODO: SALMA
     * Called when the timer reaches zero
     * Should trigger the score screen with a "loss" state
     */
    void OnTimeUp();
    
    // =============================================================================
    // TODO: SALMA - Implement these scoring functions
    // =============================================================================
    
    /*
     * TODO: SALMA
     * Reset the score and token count
     * Called when starting a new game (not when retrying a level)
     */
    void ResetScore();
    
    /*
     * TODO: SALMA
     * Calculate the final score bonus based on:
     * - Remaining time
     * - Tokens collected
     * - Any other bonuses you want to add
     */
    int CalculateTimeBonus();
    
    // =============================================================================
    // TODO: AMR & MARWAN - Level management helpers
    // =============================================================================
    
    /*
     * TODO: AMR
     * Initialize the city level
     * This should create the CityLevel object and load all city models
     */
    void InitCityLevel();
    
    /*
     * TODO: MARWAN
     * Initialize the airport level  
     * This should create the AirportLevel object and load all airport models
     */
    void InitAirportLevel();
    
    /*
     * TODO: AMR
     * Clean up city level resources
     */
    void CleanupCityLevel();
    
    /*
     * TODO: MARWAN
     * Clean up airport level resources
     */
    void CleanupAirportLevel();
    
    // =============================================================================
    // TODO: DANIEL - Player and camera initialization
    // =============================================================================
    
    /*
     * TODO: DANIEL
     * Initialize the player car
     * Load the selected car model and set up initial position/rotation
     * 
     * Parameters:
     * - carIndex: 0 = blue car, 1 = audi (if unlocked)
     */
    void InitPlayer(int carIndex);
    
    /*
     * TODO: DANIEL
     * Initialize the camera system
     * Set up both first-person and third-person cameras
     */
    void InitCamera();
    
    // =============================================================================
    // TODO: ALL - Render functions for different game states
    // =============================================================================
    
    /*
     * TODO: SALMA
     * Render the main menu
     * Should display:
     * - Game title
     * - "Continue" button
     * - Any decorative elements
     */
    void RenderMainMenu();
    
    /*
     * TODO: SALMA
     * Render the car selection screen
     * Should display:
     * - Available car models (preview)
     * - Car stats/info
     * - "Play" button
     * - Lock icon if car is not unlocked
     */
    void RenderCarSelect();
    
    /*
     * TODO: AMR
     * Render the city level
     * This should call cityLevel->Render()
     */
    void RenderCityLevel();
    
    /*
     * TODO: MARWAN
     * Render the airport level
     * This should call airportLevel->Render()
     */
    void RenderAirportLevel();
    
    /*
     * TODO: SALMA
     * Render the score screen (shown after each level)
     * Should display:
     * - Level completed/failed
     * - Score earned
     * - Tokens collected
     * - Time remaining/Time's up
     * - "Next Level" button (if won and more levels available)
     * - "Retry" button
     * - "Play Again" button (restart from level 1)
     */
    void RenderScoreScreen();
    
    /*
     * TODO: SALMA
     * Render the final results screen (after both levels)
     * Should display:
     * - Total score
     * - Total tokens collected
     * - Summary of both levels
     * - Unlocked cars (if 15+ tokens)
     * - "Play Again" button
     */
    void RenderFinalResults();
    
    /*
     * TODO: SALMA
     * Render pause menu overlay
     * Should display:
     * - "Paused" text
     * - "Resume" button
     * - "Quit to Menu" button
     */
    void RenderPauseMenu();
    
    // =============================================================================
    // TODO: DANIEL - Update functions
    // =============================================================================
    
    /*
     * TODO: DANIEL
     * Update player physics and movement
     * This should call player->Update(deltaTime)
     */
    void UpdatePlayer();
    
    /*
     * TODO: DANIEL
     * Update camera position/rotation to follow player
     * This should call camera->Update(deltaTime)
     */
    void UpdateCamera();
    
    // =============================================================================
    // TODO: AMR & MARWAN - Level updates
    // =============================================================================
    
    /*
     * TODO: AMR
     * Update city level (animations, AI cars, etc.)
     */
    void UpdateCityLevel();
    
    /*
     * TODO: MARWAN
     * Update airport level (animations, luggage carts, etc.)
     */
    void UpdateAirportLevel();
    
    // =============================================================================
    // TODO: AMR & MARWAN - Collision detection
    // =============================================================================
    
    /*
     * TODO: AMR
     * Check collisions in city level
     * Should check:
     * - Player vs. obstacles
     * - Player vs. tokens (call CollectToken() if hit)
     * - Player vs. checkpoint (call CompleteLevel() if reached)
     * - Player vs. AI cars
     */
    void CheckCityCollisions();
    
    /*
     * TODO: MARWAN
     * Check collisions in airport level
     * Similar to CheckCityCollisions but for airport obstacles
     */
    void CheckAirportCollisions();
    
    // =============================================================================
    // HELPER FUNCTIONS
    // =============================================================================
    
    // Calculate delta time
    void CalculateDeltaTime();
    
    // Setup projection matrix (for 3D rendering)
    void SetupPerspectiveProjection();
    
    // Setup orthographic projection (for 2D UI rendering)
    void SetupOrthographicProjection();
};

#endif // GAME_H
