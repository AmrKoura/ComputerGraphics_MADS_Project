/*
 * Game.cpp
 * 
 * Implementation of the Game class
 * Contains game loop, state management, and coordination between subsystems
 */

#include "Game.h"
#include "Player.h"
#include "Camera.h"
#include "CityLevel.h"
#include "AirportLevel.h"
#include "HUD.h"
#include <stdio.h>

// =============================================================================
// CONSTRUCTOR & DESTRUCTOR
// =============================================================================

Game::Game(int width, int height) 
    : windowWidth(width), 
      windowHeight(height),
      currentState(STATE_MAIN_MENU),
      previousState(STATE_MAIN_MENU),
      player(nullptr),
      camera(nullptr),
      cityLevel(nullptr),
      airportLevel(nullptr),
      hud(nullptr),
      totalScore(0),
      tokensCollected(0),
      cityLevelTokens(0),
      airportLevelTokens(0),
      remainingTime(300.0f),  // 5 minutes for city level
      levelTimeLimit(300.0f),
      selectedCarIndex(0),
      deltaTime(0.0f),
      lastUpdateTime(0)
{
    // TODO: SALMA - Initialize HUD system
    // hud = new HUD(windowWidth, windowHeight);
    
    printf("Game initialized.\n");
    printf("Window size: %dx%d\n", windowWidth, windowHeight);
}

Game::~Game() {
    // Cleanup all subsystems
    if (player) delete player;
    if (camera) delete camera;
    if (cityLevel) delete cityLevel;
    if (airportLevel) delete airportLevel;
    if (hud) delete hud;
    
    printf("Game destroyed.\n");
}

// =============================================================================
// MAIN GAME LOOP
// =============================================================================

void Game::Update() {
    // Calculate delta time for smooth frame-independent updates
    CalculateDeltaTime();
    
    // Update based on current game state
    switch (currentState) {
        case STATE_MAIN_MENU:
            // TODO: SALMA - Update menu animations if any
            break;
            
        case STATE_CAR_SELECT:
            // TODO: SALMA - Update car preview rotation/animation
            break;
            
        case STATE_CITY_LEVEL:
            UpdateTimer();
            UpdatePlayer();
            UpdateCamera();
            UpdateCityLevel();
            CheckCityCollisions();
            break;
            
        case STATE_AIRPORT_LEVEL:
            UpdateTimer();
            UpdatePlayer();
            UpdateCamera();
            UpdateAirportLevel();
            CheckAirportCollisions();
            break;
            
        case STATE_SCORE_SCREEN:
            // TODO: SALMA - Update score screen animations
            break;
            
        case STATE_FINAL_RESULTS:
            // TODO: SALMA - Update final results animations
            break;
            
        case STATE_PAUSED:
            // Don't update game logic when paused
            break;
    }
}

void Game::Render() {
    // Clear screen and depth buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // Render based on current game state
    switch (currentState) {
        case STATE_MAIN_MENU:
            RenderMainMenu();
            break;
            
        case STATE_CAR_SELECT:
            RenderCarSelect();
            break;
            
        case STATE_CITY_LEVEL:
            SetupPerspectiveProjection();
            RenderCityLevel();
            
            // TODO: SALMA - Render HUD on top
            // SetupOrthographicProjection();
            // hud->RenderGameHUD(this);
            break;
            
        case STATE_AIRPORT_LEVEL:
            SetupPerspectiveProjection();
            RenderAirportLevel();
            
            // TODO: SALMA - Render HUD on top
            // SetupOrthographicProjection();
            // hud->RenderGameHUD(this);
            break;
            
        case STATE_SCORE_SCREEN:
            RenderScoreScreen();
            break;
            
        case STATE_FINAL_RESULTS:
            RenderFinalResults();
            break;
            
        case STATE_PAUSED:
            // Render game in background, then render pause menu on top
            if (previousState == STATE_CITY_LEVEL) {
                SetupPerspectiveProjection();
                RenderCityLevel();
            } else if (previousState == STATE_AIRPORT_LEVEL) {
                SetupPerspectiveProjection();
                RenderAirportLevel();
            }
            RenderPauseMenu();
            break;
    }
    
    // Swap buffers (double buffering)
    glutSwapBuffers();
}

// =============================================================================
// INPUT HANDLING
// =============================================================================

