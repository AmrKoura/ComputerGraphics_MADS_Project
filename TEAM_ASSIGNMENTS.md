# TEAM TASK ASSIGNMENTS - Urban Drift

## ?? Quick Reference

### Amr (City Level)
**Files to work on:**
- `src/CityLevel.h`
- `src/CityLevel.cpp`

**Main tasks:**
1. Load all city models (roads, buildings, props)
2. Design city layout with roads
3. Place buildings, obstacles, and decorations
4. Place 10 tokens
5. Set up AI cars with paths
6. Implement traffic light animation
7. Handle city-level collisions
8. Find/create checkpoint gate model

**Models you have:**
- ? Streets (5 pieces)
- ? Building
- ? Street lamp
- ? Traffic light
- ? Tree
- ? Cone
- ? Barrier
- ? Coin token
- ? AI car (Nissan)
- ? Checkpoint gate (TODO: find this)

---

### Marwan (Airport Level)
**Files to work on:**
- `src/AirportLevel.h`
- `src/AirportLevel.cpp`

**Main tasks:**
1. Find/get airport models (runway, hangar, control tower, airplane, luggage cart, fuel tank, crate)
2. Load all airport models
3. Design runway layout
4. Place buildings and obstacles
5. Place 10 tokens
6. Set up luggage carts with paths
7. Implement runway light blinking animation
8. Implement rotating beacon on control tower
9. Handle airport-level collisions

**Models you need:**
- ? Runway/taxiway
- ? Hangar
- ? Control tower
- ? Airplane
- ? Luggage cart
- ? Fuel tank
- ? Cargo crate
- ? Cone (reuse from city)
- ? Barrier (reuse from city)
- ? Coin token (reuse from city)
- ? Checkpoint gate (reuse from city)

---

### Daniel (Player & Camera)
**Files to work on:**
- `src/Player.h`
- `src/Player.cpp`
- `src/Camera.h`
- `src/Camera.cpp`

**Main tasks - Player:**
1. Load car model (blue car = index 0)
2. Implement car physics (acceleration, braking, steering, friction)
3. Implement handbrake (sharp turns)
4. Implement nitro system (space bar, 20-sec recharge)
5. Car animations (wheel rotation, body tilt)
6. Collision response (shake effect)
7. Victory slowdown animation

