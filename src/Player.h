/*
 * Player.h
 * 
 * Player car controller - Handles car physics, input, and rendering
 * 
 * ASSIGNED TO: DANIEL
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <stdlib.h>  // Include BEFORE glut.h to avoid exit() redefinition
#include <glut.h>

// Forward declarations
class Model;

// =============================================================================
// PLAYER CLASS
// =============================================================================

class Player {
public:
    // Constructor & Destructor
    Player(int carModelIndex);
    ~Player();
    
    // Main update function
    void Update(float deltaTime);
    
    // Render the player car
    void Render();
    
    // Input handling
    void HandleKeyboard(unsigned char key, bool isPressed);
    void HandleSpecialKey(int key, bool isPressed);
    
    // Position and orientation
    void SetPosition(float x, float y, float z);
    void GetPosition(float& x, float& y, float& z) const;
    float GetX() const { return posX; }
    float GetY() const { return posY; }
    float GetZ() const { return posZ; }
    
    float GetRotation() const { return rotation; }
    
    // Velocity for camera movement
    float GetVelocityX() const { return velocityX; }
    float GetVelocityZ() const { return velocityZ; }
    
    // Collision
    float GetRadius() const { return collisionRadius; }
    void OnCollision();  // Called when player hits obstacle
    
    // Victory slowdown
    void SlowDownToStop();  // Called when reaching checkpoint
    bool IsStopped() const { return speed < 0.1f; }
    
    // Nitro system
    bool IsNitroActive() const { return nitroActive; }
    float GetNitroCharge() const { return nitroCharge; }
    
private:
    // Car model
    Model* carModel;
    int carIndex;
    
    // Position and orientation
    float posX, posY, posZ;
    float rotation;  // Y-axis rotation in degrees
    float wheelRotation;  // For wheel animation
    float bodyTilt;  // For body tilt animation
    
    // Physics
    float speed;
    float acceleration;
    float maxSpeed;
    float brakeForce;
    float turnSpeed;
    float friction;
    
    float velocityX;
    float velocityZ;
    
    // Collision
    float collisionRadius;
    float collisionShakeTime;
    
    // Nitro system
    bool nitroActive;
    float nitroCharge;  // 0.0 to 1.0
    float nitroRechargeRate;
    float nitroBoostMultiplier;
    
    // Input state
    bool keyForward;
    bool keyBackward;
    bool keyLeft;
    bool keyRight;
    bool keyHandbrake;
    bool keyNitro;
    
    // Victory state
    bool slowingDown;
    
    // =============================================================================
    // TODO: DANIEL - IMPLEMENT THESE FUNCTIONS
    // =============================================================================
    
    /*
     * TODO: DANIEL
     * Load the car model based on carIndex
     * 0 = Blue car (models/car 1/blue car obj.obj)
     * 1 = Audi (models/car 2/audi_a7_55_tfsi.obj) - if unlocked
     * 
     * Use ModelLoader::LoadOBJ() to load the model
     */
    void LoadCarModel();
    
    /*
     * TODO: DANIEL
     * Update car physics based on input and deltaTime
     * Should handle:
     * - Acceleration/braking
     * - Steering (rotation)
     * - Friction/deceleration
     * - Update position based on velocity
     * - Update wheel rotation animation
     * - Update body tilt animation
     * - Handle handbrake (sharp turning)
     */
    void UpdatePhysics(float deltaTime);
    
    /*
     * TODO: DANIEL
     * Update nitro system
     * - If nitro key pressed and charge > 0: boost speed, decrease charge
     * - If accelerating and charge < 1: recharge nitro
     * - Only recharge when keyForward is pressed (accelerating)
     */
    void UpdateNitro(float deltaTime);
    
    /*
     * TODO: DANIEL
     * Update animations (wheel rotation, body tilt, collision shake)
     */
    void UpdateAnimations(float deltaTime);
    
    /*
     * TODO: DANIEL
     * Render the car model with proper transformations
     * Should apply:
     * - Position translation
     * - Y-axis rotation
     * - Body tilt (forward/backward lean)
     * - Collision shake effect (if collisionShakeTime > 0)
     * 
     * Don't forget to render the car model: carModel->Draw()
     */
    void RenderCar();
    
    /*
     * TODO: DANIEL
     * Render nitro visual effect when active
     * Could be:
     * - Trail particles behind car
     * - Glowing effect
     * - Simple colored quads for speed lines
     */
    void RenderNitroEffect();
};

#endif // PLAYER_H
