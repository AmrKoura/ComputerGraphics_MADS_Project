/*
 * Player.cpp
 * 
 * Implementation of Player class
 * 
 * ASSIGNED TO: DANIEL
 */

#include "Player.h"
#include "ModelLoader.h"
#include <stdio.h>
#include <math.h>

// =============================================================================
// CONSTRUCTOR & DESTRUCTOR
// =============================================================================

Player::Player(int carModelIndex)
    : carModel(nullptr),
      carIndex(carModelIndex),
      posX(0.0f), posY(0.0f), posZ(0.0f),
      rotation(0.0f),
      wheelRotation(0.0f),
      bodyTilt(0.0f),
      speed(0.0f),
      acceleration(10.0f),
      maxSpeed(30.0f),
      brakeForce(15.0f),
      turnSpeed(120.0f),
      friction(5.0f),
      velocityX(0.0f), velocityZ(0.0f),
      collisionRadius(1.5f),
      collisionShakeTime(0.0f),
      nitroActive(false),
      nitroCharge(1.0f),
      nitroRechargeRate(0.05f),  // 20 seconds to fully recharge (1.0 / 20)
      nitroBoostMultiplier(2.0f),
      keyForward(false), keyBackward(false),
      keyLeft(false), keyRight(false),
      keyHandbrake(false), keyNitro(false),
      slowingDown(false)
{
    LoadCarModel();
    
    printf("Player created with car index %d\n", carIndex);
}

Player::~Player() {
    // TODO: DANIEL - Delete car model if allocated
    // if (carModel) delete carModel;
    
    printf("Player destroyed.\n");
}

// =============================================================================
// MAIN UPDATE
// =============================================================================

void Player::Update(float deltaTime) {
    if (slowingDown) {
        // Gradually slow down to stop (victory animation)
        speed *= 0.95f;
        if (speed < 0.1f) speed = 0.0f;
    } else {
        UpdatePhysics(deltaTime);
        UpdateNitro(deltaTime);
    }
    
    UpdateAnimations(deltaTime);
}

// =============================================================================
// RENDERING
// =============================================================================

void Player::Render() {
    RenderCar();
    
    if (nitroActive) {
        RenderNitroEffect();
    }
}

// =============================================================================
// INPUT HANDLING
// =============================================================================

void Player::HandleKeyboard(unsigned char key, bool isPressed) {
    switch (key) {
        case 'w':
        case 'W':
            keyForward = isPressed;
            break;
            
        case 's':
        case 'S':
            keyBackward = isPressed;
            break;
            
        case 'a':
        case 'A':
            keyLeft = isPressed;
            break;
            
        case 'd':
        case 'D':
            keyRight = isPressed;
            break;
            
        case ' ':  // Space bar for nitro
            keyNitro = isPressed;
            break;
            
        case 'x':  // X key for handbrake
        case 'X':
            keyHandbrake = isPressed;
            break;
            
        default:
            break;
    }
}

void Player::HandleSpecialKey(int key, bool isPressed) {
    switch (key) {
        case GLUT_KEY_UP:
            keyForward = isPressed;
            break;
            
        case GLUT_KEY_DOWN:
            keyBackward = isPressed;
            break;
            
        case GLUT_KEY_LEFT:
            keyLeft = isPressed;
            break;
            
        case GLUT_KEY_RIGHT:
            keyRight = isPressed;
            break;
            
        // Note: GLUT doesn't support shift key in special keys
        // Use 'x' key for handbrake instead (handled in HandleKeyboard)
            
        default:
            break;
    }
}

// =============================================================================
// POSITION AND ORIENTATION
// =============================================================================

void Player::SetPosition(float x, float y, float z) {
    posX = x;
    posY = y;
    posZ = z;
}

void Player::GetPosition(float& x, float& y, float& z) const {
    x = posX;
    y = posY;
    z = posZ;
}

// =============================================================================
// COLLISION
// =============================================================================

void Player::OnCollision() {
    // TODO: DANIEL
    // Called when player hits an obstacle
    // Should:
    // - Reduce speed slightly
    // - Set collisionShakeTime to trigger shake animation
    // - Play collision sound effect (optional)
    
    collisionShakeTime = 0.5f;  // Shake for 0.5 seconds
    speed *= 0.5f;  // Reduce speed by half
    
    printf("Player collision!\n");
}

// =============================================================================
// VICTORY
// =============================================================================

void Player::SlowDownToStop() {
    slowingDown = true;
    printf("Player slowing down (victory)...\n");
}

// =============================================================================
// TODO: DANIEL - IMPLEMENT THESE FUNCTIONS
// =============================================================================

void Player::LoadCarModel() {
    // TODO: DANIEL
    // Load the car model using ModelLoader
    // 
    // if (carIndex == 0) {
    //     carModel = ModelLoader::LoadOBJ("models/car 1/blue car obj.obj");
    // } else if (carIndex == 1) {
    //     carModel = ModelLoader::LoadOBJ("models/car 2/audi_a7_55_tfsi.obj");
    // }
    //
    // if (!carModel) {
    //     printf("ERROR: Failed to load car model!\n");
    // }
    
    printf("TODO: DANIEL - Load car model (index: %d)\n", carIndex);
}