void Game::HandleKeyboard(unsigned char key, int x, int y, bool isPressed) {
    // Handle ESC key for pause/menu
    if (key == 27 && isPressed) {  // ESC key
        if (currentState == STATE_CITY_LEVEL || currentState == STATE_AIRPORT_LEVEL) {
            previousState = currentState;
            currentState = STATE_PAUSED;
        } else if (currentState == STATE_PAUSED) {
            currentState = previousState;
        } else {
            exit(0);  // Exit from menu screens
        }
    }
    
    // Forward input to player during gameplay
    if (currentState == STATE_CITY_LEVEL || currentState == STATE_AIRPORT_LEVEL) {
        // TODO: DANIEL - Forward keyboard input to player
        // if (player) player->HandleKeyboard(key, isPressed);
        
        // TODO: DANIEL - Handle camera switching
        // if (camera) camera->HandleKeyboard(key, isPressed);
    }
    
    // TODO: SALMA - Handle button clicks on menu screens
    // Use keyboard for "Enter" to click buttons, or rely on mouse only
}

void Game::HandleSpecialKey(int key, int x, int y, bool isPressed) {
    // Forward special keys (arrow keys) to player
    if (currentState == STATE_CITY_LEVEL || currentState == STATE_AIRPORT_LEVEL) {
        // TODO: DANIEL - Forward special key input to player
        // if (player) player->HandleSpecialKey(key, isPressed);
    }
}

void Game::HandleMouse(int button, int state, int x, int y) {
    // TODO: SALMA - Handle mouse clicks on buttons in menu screens
    // Example:
    // if (currentState == STATE_MAIN_MENU && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
    //     if (IsClickOnContinueButton(x, y)) {
    //         ChangeState(STATE_CAR_SELECT);
    //     }
    // }
}

void Game::HandleMouseMotion(int x, int y) {
    // Handle mouse motion when button is pressed
    if (currentState == STATE_CITY_LEVEL || currentState == STATE_AIRPORT_LEVEL) {
        // TODO: DANIEL - Forward mouse motion to camera for look around
        // if (camera) camera->HandleMouseMotion(x, y);
    }
}

void Game::HandlePassiveMouseMotion(int x, int y) {
    // Handle mouse motion without button pressed (for hover effects)
    // TODO: SALMA - Use for button hover effects in menus
}

void Game::HandleResize(int width, int height) {
    windowWidth = width;
    windowHeight = height;
    
    // Update viewport
    glViewport(0, 0, width, height);
    
    // Update HUD dimensions
    // TODO: SALMA - Update HUD
    // if (hud) hud->UpdateDimensions(width, height);
    
    printf("Window resized to: %dx%d\n", width, height);
}

// =============================================================================
// GAME STATE MANAGEMENT
// =============================================================================

void Game::ChangeState(GameState newState) {
    printf("Changing state from %d to %d\n", currentState, newState);
    
    // Cleanup old state
    switch (currentState) {
        case STATE_CITY_LEVEL:
            CleanupCityLevel();
            break;
        case STATE_AIRPORT_LEVEL:
            CleanupAirportLevel();
            break;
        default:
            break;
    }
    
    // Initialize new state
    switch (newState) {
        case STATE_MAIN_MENU:
            // TODO: SALMA - Initialize main menu
            break;
            
        case STATE_CAR_SELECT:
            // TODO: SALMA - Initialize car selection screen
            break;
            
        case STATE_CITY_LEVEL:
            StartCityLevel();
            break;
            
        case STATE_AIRPORT_LEVEL:
            StartAirportLevel();
            break;
            
        case STATE_SCORE_SCREEN:
            // TODO: SALMA - Initialize score screen with current results
            break;
            
        case STATE_FINAL_RESULTS:
            // TODO: SALMA - Initialize final results screen
            break;
            
        default:
            break;
    }
    
    currentState = newState;
}

// =============================================================================
// LEVEL MANAGEMENT
// =============================================================================

void Game::StartCityLevel() {
    printf("Starting City Level...\n");
    
    // Initialize city level
    InitCityLevel();
    
    // Initialize player and camera
    InitPlayer(selectedCarIndex);
    InitCamera();
    
    // Set timer for city level (5 minutes)
    levelTimeLimit = 300.0f;
    remainingTime = levelTimeLimit;
    
    // Reset level-specific token count
    cityLevelTokens = 0;
    
    printf("City Level started. Time limit: %.0f seconds\n", levelTimeLimit);
}

void Game::StartAirportLevel() {
    printf("Starting Airport Level...\n");
    
    // Initialize airport level
    InitAirportLevel();
    
    // Re-initialize player at new starting position
    InitPlayer(selectedCarIndex);
    
    // Camera should already be initialized, just reset position
    // TODO: DANIEL - Reset camera to follow player at new position
    
    // Set timer for airport level (3 minutes)
    levelTimeLimit = 180.0f;
    remainingTime = levelTimeLimit;
    
    // Reset level-specific token count
    airportLevelTokens = 0;
    
    printf("Airport Level started. Time limit: %.0f seconds\n", levelTimeLimit);
}

