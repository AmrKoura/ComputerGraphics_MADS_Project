/*
 * Camera.cpp
 * 
 * Implementation of Camera class
 * 
 * ASSIGNED TO: DANIEL
 */

#include "Camera.h"
#include "Player.h"
#include <stdio.h>
#include <math.h>

// =============================================================================
// CONSTRUCTOR & DESTRUCTOR
// =============================================================================

Camera::Camera()
    : player(nullptr),
      currentMode(CAMERA_THIRD_PERSON),
      posX(0.0f), posY(5.0f), posZ(10.0f),
      lookX(0.0f), lookY(0.0f), lookZ(0.0f),
      upX(0.0f), upY(1.0f), upZ(0.0f),
      fpOffsetY(1.5f),  // Eye level
      fpOffsetZ(-0.5f),
      fpYaw(0.0f),
      fpPitch(0.0f),
      tpDistance(8.0f),
      tpHeight(3.0f),
      tpOffsetX(0.0f),
      tpOrbitAngle(0.0f),
      tpPitch(20.0f),
      smoothFactor(0.1f),
      targetPosX(0.0f), targetPosY(5.0f), targetPosZ(10.0f),
      lastMouseX(0), lastMouseY(0),
      firstMouse(true),
      mouseSensitivity(0.1f),
      shakeIntensity(0.0f),
      shakeDuration(0.0f),
      shakeTime(0.0f),
      isTransitioning(false),
      transitionProgress(0.0f),
      transitionFrom(CAMERA_THIRD_PERSON),
      transitionTo(CAMERA_THIRD_PERSON)
{
    printf("Camera created (Third-Person mode).\n");
}

Camera::~Camera() {
    printf("Camera destroyed.\n");
}

// =============================================================================
// SET TARGET
// =============================================================================

void Camera::SetTarget(Player* targetPlayer) {
    player = targetPlayer;
    printf("Camera target set to player.\n");
}

// =============================================================================
// UPDATE
// =============================================================================

void Camera::Update(float deltaTime) {
    if (!player) {
        printf("WARNING: Camera has no target player!\n");
        return;
    }
    
    if (isTransitioning) {
        UpdateTransition(deltaTime);
    } else {
        if (currentMode == CAMERA_FIRST_PERSON) {
            UpdateFirstPerson(deltaTime);
        } else {
            UpdateThirdPerson(deltaTime);
        }
    }
    
    // Update shake effect
    if (shakeTime > 0) {
        ApplyShake();
        shakeTime -= deltaTime;
        if (shakeTime < 0) shakeTime = 0;
    }
}

// =============================================================================
// APPLY TRANSFORMATION
// =============================================================================

void Camera::ApplyTransform() {
    gluLookAt(
        posX, posY, posZ,      // Camera position
        lookX, lookY, lookZ,   // Look at point
        upX, upY, upZ          // Up vector
    );
}

// =============================================================================
// INPUT HANDLING
// =============================================================================

void Camera::HandleKeyboard(unsigned char key, bool isPressed) {
    if (!isPressed) return;  // Only handle key press, not release
    
    switch (key) {
        case '1':
            SwitchToFirstPerson();
            break;
            
        case '2':
            SwitchToThirdPerson();
            break;
            
        case 'c':
        case 'C':
            ToggleCamera();
            break;
            
        default:
            break;
    }
}

