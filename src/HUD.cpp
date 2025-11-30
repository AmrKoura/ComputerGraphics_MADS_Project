/*
 * HUD.cpp
 * 
 * Implementation of HUD class
 * 
 * ASSIGNED TO: SALMA
 */

#include "HUD.h"
#include "Game.h"
#include <stdio.h>
#include <string.h>

// =============================================================================
// CONSTRUCTOR & DESTRUCTOR
// =============================================================================

HUD::HUD(int windowWidth, int windowHeight)
    : screenWidth(windowWidth), screenHeight(windowHeight)
{
    printf("HUD created (%dx%d).\n", windowWidth, windowHeight);
}

HUD::~HUD() {
    printf("HUD destroyed.\n");
}

// =============================================================================
// UPDATE DIMENSIONS
// =============================================================================

void HUD::UpdateDimensions(int width, int height) {
    screenWidth = width;
    screenHeight = height;
    printf("HUD dimensions updated: %dx%d\n", width, height);
}

// =============================================================================
// BUTTON CLICK DETECTION
// =============================================================================

bool HUD::IsButtonClicked(int mouseX, int mouseY, float buttonX, float buttonY, float buttonWidth, float buttonHeight) {
    return (mouseX >= buttonX && mouseX <= buttonX + buttonWidth &&
            mouseY >= buttonY && mouseY <= buttonY + buttonHeight);
}

// =============================================================================
// TODO: SALMA - IMPLEMENT ALL RENDER FUNCTIONS
// =============================================================================

void HUD::RenderMainMenu() {
    // TODO: SALMA
    // Display:
    // - Game title (big, centered)
    // - "Continue" button (centered)
    // - Maybe some decorative elements
    
    printf("TODO: SALMA - Render main menu\n");
}

void HUD::RenderCarSelectScreen(int selectedCar, bool carUnlocked) {
    // TODO: SALMA
    // Display:
    // - "Select Your Car" title
    // - Car preview (3D model or placeholder)
    // - Car name
    // - Lock icon if not unlocked
    // - "< Previous" and "Next >" buttons to switch cars
    // - "Play" button (only if car is unlocked)
    
    printf("TODO: SALMA - Render car selection screen\n");
}

void HUD::RenderGameHUD(Game* game) {
    // TODO: SALMA
    // Display during gameplay:
    // - Level name (top-left)
    // - Score (top-right)
    // - Token counter (top-left, below level name)
    // - Timer (top-center)
    // - Nitro bar (bottom-center)
    //
    // Get data from game:
    // int score = game->GetScore();
    // int tokens = game->GetTokensCollected();
    // float time = game->GetRemainingTime();
    // float nitro = game->GetPlayer()->GetNitroCharge();
    
    printf("TODO: SALMA - Render in-game HUD\n");
}

void HUD::RenderScoreScreen(Game* game, bool levelWon, bool isLastLevel) {
    // TODO: SALMA
    // Display:
    // - "Level Complete!" or "Time's Up!"
    // - Score earned
    // - Tokens collected
    // - Time remaining (if won)
    // - Buttons:
    //   - "Next Level" (if won and not last level)
    //   - "Retry" button
    //   - "Play Again" button (restart from level 1)
    
    printf("TODO: SALMA - Render score screen\n");
}

void HUD::RenderFinalResults(Game* game) {
    // TODO: SALMA
    // Display:
    // - "Game Complete!" title
    // - Total score
    // - Total tokens collected
    // - Summary of both levels
    // - "NEW CAR UNLOCKED!" message if earned
    // - Show which cars are now available
    // - "Play Again" button
    
    printf("TODO: SALMA - Render final results\n");
}

void HUD::RenderPauseMenu() {
    // TODO: SALMA
    // Display:
    // - Semi-transparent dark overlay
    // - "PAUSED" text
    // - "Resume" button
    // - "Quit to Menu" button
    
    printf("TODO: SALMA - Render pause menu\n");
}

// =============================================================================
// TODO: SALMA - IMPLEMENT HELPER FUNCTIONS
// =============================================================================

void HUD::DrawText(const char* text, float x, float y, void* font) {
    // TODO: SALMA
    // glRasterPos2f(x, y);
    // for (int i = 0; i < strlen(text); i++) {
    //     glutBitmapCharacter(font, text[i]);
    // }
    
    printf("TODO: SALMA - Draw text: %s at (%.0f, %.0f)\n", text, x, y);
}

void HUD::DrawButton(float x, float y, float width, float height, const char* text, bool isHovered) {
    // TODO: SALMA
    // Draw rectangle (background)
    // if (isHovered) use lighter color
    // Draw text centered in button
    
    printf("TODO: SALMA - Draw button: %s\n", text);
}

void HUD::DrawProgressBar(float x, float y, float width, float height, float value, float r, float g, float b) {
    // TODO: SALMA
    // Draw background (dark gray)
    // Draw filled portion based on value (0.0 to 1.0)
    
    printf("TODO: SALMA - Draw progress bar: %.0f%%\n", value * 100);
}

void HUD::DrawRect(float x, float y, float width, float height, float r, float g, float b, float alpha) {
    // TODO: SALMA
    // glColor4f(r, g, b, alpha);
    // glBegin(GL_QUADS);
    //     glVertex2f(x, y);
    //     glVertex2f(x + width, y);
    //     glVertex2f(x + width, y + height);
    //     glVertex2f(x, y + height);
    // glEnd();
    
    printf("TODO: SALMA - Draw rectangle\n");
}

void HUD::DrawGameTitle() {
    // TODO: SALMA
    printf("TODO: SALMA - Draw game title\n");
}

void HUD::DrawLevelName(const char* levelName) {
    // TODO: SALMA
    printf("TODO: SALMA - Draw level name: %s\n", levelName);
}

void HUD::DrawScore(int score) {
    // TODO: SALMA
    // char scoreText[50];
    // sprintf(scoreText, "Score: %d", score);
    // DrawText(scoreText, x, y, font);
    
    printf("TODO: SALMA - Draw score: %d\n", score);
}

void HUD::DrawTokenCounter(int collected, int total) {
    // TODO: SALMA
    printf("TODO: SALMA - Draw token counter: %d/%d\n", collected, total);
}

void HUD::DrawTimer(float remainingTime) {
    // TODO: SALMA
    // char timeText[20];
    // FormatTime(remainingTime, timeText);
    // If remainingTime < 30: use red color
    // DrawText(timeText, x, y, font);
    
    printf("TODO: SALMA - Draw timer: %.0f seconds\n", remainingTime);
}

void HUD::DrawNitroBar(float nitroCharge) {
    // TODO: SALMA
    printf("TODO: SALMA - Draw nitro bar: %.0f%%\n", nitroCharge * 100);
}

void HUD::DrawCarPreview(int carIndex) {
    // TODO: SALMA
    printf("TODO: SALMA - Draw car preview (car %d)\n", carIndex);
}

void HUD::DrawNewBadge(float x, float y) {
    // TODO: SALMA
    printf("TODO: SALMA - Draw NEW! badge\n");
}

void HUD::DrawLockIcon(float x, float y) {
    // TODO: SALMA
    printf("TODO: SALMA - Draw lock icon\n");
}

void HUD::FormatTime(float seconds, char* buffer) {
    // TODO: SALMA
    // int minutes = (int)(seconds / 60);
    // int secs = (int)seconds % 60;
    // sprintf(buffer, "%02d:%02d", minutes, secs);
    
    sprintf(buffer, "00:00");
}
