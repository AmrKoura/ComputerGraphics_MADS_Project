/*
 * Camera.h
 * 
 * Camera system - First-person and third-person cameras
 * 
 * ASSIGNED TO: DANIEL
 */

#ifndef CAMERA_H
#define CAMERA_H

#include <stdlib.h>  // Include BEFORE glut.h to avoid exit() redefinition
#include <glut.h>

// Forward declaration
class Player;

// =============================================================================
// CAMERA MODES
// =============================================================================

enum CameraMode {
    CAMERA_FIRST_PERSON,   // Inside the car (driver's seat)
    CAMERA_THIRD_PERSON    // Behind and above the car
};

// =============================================================================
// CAMERA CLASS
// =============================================================================

class Camera {
public:
    // Constructor & Destructor
    Camera();
    ~Camera();
    
    // Set the player to follow
    void SetTarget(Player* targetPlayer);
    
    // Update camera position/rotation
    void Update(float deltaTime);
    
    // Apply camera transformation (call before rendering scene)
    void ApplyTransform();
    
    // Input handling
    void HandleKeyboard(unsigned char key, bool isPressed);
    void HandleMouseMotion(int x, int y);
    
    // Camera mode switching
    void SwitchToFirstPerson();
    void SwitchToThirdPerson();
    void ToggleCamera();
    CameraMode GetMode() const { return currentMode; }
    
    // Camera shake effect (for collisions, etc.)
    void Shake(float intensity, float duration);
    
private:
    // Target player
    Player* player;
    
    // Camera mode
    CameraMode currentMode;
    
    // Camera position and orientation
    float posX, posY, posZ;
    float lookX, lookY, lookZ;
    float upX, upY, upZ;
    
    // First-person camera settings
    float fpOffsetY;  // Height offset from car (eye level)
    float fpOffsetZ;  // Forward offset from car center
    float fpYaw;      // Left/right rotation (mouse)
    float fpPitch;    // Up/down rotation (mouse)
    
    // Third-person camera settings
    float tpDistance;   // Distance behind car
    float tpHeight;     // Height above car
    float tpOffsetX;    // Side offset (for orbit)
    float tpOrbitAngle; // Angle around car (mouse)
    float tpPitch;      // Up/down angle (mouse)
    
    // Camera smoothing (for smooth following)
    float smoothFactor;
    float targetPosX, targetPosY, targetPosZ;
    
    // Mouse control
    int lastMouseX, lastMouseY;
    bool firstMouse;
    float mouseSensitivity;
    
    // Camera shake
    float shakeIntensity;
    float shakeDuration;
    float shakeTime;
    
    // Transition animation (when switching cameras)
    bool isTransitioning;
    float transitionProgress;  // 0.0 to 1.0
    CameraMode transitionFrom;
    CameraMode transitionTo;
    
    // =============================================================================
    // TODO: DANIEL - IMPLEMENT THESE FUNCTIONS
    // =============================================================================
    
    /*
     * TODO: DANIEL
     * Update first-person camera
     * Should:
     * - Position camera inside the car (driver's seat)
     * - Apply player's rotation
     * - Handle mouse look (fpYaw and fpPitch)
     * - Clamp pitch to prevent flipping
     */
    void UpdateFirstPerson(float deltaTime);
    
    /*
     * TODO: DANIEL
     * Update third-person camera
     * Should:
     * - Position camera behind and above the car
     * - Apply smooth following (use smoothFactor)
     * - Handle mouse orbit (tpOrbitAngle and tpPitch)
     * - Keep camera looking at car
     */
    void UpdateThirdPerson(float deltaTime);
    
    /*
     * TODO: DANIEL
     * Apply camera shake effect
     * Adds small random offset to camera position
     * Decrease shake intensity over time
     */
    void ApplyShake();
    
    /*
     * TODO: DANIEL
     * Handle smooth camera transition animation
     * Interpolate between old and new camera positions
     * When switching from first-person to third-person or vice versa
     */
    void UpdateTransition(float deltaTime);
    
    /*
     * TODO: DANIEL
     * Calculate target camera position for smooth following
     * Used in third-person mode
     */
    void CalculateTargetPosition();
};

#endif // CAMERA_H