void Player::UpdatePhysics(float deltaTime) {
    // TODO: DANIEL
    // 
    // STEP 1: Handle acceleration/braking
    // - If keyForward: increase speed up to maxSpeed
    // - If keyBackward: decrease speed (brake or reverse)
    // - Apply friction to gradually slow down
    //
    // STEP 2: Handle nitro boost
    // - If nitroActive: multiply acceleration by nitroBoostMultiplier
    //
    // STEP 3: Handle steering
    // - If keyLeft or keyRight: change rotation
    // - If keyHandbrake: increase turn speed for sharp turns
    // - Only turn when moving (speed > 0)
    //
    // STEP 4: Update position
    // - Calculate velocityX and velocityZ based on speed and rotation
    // - Update posX and posZ
    //
    // STEP 5: Update body tilt
    // - If accelerating: tilt backward slightly
    // - If braking: tilt forward slightly
    //
    // Example pseudocode:
    // if (keyForward) {
    //     speed += acceleration * deltaTime;
    //     if (speed > maxSpeed) speed = maxSpeed;
    // }
    // if (keyBackward) {
    //     speed -= brakeForce * deltaTime;
    // }
    // speed -= friction * deltaTime;
    // if (speed < 0) speed = 0;
    //
    // if (speed > 0) {
    //     if (keyLeft) rotation += turnSpeed * deltaTime;
    //     if (keyRight) rotation -= turnSpeed * deltaTime;
    // }
    //
    // float radians = rotation * 3.14159f / 180.0f;
    // velocityX = sin(radians) * speed;
    // velocityZ = cos(radians) * speed;
    // posX += velocityX * deltaTime;
    // posZ -= velocityZ * deltaTime;
    
    printf("TODO: DANIEL - Update physics\n");
}

void Player::UpdateNitro(float deltaTime) {
    // TODO: DANIEL
    //
    // STEP 1: Handle nitro activation
    // if (keyNitro && nitroCharge > 0) {
    //     nitroActive = true;
    //     nitroCharge -= deltaTime * 0.5f;  // Consume nitro
    //     if (nitroCharge < 0) nitroCharge = 0;
    // } else {
    //     nitroActive = false;
    // }
    //
    // STEP 2: Recharge nitro (only when accelerating)
    // if (keyForward && nitroCharge < 1.0f) {
    //     nitroCharge += nitroRechargeRate * deltaTime;
    //     if (nitroCharge > 1.0f) nitroCharge = 1.0f;
    // }
    
    printf("TODO: DANIEL - Update nitro\n");
}

void Player::UpdateAnimations(float deltaTime) {
    // TODO: DANIEL
    //
    // STEP 1: Update wheel rotation based on speed
    // wheelRotation += speed * deltaTime * 50.0f;  // Arbitrary rotation speed
    // if (wheelRotation > 360.0f) wheelRotation -= 360.0f;
    //
    // STEP 2: Update body tilt (smooth interpolation)
    // Gradually move bodyTilt towards target value
    //
    // STEP 3: Update collision shake
    // if (collisionShakeTime > 0) {
    //     collisionShakeTime -= deltaTime;
    // }
    
    printf("TODO: DANIEL - Update animations\n");
}

void Player::RenderCar() {
    // TODO: DANIEL
    //
    // STEP 1: Save matrix state
    // glPushMatrix();
    //
    // STEP 2: Apply position translation
    // glTranslatef(posX, posY, posZ);
    //
    // STEP 3: Apply Y-axis rotation
    // glRotatef(rotation, 0, 1, 0);
    //
    // STEP 4: Apply body tilt
    // glRotatef(bodyTilt, 1, 0, 0);
    //
    // STEP 5: Apply collision shake (random small offset)
    // if (collisionShakeTime > 0) {
    //     float shakeX = (rand() % 100 - 50) / 1000.0f;
    //     float shakeY = (rand() % 100 - 50) / 1000.0f;
    //     glTranslatef(shakeX, shakeY, 0);
    // }
    //
    // STEP 6: Draw the car model
    // if (carModel) carModel->Draw();
    //
    // STEP 7: Restore matrix state
    // glPopMatrix();
    
    // Placeholder: Draw a simple box for the car
    glPushMatrix();
    glTranslatef(posX, posY + 1.0f, posZ);
    glRotatef(rotation, 0, 1, 0);
    glColor3f(0.2f, 0.4f, 0.8f);  // Blue
    glutSolidCube(2.0f);
    glPopMatrix();
    
    printf("TODO: DANIEL - Render car model\n");
}

void Player::RenderNitroEffect() {
    // TODO: DANIEL
    //
    // Render a visual effect when nitro is active
    // Examples:
    // - Trail particles behind the car
    // - Glowing orange/blue effect around car
    // - Speed lines
    //
    // Simple example: Render colored quads behind the car
    // glPushMatrix();
    // glTranslatef(posX, posY, posZ);
    // glRotatef(rotation, 0, 1, 0);
    // glTranslatef(0, 0.5f, 2.0f);  // Behind the car
    // glColor4f(1.0f, 0.5f, 0.0f, 0.5f);  // Orange, semi-transparent
    // glBegin(GL_QUADS);
    //     glVertex3f(-0.5f, 0, 0);
    //     glVertex3f(0.5f, 0, 0);
    //     glVertex3f(0.5f, 1.0f, 0);
    //     glVertex3f(-0.5f, 1.0f, 0);
    // glEnd();
    // glPopMatrix();
    
    printf("TODO: DANIEL - Render nitro effect\n");
}