void Game::CompleteLevel() {
    printf("Level completed!\n");
    
    // Add time bonus to score
    int timeBonus = CalculateTimeBonus();
    AddScore(timeBonus);
    
    // Determine next state
    if (currentState == STATE_CITY_LEVEL) {
        // Completed city, move to score screen, then airport
        ChangeState(STATE_SCORE_SCREEN);
    } else if (currentState == STATE_AIRPORT_LEVEL) {
        // Completed airport, move to final results
        ChangeState(STATE_FINAL_RESULTS);
    }
}

void Game::RetryLevel() {
    printf("Retrying level...\n");
    
    if (previousState == STATE_CITY_LEVEL || currentState == STATE_CITY_LEVEL) {
        // Retry city level
        ChangeState(STATE_CITY_LEVEL);
    } else if (previousState == STATE_AIRPORT_LEVEL || currentState == STATE_AIRPORT_LEVEL) {
        // Retry airport level
        ChangeState(STATE_AIRPORT_LEVEL);
    }
}

void Game::RestartGame() {
    printf("Restarting game from beginning...\n");
    
    // Reset all game data
    ResetScore();
    selectedCarIndex = 0;
    
    // Go back to car selection
    ChangeState(STATE_CAR_SELECT);
}

// =============================================================================
// SCORING SYSTEM
// =============================================================================

void Game::AddScore(int points) {
    totalScore += points;
    printf("Score: %d (+%d)\n", totalScore, points);
    
    // TODO: SALMA - Trigger score popup animation on HUD
}

void Game::CollectToken() {
    tokensCollected++;
    
    // Track tokens per level
    if (currentState == STATE_CITY_LEVEL) {
        cityLevelTokens++;
    } else if (currentState == STATE_AIRPORT_LEVEL) {
        airportLevelTokens++;
    }
    
    // Add score for token
    AddScore(100);  // 100 points per token
    
    printf("Token collected! Total: %d\n", tokensCollected);
    
    // TODO: SALMA - Play collection sound effect
    // TODO: SALMA - Show token collection animation on HUD
}

int Game::GetCurrentLevelTokens() const {
    if (currentState == STATE_CITY_LEVEL) {
        return cityLevelTokens;
    } else if (currentState == STATE_AIRPORT_LEVEL) {
        return airportLevelTokens;
    }
    return 0;
}

// =============================================================================
// TODO: SALMA - IMPLEMENT THESE FUNCTIONS
// =============================================================================

void Game::UpdateTimer() {
    // TODO: SALMA
    // Decrease remainingTime by deltaTime
    // If remainingTime <= 0, call OnTimeUp()
}

void Game::OnTimeUp() {
    // TODO: SALMA
    // Set remainingTime to 0
    // Change to STATE_SCORE_SCREEN with "Time's Up!" message
}

void Game::ResetScore() {
    // TODO: SALMA
    // Reset totalScore, tokensCollected, cityLevelTokens, airportLevelTokens to 0
}

int Game::CalculateTimeBonus() {
    // TODO: SALMA
    // Calculate bonus based on remainingTime
    // Example: 10 points per second remaining
    return 0;
}

// =============================================================================
// TODO: AMR & MARWAN - IMPLEMENT THESE FUNCTIONS
// =============================================================================

void Game::InitCityLevel() {
    // TODO: AMR
    // cityLevel = new CityLevel();
    // cityLevel->Initialize();
    printf("TODO: AMR - Initialize City Level\n");
}

void Game::InitAirportLevel() {
    // TODO: MARWAN
    // airportLevel = new AirportLevel();
    // airportLevel->Initialize();
    printf("TODO: MARWAN - Initialize Airport Level\n");
}

void Game::CleanupCityLevel() {
    // TODO: AMR
    // if (cityLevel) {
    //     delete cityLevel;
    //     cityLevel = nullptr;
    // }
}

void Game::CleanupAirportLevel() {
    // TODO: MARWAN
    // if (airportLevel) {
    //     delete airportLevel;
    //     airportLevel = nullptr;
    // }
}

// =============================================================================
// TODO: DANIEL - IMPLEMENT THESE FUNCTIONS
// =============================================================================

void Game::InitPlayer(int carIndex) {
    // TODO: DANIEL
    // if (player) delete player;
    // player = new Player(carIndex);
    // player->SetPosition(startX, startY, startZ);
    printf("TODO: DANIEL - Initialize Player with car index %d\n", carIndex);
}

void Game::InitCamera() {
    // TODO: DANIEL
    // if (camera) delete camera;
    // camera = new Camera();
    // camera->SetTarget(player);
    printf("TODO: DANIEL - Initialize Camera\n");
}

void Game::UpdatePlayer() {
    // TODO: DANIEL
    // if (player) player->Update(deltaTime);
}

