/*
 * Urban Drift: City & Runway
 * Main Entry Point
 * 
 * This file initializes GLUT, creates the game window, and forwards
 * all callbacks to the Game manager class.
 */

#include <stdlib.h>  // Include BEFORE glut.h to avoid exit() redefinition
#include <glut.h>
#include <stdio.h>
#include "Game.h"

// Global game instance
Game* game = nullptr;

// Window dimensions
int windowWidth = 1920;
int windowHeight = 1080;

// =============================================================================
// GLUT CALLBACK FUNCTIONS
// These forward the calls to the Game instance
// =============================================================================

void Display() {
    if (game) {
        game->Render();
    }
}

void Keyboard(unsigned char key, int x, int y) {
    if (game) {
        game->HandleKeyboard(key, x, y, true);
    }
}

void KeyboardUp(unsigned char key, int x, int y) {
    if (game) {
        game->HandleKeyboard(key, x, y, false);
    }
}

void Special(int key, int x, int y) {
    if (game) {
        game->HandleSpecialKey(key, x, y, true);
    }
}

void SpecialUp(int key, int x, int y) {
    if (game) {
        game->HandleSpecialKey(key, x, y, false);
    }
}

void Mouse(int button, int state, int x, int y) {
    if (game) {
        game->HandleMouse(button, state, x, y);
    }
}

void MouseMotion(int x, int y) {
    if (game) {
        game->HandleMouseMotion(x, y);
    }
}

void PassiveMouseMotion(int x, int y) {
    if (game) {
        game->HandlePassiveMouseMotion(x, y);
    }
}

void Reshape(int width, int height) {
    if (game) {
        game->HandleResize(width, height);
    }
}

void Update() {
    if (game) {
        game->Update();
        glutPostRedisplay();
    }
}

// =============================================================================
// MAIN FUNCTION
// =============================================================================

int main(int argc, char** argv) {
    // Initialize GLUT
    glutInit(&argc, argv);
    
    // Set display mode: Double buffer, RGB color, Depth buffer
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    
    // Set window size and position
    glutInitWindowSize(windowWidth, windowHeight);
    glutInitWindowPosition(0, 0);
    
    // Create window
    glutCreateWindow("Urban Drift: City & Runway");
    
    // Register GLUT callback functions
    glutDisplayFunc(Display);
    glutKeyboardFunc(Keyboard);
    glutKeyboardUpFunc(KeyboardUp);
    glutSpecialFunc(Special);
    glutSpecialUpFunc(SpecialUp);
    glutMouseFunc(Mouse);
    glutMotionFunc(MouseMotion);
    glutPassiveMotionFunc(PassiveMouseMotion);
    glutReshapeFunc(Reshape);
    glutIdleFunc(Update);
    
    // OpenGL initialization
    glClearColor(0.53f, 0.81f, 0.92f, 1.0f);  // Sky blue background
    glEnable(GL_DEPTH_TEST);                   // Enable depth testing
    glEnable(GL_LIGHTING);                     // Enable lighting
    glEnable(GL_LIGHT0);                       // Enable default light
    glEnable(GL_COLOR_MATERIAL);               // Enable color material
    glEnable(GL_NORMALIZE);                    // Normalize normals automatically
    glShadeModel(GL_SMOOTH);                   // Smooth shading
    
    // Enable blending for transparency effects
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Create game instance
    game = new Game(windowWidth, windowHeight);
    
    printf("===========================================\n");
    printf("  Urban Drift: City & Runway\n");
    printf("===========================================\n");
    printf("Controls:\n");
    printf("  W/Up Arrow    - Accelerate\n");
    printf("  S/Down Arrow  - Brake/Reverse\n");
    printf("  A/Left Arrow  - Steer Left\n");
    printf("  D/Right Arrow - Steer Right\n");
    printf("  Left Shift    - Handbrake\n");
    printf("  Space         - Nitro Boost\n");
    printf("  1             - First-Person Camera\n");
    printf("  2             - Third-Person Camera\n");
    printf("  Mouse         - Look Around / Orbit Camera\n");
    printf("  ESC           - Exit Game\n");
    printf("===========================================\n");
    printf("Objective:\n");
    printf("  Collect tokens and reach the checkpoint!\n");
    printf("  City Level: 10 tokens, 5:00 minutes\n");
    printf("  Airport Level: 10 tokens, 3:00 minutes\n");
    printf("  Unlock new cars by collecting 15+ tokens!\n");
    printf("===========================================\n\n");
    
    // Start GLUT main loop
    glutMainLoop();
    
    // Cleanup (never reached in GLUT, but good practice)
    delete game;
    
    return 0;
}
