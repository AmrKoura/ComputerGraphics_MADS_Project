/*
 * HUD.h
 * 
 * Heads-Up Display and UI rendering
 * Displays score, timer, tokens, nitro bar, menu screens
 * 
 * ASSIGNED TO: SALMA
 */

#ifndef HUD_H
#define HUD_H

#include <stdlib.h>  // Include BEFORE glut.h to avoid exit() redefinition
#include <glut.h>

// Forward declaration
class Game;

// =============================================================================
// HUD CLASS
// =============================================================================

class HUD {
public:
    // Constructor & Destructor
    HUD(int windowWidth, int windowHeight);
    ~HUD();
    
    // Update dimensions (for window resize)
    void UpdateDimensions(int width, int height);
    
    // Render different screens
    void RenderMainMenu();
    void RenderCarSelectScreen(int selectedCar, bool carUnlocked);
    void RenderGameHUD(Game* game);  // In-game HUD
    void RenderScoreScreen(Game* game, bool levelWon, bool isLastLevel);
    void RenderFinalResults(Game* game);
    void RenderPauseMenu();
    
    // Button click detection (returns true if button was clicked)
    bool IsButtonClicked(int mouseX, int mouseY, float buttonX, float buttonY, float buttonWidth, float buttonHeight);
    
private:
    int screenWidth;
    int screenHeight;
    
    // =============================================================================
    // TODO: SALMA - IMPLEMENT THESE FUNCTIONS
    // =============================================================================
    
    /*
     * TODO: SALMA
     * Render text at given position
     * Use GLUT bitmap fonts: GLUT_BITMAP_HELVETICA_18, GLUT_BITMAP_TIMES_ROMAN_24
     * 
     * Example:
     * glRasterPos2f(x, y);
     * for (char c : text) {
     *     glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
     * }
     */
    void DrawText(const char* text, float x, float y, void* font = GLUT_BITMAP_HELVETICA_18);
    
    /*
     * TODO: SALMA
     * Render a button (rectangle with text)
     * 
     * buttonX, buttonY: top-left corner
     * buttonWidth, buttonHeight: size
     * text: button label
     * isHovered: change color if mouse is over button
     */
    void DrawButton(float x, float y, float width, float height, const char* text, bool isHovered = false);
    
    /*
     * TODO: SALMA
     * Render a progress bar (for nitro, time, etc.)
     * 
     * value: 0.0 to 1.0 (percentage)
     * color: RGB values for bar color
     */
    void DrawProgressBar(float x, float y, float width, float height, float value, float r, float g, float b);
    
    /*
     * TODO: SALMA
     * Render a colored rectangle (for backgrounds, overlays, etc.)
     */
    void DrawRect(float x, float y, float width, float height, float r, float g, float b, float alpha = 1.0f);
    
    /*
     * TODO: SALMA
     * Render game title with fancy styling
     * "Urban Drift: City & Runway"
     */
    void DrawGameTitle();
    
    /*
     * TODO: SALMA
     * Render level name
     * "CITY LEVEL" or "AIRPORT LEVEL"
     */
    void DrawLevelName(const char* levelName);
    
    /*
     * TODO: SALMA
     * Render score with animation (scale up briefly when score increases)
     */
    void DrawScore(int score);
    
    /*
     * TODO: SALMA
     * Render token counter
     * "Tokens: 5/10"
     */
    void DrawTokenCounter(int collected, int total);
    
    /*
     * TODO: SALMA
     * Render timer
     * "Time: 03:45"
     * Format: MM:SS
     * Change color to red when time < 30 seconds
     */
    void DrawTimer(float remainingTime);
    
    /*
     * TODO: SALMA
     * Render nitro bar
     * Shows current nitro charge level
     */
    void DrawNitroBar(float nitroCharge);
    
    /*
     * TODO: SALMA
     * Render car preview for car selection screen
     * Show car model rotating
     * 
     * You can use 3D rendering here (set up perspective projection)
     * Or use a 2D placeholder image
     */
    void DrawCarPreview(int carIndex);
    
    /*
     * TODO: SALMA
     * Draw "NEW!" badge for unlocked cars
     */
    void DrawNewBadge(float x, float y);
    
    /*
     * TODO: SALMA
     * Draw lock icon for locked cars
     */
    void DrawLockIcon(float x, float y);
    
    /*
     * TODO: SALMA
     * Convert float time to MM:SS string format
     * Example: 125.5f ? "02:05"
     */
    void FormatTime(float seconds, char* buffer);
};

#endif // HUD_H