void Camera::HandleMouseMotion(int x, int y) {
    if (firstMouse) {
        lastMouseX = x;
        lastMouseY = y;
        firstMouse = false;
    }
    
    int deltaX = x - lastMouseX;
    int deltaY = y - lastMouseY;
    
    lastMouseX = x;
    lastMouseY = y;
    
    // TODO: DANIEL
    // Apply mouse movement to camera rotation
    // In first-person: adjust fpYaw and fpPitch
    // In third-person: adjust tpOrbitAngle and tpPitch
    
    if (currentMode == CAMERA_FIRST_PERSON) {
        // fpYaw += deltaX * mouseSensitivity;
        // fpPitch -= deltaY * mouseSensitivity;
        // Clamp pitch to prevent flipping
        // if (fpPitch > 89.0f) fpPitch = 89.0f;
        // if (fpPitch < -89.0f) fpPitch = -89.0f;
    } else {
        // tpOrbitAngle += deltaX * mouseSensitivity * 0.5f;
        // tpPitch -= deltaY * mouseSensitivity * 0.5f;
        // Clamp pitch
        // if (tpPitch > 60.0f) tpPitch = 60.0f;
        // if (tpPitch < 5.0f) tpPitch = 5.0f;
    }
}

// =============================================================================
// CAMERA MODE SWITCHING
// =============================================================================

void Camera::SwitchToFirstPerson() {
    if (currentMode == CAMERA_FIRST_PERSON) return;
    
    printf("Switching to First-Person camera...\n");
    
    transitionFrom = currentMode;
    transitionTo = CAMERA_FIRST_PERSON;
    currentMode = CAMERA_FIRST_PERSON;
    isTransitioning = true;
    transitionProgress = 0.0f;
    
    // Reset first-person look angles
    fpYaw = 0.0f;
    fpPitch = 0.0f;
}

void Camera::SwitchToThirdPerson() {
    if (currentMode == CAMERA_THIRD_PERSON) return;
    
    printf("Switching to Third-Person camera...\n");
    
    transitionFrom = currentMode;
    transitionTo = CAMERA_THIRD_PERSON;
    currentMode = CAMERA_THIRD_PERSON;
    isTransitioning = true;
    transitionProgress = 0.0f;
}

void Camera::ToggleCamera() {
    if (currentMode == CAMERA_FIRST_PERSON) {
        SwitchToThirdPerson();
    } else {
        SwitchToFirstPerson();
    }
}

// =============================================================================
// CAMERA SHAKE
// =============================================================================

void Camera::Shake(float intensity, float duration) {
    shakeIntensity = intensity;
    shakeDuration = duration;
    shakeTime = duration;
    
    printf("Camera shake: intensity=%.2f, duration=%.2f\n", intensity, duration);
}

// =============================================================================
// TODO: DANIEL - IMPLEMENT THESE FUNCTIONS
// =============================================================================

void Camera::UpdateFirstPerson(float deltaTime) {
    // TODO: DANIEL
    //
    // STEP 1: Get player position and rotation
    // float playerX = player->GetX();
    // float playerY = player->GetY();
    // float playerZ = player->GetZ();
    // float playerRot = player->GetRotation();
    //
    // STEP 2: Calculate camera position (inside car)
    // Convert player rotation to radians
    // float radians = playerRot * 3.14159f / 180.0f;
    // posX = playerX + sin(radians) * fpOffsetZ;
    // posY = playerY + fpOffsetY;
    // posZ = playerZ - cos(radians) * fpOffsetZ;
    //
    // STEP 3: Calculate look direction based on fpYaw and fpPitch
    // Combine player rotation with mouse look
    // float totalYaw = playerRot + fpYaw;
    // float yawRad = totalYaw * 3.14159f / 180.0f;
    // float pitchRad = fpPitch * 3.14159f / 180.0f;
    //
    // lookX = posX + sin(yawRad) * cos(pitchRad);
    // lookY = posY + sin(pitchRad);
    // lookZ = posZ - cos(yawRad) * cos(pitchRad);
    
    // Placeholder: Simple fixed first-person view
    if (player) {
        float playerX = player->GetX();
        float playerY = player->GetY();
        float playerZ = player->GetZ();
        float playerRot = player->GetRotation();
        
        float radians = playerRot * 3.14159f / 180.0f;
        
        posX = playerX;
        posY = playerY + 2.0f;  // Eye level
        posZ = playerZ;
        
        lookX = playerX + sin(radians);
        lookY = playerY + 2.0f;
        lookZ = playerZ - cos(radians);
    }
    
    printf("TODO: DANIEL - Implement first-person camera update\n");
}