void Game::UpdateCamera() {
    // TODO: DANIEL
    // if (camera) camera->Update(deltaTime);
}

// =============================================================================
// TODO: AMR & MARWAN - LEVEL UPDATES AND COLLISIONS
// =============================================================================

void Game::UpdateCityLevel() {
    // TODO: AMR
    // if (cityLevel) cityLevel->Update(deltaTime);
}

void Game::UpdateAirportLevel() {
    // TODO: MARWAN
    // if (airportLevel) airportLevel->Update(deltaTime);
}

void Game::CheckCityCollisions() {
    // TODO: AMR
    // Check player collisions with:
    // - Obstacles (reduce score, shake camera)
    // - Tokens (call CollectToken())
    // - Checkpoint (call CompleteLevel())
    // - AI cars
}

void Game::CheckAirportCollisions() {
    // TODO: MARWAN
    // Similar to CheckCityCollisions but for airport level
}

// =============================================================================
// TODO: SALMA - RENDER MENU SCREENS
// =============================================================================

void Game::RenderMainMenu() {
    // TODO: SALMA
    // Render:
    // - Game title
    // - "Continue" button
    // Use SetupOrthographicProjection() for 2D rendering
    
    SetupOrthographicProjection();
    
    // Placeholder: Just clear with a different color
    glClearColor(0.2f, 0.2f, 0.3f, 1.0f);
    
    printf("TODO: SALMA - Render Main Menu\n");
}

void Game::RenderCarSelect() {
    // TODO: SALMA
    // Render car selection screen
    
    SetupOrthographicProjection();
    glClearColor(0.3f, 0.3f, 0.4f, 1.0f);
    
    printf("TODO: SALMA - Render Car Selection\n");
}

void Game::RenderScoreScreen() {
    // TODO: SALMA
    // Render score screen with results
    
    SetupOrthographicProjection();
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
    
    printf("TODO: SALMA - Render Score Screen\n");
}

void Game::RenderFinalResults() {
    // TODO: SALMA
    // Render final results screen
    
    SetupOrthographicProjection();
    glClearColor(0.0f, 0.2f, 0.1f, 1.0f);
    
    printf("TODO: SALMA - Render Final Results\n");
}

void Game::RenderPauseMenu() {
    // TODO: SALMA
    // Render pause menu overlay
    
    SetupOrthographicProjection();
    
    // Darken background
    glEnable(GL_BLEND);
    glColor4f(0.0f, 0.0f, 0.0f, 0.5f);
    glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(windowWidth, 0);
        glVertex2f(windowWidth, windowHeight);
        glVertex2f(0, windowHeight);
    glEnd();
    
    printf("TODO: SALMA - Render Pause Menu\n");
}

// =============================================================================
// TODO: AMR & MARWAN - RENDER LEVELS
// =============================================================================

void Game::RenderCityLevel() {
    // TODO: AMR
    // if (cityLevel) cityLevel->Render();
    // if (player) player->Render();
    
    // Placeholder: Render a simple ground plane
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
        glVertex3f(-50, 0, -50);
        glVertex3f(50, 0, -50);
        glVertex3f(50, 0, 50);
        glVertex3f(-50, 0, 50);
    glEnd();
    
    printf("TODO: AMR - Render City Level\n");
}

void Game::RenderAirportLevel() {
    // TODO: MARWAN
    // if (airportLevel) airportLevel->Render();
    // if (player) player->Render();
    
    // Placeholder: Similar to city
    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_QUADS);
        glVertex3f(-50, 0, -50);
        glVertex3f(50, 0, -50);
        glVertex3f(50, 0, 50);
        glVertex3f(-50, 0, 50);
    glEnd();
    
    printf("TODO: MARWAN - Render Airport Level\n");
}

// =============================================================================
// HELPER FUNCTIONS
// =============================================================================

void Game::CalculateDeltaTime() {
    int currentTime = glutGet(GLUT_ELAPSED_TIME);
    deltaTime = (currentTime - lastUpdateTime) / 1000.0f;  // Convert to seconds
    lastUpdateTime = currentTime;
    
    // Cap delta time to prevent huge jumps (e.g., when debugging)
    if (deltaTime > 0.1f) deltaTime = 0.1f;
}

void Game::SetupPerspectiveProjection() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    float aspect = (float)windowWidth / (float)windowHeight;
    gluPerspective(45.0f, aspect, 0.1f, 1000.0f);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    // TODO: DANIEL - Apply camera transformation here
    // if (camera) camera->ApplyTransform();
}

void Game::SetupOrthographicProjection() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    gluOrtho2D(0, windowWidth, windowHeight, 0);  // Top-left origin for UI
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
}