**Main tasks - Camera:**
1. Implement first-person camera (driver's seat)
2. Implement third-person camera (chase cam)
3. Mouse look controls
4. Camera switching (keys 1 and 2)
5. Smooth camera transitions
6. Camera shake on collision

**Car model:**
- ? Blue car (`models/car 1/blue car obj.obj`)

---

### Salma (UI/HUD/Menus)
**Files to work on:**
- `src/HUD.h`
- `src/HUD.cpp`
- `src/Game.cpp` (timer and scoring functions)

**Main tasks:**
1. Main menu screen (title + "Continue" button)
2. Car selection screen (preview + "Play" button)
3. In-game HUD:
   - Level name
   - Score
   - Token counter
   - Timer (MM:SS format)
   - Nitro bar
4. Score screen (after each level)
5. Final results screen
6. Pause menu
7. Button click detection
8. Text rendering with GLUT fonts
9. Implement timer countdown
10. Implement scoring logic
11. Score animations

---

## ?? Shared Utilities (Everyone Can Use)

### ModelLoader
```cpp
#include "ModelLoader.h"
Model* model = ModelLoader::LoadOBJ("models/car 1/blue car obj.obj");
if (model) model->Draw();
```

### TextureLoader
```cpp
#include "TextureLoader.h"
GLuint tex = TextureLoader::LoadTexture("models/car 1/textures/paint.png");
```

### Collision
```cpp
#include "Collision.h"
bool hit = Collision::CheckSphereCollision2D(x1, z1, r1, x2, z2, r2);
```

---

## ?? Getting Started

### 1. Add Files to Visual Studio Project

1. Open `OpenGL3DTemplate.sln` in Visual Studio
2. In Solution Explorer, right-click "Source Files" ? Add ? Existing Item
3. Select ALL `.cpp` files from `src/` folder
4. Right-click "Header Files" ? Add ? Existing Item
5. Select ALL `.h` files from `src/` folder
6. Right-click `OpenGL3DTemplate.cpp` ? Remove (not Delete!)

### 2. Download Required Libraries

**stb_image.h:**
1. Go to: https://raw.githubusercontent.com/nothings/stb/master/stb_image.h
2. Save as `stb_image.h` in project root
3. No linking needed!

**irrKlang (Optional - for sound):**
1. Download from: https://www.ambiera.com/irrklang/downloads.html
2. Extract and copy files (see README.md for details)
3. Can skip for now and add later

### 3. Build and Run

1. Press Ctrl+Shift+B to build
2. Fix any errors (usually missing file paths)
3. Press F5 to run
4. You should see a basic scene

---

## ?? Development Tips

### For Amr & Marwan (Levels):

**Loading models:**
```cpp
void CityLevel::LoadModels() {
    roadStraight = ModelLoader::LoadOBJ("models/street/Road-2-Lane-Straight.obj");
    if (!roadStraight) {
        printf("ERROR: Failed to load road model!\n");
    }
    // Repeat for all models...
}
```

**Rendering models:**
```cpp
void CityLevel::RenderRoads() {
    glPushMatrix();
    glTranslatef(x, y, z);         // Position
    glRotatef(angle, 0, 1, 0);     // Rotation
    if (roadStraight) roadStraight->Draw();
    glPopMatrix();
}
```

**Collision detection:**
```cpp
void Game::CheckCityCollisions() {
    float playerX = player->GetX();
    float playerZ = player->GetZ();
    float playerRadius = player->GetRadius();
    
    // Check tokens
    for (Token* token : cityLevel->GetTokens()) {
        if (!token->collected) {
            if (Collision::CheckSphereCollision2D(
                playerX, playerZ, playerRadius,
                token->x, token->z, token->radius)) {
                token->collected = true;
                CollectToken();
            }
        }
    }
    
    // Check obstacles
    for (Obstacle* obs : cityLevel->GetObstacles()) {
        if (Collision::CheckSphereCollision2D(
            playerX, playerZ, playerRadius,
            obs->x, obs->z, obs->radius)) {
            player->OnCollision();
            AddScore(-50);  // Penalty
        }
    }
}
```

---

### For Daniel (Player & Camera):

**Physics update:**
```cpp
void Player::UpdatePhysics(float deltaTime) {
    // Acceleration
    if (keyForward) {
        speed += acceleration * deltaTime;
        if (speed > maxSpeed) speed = maxSpeed;
    }
    
    // Steering
    if (speed > 0.5f) {  // Only turn when moving
        if (keyLeft) rotation += turnSpeed * deltaTime;
        if (keyRight) rotation -= turnSpeed * deltaTime;
    }
    
    // Update position
    float radians = rotation * 3.14159f / 180.0f;
    velocityX = sin(radians) * speed;
    velocityZ = cos(radians) * speed;
    posX += velocityX * deltaTime;
    posZ -= velocityZ * deltaTime;
    
    // Friction
    speed *= 0.98f;  // Gradually slow down
}
```

**Camera follow:**
```cpp
void Camera::UpdateThirdPerson(float deltaTime) {
    float playerX = player->GetX();
    float playerZ = player->GetZ();
    float playerRot = player->GetRotation();
    
    float radians = playerRot * 3.14159f / 180.0f;
    
    // Target position behind player
    targetPosX = playerX - sin(radians) * tpDistance;
    targetPosZ = playerZ + cos(radians) * tpDistance;
    targetPosY = player->GetY() + tpHeight;
    
    // Smooth following
    posX += (targetPosX - posX) * 0.1f;
    posY += (targetPosY - posY) * 0.1f;
    posZ += (targetPosZ - posZ) * 0.1f;
    
    // Look at player
    lookX = playerX;
    lookY = player->GetY() + 1.0f;
    lookZ = playerZ;
}
```

---

### For Salma (HUD):

**Drawing text:**
```cpp
void HUD::DrawText(const char* text, float x, float y, void* font) {
    glColor3f(1.0f, 1.0f, 1.0f);  // White
    glRasterPos2f(x, y);
    for (int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(font, text[i]);
    }
}
```

**Drawing rectangles:**
```cpp
void HUD::DrawRect(float x, float y, float w, float h, float r, float g, float b, float a) {
    glEnable(GL_BLEND);
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
    glEnd();
    glDisable(GL_BLEND);
}
```

**Button click detection:**
```cpp
void Game::HandleMouse(int button, int state, int x, int y) {
    if (currentState == STATE_MAIN_MENU && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        // Continue button at center of screen
        float buttonX = windowWidth / 2 - 100;
        float buttonY = windowHeight / 2;
        float buttonWidth = 200;
        float buttonHeight = 50;
        
        if (hud->IsButtonClicked(x, y, buttonX, buttonY, buttonWidth, buttonHeight)) {
            ChangeState(STATE_CAR_SELECT);
        }
    }
}
```

---

## ?? Common Issues

**"Cannot open include file":**
- Make sure all `.h` files are in `src/` folder
- Check that `stb_image.h` is in project root

**"Unresolved external symbol":**
- Make sure all `.cpp` files are added to project
- Check that functions are implemented

**Model doesn't appear:**
- Check file path is correct
- Verify camera is positioned to see model
- Check model scale (might be too big/small)

**Textures don't load:**
- Verify texture files are in correct folders
- Check `.mtl` file references correct texture names

---

## ?? Need Help?

1. Check this document first
2. Check README.md for detailed setup instructions
3. Look at the TODO comments in your assigned files
4. Ask your teammates!
5. Search online for OpenGL/GLUT examples

---

**Good luck, team! Let's make an awesome game! ????**