void Camera::UpdateThirdPerson(float deltaTime) {
    // TODO: DANIEL
    //
    // STEP 1: Get player position and rotation
    // float playerX = player->GetX();
    // float playerY = player->GetY();
    // float playerZ = player->GetZ();
    // float playerRot = player->GetRotation();
    //
    // STEP 2: Calculate target camera position (behind and above car)
    // Combine player rotation with orbit angle
    // float totalAngle = playerRot + tpOrbitAngle;
    // float radians = totalAngle * 3.14159f / 180.0f;
    // float pitchRad = tpPitch * 3.14159f / 180.0f;
    //
    // targetPosX = playerX - sin(radians) * tpDistance * cos(pitchRad);
    // targetPosY = playerY + tpHeight + tpDistance * sin(pitchRad);
    // targetPosZ = playerZ + cos(radians) * tpDistance * cos(pitchRad);
    //
    // STEP 3: Smoothly move camera towards target position
    // posX += (targetPosX - posX) * smoothFactor;
    // posY += (targetPosY - posY) * smoothFactor;
    // posZ += (targetPosZ - posZ) * smoothFactor;
    //
    // STEP 4: Look at the player
    // lookX = playerX;
    // lookY = playerY + 1.0f;  // Look at car center
    // lookZ = playerZ;
    
    // Placeholder: Simple third-person view
    if (player) {
        float playerX = player->GetX();
        float playerY = player->GetY();
        float playerZ = player->GetZ();
        float playerRot = player->GetRotation();
        
        float radians = playerRot * 3.14159f / 180.0f;
        
        targetPosX = playerX - sin(radians) * tpDistance;
        targetPosY = playerY + tpHeight;
        targetPosZ = playerZ + cos(radians) * tpDistance;
        
        // Smooth following
        posX += (targetPosX - posX) * smoothFactor;
        posY += (targetPosY - posY) * smoothFactor;
        posZ += (targetPosZ - posZ) * smoothFactor;
        
        lookX = playerX;
        lookY = playerY + 1.0f;
        lookZ = playerZ;
    }
    
    printf("TODO: DANIEL - Implement third-person camera update\n");
}

void Camera::ApplyShake() {
    // TODO: DANIEL
    //
    // Add random small offset to camera position
    // Intensity decreases over time
    //
    // float currentIntensity = shakeIntensity * (shakeTime / shakeDuration);
    // float shakeX = ((rand() % 100 - 50) / 50.0f) * currentIntensity;
    // float shakeY = ((rand() % 100 - 50) / 50.0f) * currentIntensity;
    // float shakeZ = ((rand() % 100 - 50) / 50.0f) * currentIntensity;
    //
    // posX += shakeX;
    // posY += shakeY;
    // posZ += shakeZ;
    
    printf("TODO: DANIEL - Apply camera shake\n");
}

void Camera::UpdateTransition(float deltaTime) {
    // TODO: DANIEL
    //
    // Smoothly transition between camera modes
    //
    // transitionProgress += deltaTime * 2.0f;  // 0.5 second transition
    // if (transitionProgress >= 1.0f) {
    //     transitionProgress = 1.0f;
    //     isTransitioning = false;
    // }
    //
    // Interpolate between old and new camera positions
    // Use transitionProgress as interpolation factor (0 to 1)
    
    // For now, just end transition immediately
    transitionProgress = 1.0f;
    isTransitioning = false;
    
    printf("TODO: DANIEL - Implement camera transition\n");
}

void Camera::CalculateTargetPosition() {
    // TODO: DANIEL
    // This is a helper function for smooth camera following
    // Already partially implemented in UpdateThirdPerson
    
    printf("TODO: DANIEL - Calculate target camera position\n");
}
