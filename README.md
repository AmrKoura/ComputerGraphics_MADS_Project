# Urban Drift: City & Runway - Setup Guide

## ?? Game Overview
Urban Drift is a 3D car driving and collection game where players navigate through city streets and airport runways, collecting tokens while avoiding obstacles.

**Team Members:**
- **Amr**: City Level + Models
- **Marwan**: Airport Level + Models  
- **Daniel**: Player Controller + Camera System
- **Salma**: UI/HUD + Scoring/Timer System

---

## ?? Project Structure

```
OpenGL3DTemplate/
??? src/                        # All source code files
?   ??? main.cpp               # Entry point
?   ??? Game.h / Game.cpp      # Game manager
?   ??? Player.h / Player.cpp  # Car controller (Daniel)
?   ??? Camera.h / Camera.cpp  # Camera system (Daniel)
?   ??? CityLevel.h / CityLevel.cpp      # City environment (Amr)
?   ??? AirportLevel.h / AirportLevel.cpp # Airport environment (Marwan)
?   ??? HUD.h / HUD.cpp        # UI/Score/Timer (Salma)
?   ??? ModelLoader.h / ModelLoader.cpp  # OBJ loader (Shared)
?   ??? TextureLoader.h / TextureLoader.cpp # Texture loader (Shared)
?   ??? Collision.h / Collision.cpp      # Collision detection (Shared)
?
??? models/                     # 3D model files (.obj)
?   ??? street/                # Road pieces
?   ??? car 1/                 # Player car (blue)
?   ??? car 2/                 # Alternative car (Audi)
?   ??? AI car/                # Traffic car (Nissan)
?   ??? building city/         # City building
?   ??? street lamp/           # Street lamp
?   ??? traffic light/         # Traffic light
?   ??? tree/                  # Tree
?   ??? cone/                  # Traffic cone
?   ??? road barrier/          # Barrier
?   ??? coin token/            # Collectible token
?
??? sounds/                     # Audio files (to be added)
?   ??? (sound effects and music here)
?
??? glut.h                      # GLUT header
??? glut32.lib                  # GLUT library
??? OpenGL3DTemplate.cpp        # Original template (can be deleted after migration)
```

---

## ?? Required Libraries

### 1. **GLUT** (Already Installed ?)
- You already have `glut.h` and `glut32.lib` in your project
- No additional setup needed

### 2. **stb_image.h** - Texture Loading (Single Header Library)

**What it does**: Loads image files (PNG, JPG, BMP) as textures

**Setup:**
1. Download `stb_image.h` from: https://github.com/nothings/stb/blob/master/stb_image.h
2. Place it in your project root: `C:\Users\amrok\Desktop\VS\OpenGL3DTemplate\stb_image.h`
3. Already integrated in `TextureLoader.cpp` - no linking needed!

**Alternative (if download doesn't work):**
- Create a file named `stb_image.h` in your project
- Copy the content from the GitHub link above
- Paste it into the file

### 3. **irrKlang** - Audio Library

**What it does**: Plays sound effects and music

**Setup:**
1. Download from: https://www.ambiera.com/irrklang/downloads.html
   - Get **irrKlang 1.6 for Windows (32-bit)** (free for non-commercial use)
   
2. Extract the ZIP file

3. Copy these files to your project:
   ```
   From irrKlang/bin/winx86-visualStudio/
   ??? irrKlang.dll        ? Copy to C:\Users\amrok\Desktop\VS\OpenGL3DTemplate\
   ??? irrKlang.lib        ? Copy to C:\Users\amrok\Desktop\VS\OpenGL3DTemplate\
   
   From irrKlang/include/
   ??? irrKlang.h          ? Copy to C:\Users\amrok\Desktop\VS\OpenGL3DTemplate\
   ```

4. **Add to Visual Studio Project:**
   - Right-click project ? Properties
   - Configuration Properties ? Linker ? Input
   - Additional Dependencies ? Add: `irrKlang.lib`

**Note**: If you want to skip audio for now, you can comment out audio code and add it later.

---

## ?? Game Configuration

### Current Settings (can be changed in Game.h):

```cpp
// Window
Window Size: 1920x1080 (responsive)

// Gameplay
City Level Time: 5 minutes (300 seconds)
Airport Level Time: 3 minutes (180 seconds)

// Tokens
Tokens in City: 10
Tokens in Airport: 10
Tokens needed to unlock car: 15 (out of 20 total)

// Controls
W/Up Arrow: Accelerate
S/Down Arrow: Brake/Reverse
A/Left Arrow: Steer Left
D/Right Arrow: Steer Right
Left Shift: Handbrake
Space: Nitro Boost
1: First-person camera
2: Third-person camera
Mouse: Look around (first-person) / Orbit (third-person)

// Nitro
Recharge time: 20 seconds (only while accelerating)
```

---

## ?? Build & Run Instructions

### First Time Setup:

1. **Open the solution**: `OpenGL3DTemplate.sln` in Visual Studio

2. **Add all source files to project**:
   - In Solution Explorer, right-click on "Source Files" filter
   - Add ? Existing Item
   - Navigate to `src/` folder
   - Select all `.cpp` files ? Add
   
3. **Add all header files**:
   - Right-click on "Header Files" filter
   - Add ? Existing Item
   - Navigate to `src/` folder
   - Select all `.h` files ? Add

4. **Remove old template** (optional):
   - Right-click `OpenGL3DTemplate.cpp` ? Remove (not Delete!)

5. **Set main.cpp as entry point**:
   - Make sure `src/main.cpp` has the `main()` function
   - Build ? Build Solution (Ctrl+Shift+B)

6. **Copy glut32.dll to output**:
   - Copy `glut32.dll` to `Debug/` folder (if not already there)

7. **Run**: Press F5 or Debug ? Start Debugging

### Build Errors?

- **"Cannot open include file 'stb_image.h'"**: Download stb_image.h
- **"Unresolved external symbol irrKlang"**: Add irrKlang.lib to linker input
- **"Missing glut32.dll"**: Copy to Debug/ folder
- **LNK2019 errors**: Make sure all .cpp files are added to project

---

## ?? Team Task Breakdown

### **Amr - City Level + Models**

**Files to work on:**
- `src/CityLevel.cpp` / `src/CityLevel.h`

**Tasks:**
1. Implement city environment rendering
2. Place street pieces to create road layout
3. Add buildings, lamps, traffic lights, trees
4. Position static obstacles (parked cars, barriers, cones)
5. Implement moving AI cars (simple path following)
6. Place 10 collectible tokens
7. Set up traffic light animation (color changing)
8. Add street lamp lighting
9. TODO: Find/create checkpoint gate model

**Models you have:**
- Streets: 5 road pieces (Corner, Driveway, Straight, T, X)
- Building city
- Street lamp
- Traffic light  
- Tree
- Cone
- Road barrier
- AI car (Nissan)
- Coin token

---

### **Marwan - Airport Level + Models**

**Files to work on:**
- `src/AirportLevel.cpp` / `src/AirportLevel.h`

**Tasks:**
1. TODO: Get airport models (runway, hangar, control tower, airplane, etc.)
2. Implement airport environment rendering
3. Create runway layout with markings
4. Add hangars, control tower, parked airplanes
5. Position static obstacles (crates, fuel tanks, cones)
6. Implement moving luggage carts (simple path following)
7. Place 10 collectible tokens (can reuse coin model)
8. Set up runway lights animation (blinking sequence)
9. Implement rotating beacon light on control tower
10. Reuse checkpoint gate from city level

**Models needed:**
- Runway/taxiway pieces
- Hangar building
- Control tower
- Airplane (parked)
- Luggage cart
- Fuel tank
- Cargo crates
- (Reuse: cone, barrier, coin token, checkpoint gate)

---

### **Daniel - Player Controller + Camera**

**Files to work on:**
- `src/Player.cpp` / `src/Player.h`
- `src/Camera.cpp` / `src/Camera.h`

**Tasks - Player Controller:**
1. Implement keyboard input handling (WASD/Arrows)
2. Implement car physics (acceleration, braking, steering)
3. Add handbrake functionality (sharp turns)
4. Add nitro boost system (space bar, 20-second recharge)
5. Implement car animations (wheel rotation, body tilt)
6. Add collision response (shake effect, score penalty)
7. Track car position and rotation for camera
8. Handle victory slowdown at checkpoint

**Tasks - Camera:**
1. Implement first-person camera (driver's seat view)
2. Implement third-person chase camera (behind car)
3. Add mouse look controls (first-person: free look, third-person: orbit)
4. Add camera switching (keys 1 and 2)
5. Smooth camera transitions between modes
6. Camera follows car position and rotation
7. Add slight camera shake on collision

**Car model:**
- Blue car (`models/car 1/blue car obj.obj`)

---

### **Salma - UI/HUD + Scoring/Timer**

**Files to work on:**
- `src/HUD.cpp` / `src/HUD.h`
- `src/Game.cpp` (scoring/timer logic)

**Tasks:**
1. Implement main menu screen (game title, "Continue" button)
2. Implement car selection screen (choose car, "Play" button)
3. Implement in-game HUD:
   - Current level name (City/Airport)
   - Collected tokens (X/10)
   - Current score
   - Remaining time (MM:SS)
   - Nitro bar (visual indicator)
4. Implement score screen:
   - Total score
   - Tokens collected
   - Time remaining
   - "Next Level" button (win)
   - "Play Again" button (lose/retry)
   - "Retry" button (level 2 only)
5. Implement final results screen:
   - Total score
   - Summary of both levels
   - Show unlocked cars (if 15+ tokens collected)
6. Add button click detection (mouse input)
7. Add text rendering (GLUT bitmap fonts)
8. Add score animation on token collection
9. Implement timer countdown system
10. Handle game state transitions

**UI Elements:**
- Use GLUT text rendering: `glutBitmapCharacter()`
- Simple colored rectangles for buttons
- Screen flash effects (red on collision, gold on token)

---

## ?? Shared Utilities (Everyone Can Use)

### **ModelLoader** (Already Implemented)
```cpp
// Load a 3D model
Model* model = ModelLoader::LoadOBJ("models/car 1/blue car obj.obj");
model->Draw();
```

### **TextureLoader** (Already Implemented)
```cpp
// Load a texture
GLuint textureID = TextureLoader::LoadTexture("models/car 1/textures/car_paint.png");
```

### **Collision** (Basic Implementation)
```cpp
// Check collision between two objects
bool hit = Collision::CheckSphereCollision(pos1, radius1, pos2, radius2);
```

---

## ?? Coordinate System & Scale

**OpenGL Coordinate System:**
- X-axis: Right (+) / Left (-)
- Y-axis: Up (+) / Down (-)
- Z-axis: Out of screen (+) / Into screen (-)

**Recommended Scale:**
- 1 unit = 1 meter in game world
- Roads: ~4 units wide
- Car: ~2 units long
- Buildings: 10-20 units tall
- Tokens: 0.5 units radius

**Example City Layout:**
- Place roads in a grid pattern
- Space tokens 10-15 units apart
- Buildings along road edges

---

## ?? Common Issues & Solutions

### **Model doesn't appear**
- Check file path is correct
- Verify model is loaded successfully (check console output)
- Make sure camera is positioned to see the model
- Check model scale (might be too big/small)

### **Textures are black/white**
- Verify texture file exists in textures/ folder
- Check .mtl file references correct texture filename
- Enable texturing: `glEnable(GL_TEXTURE_2D);`

### **Game is too slow**
- Reduce number of models rendered
- Use simpler models (lower polygon count)
- Optimize collision detection (check less frequently)

### **Controls not working**
- Check keyboard callback is registered: `glutKeyboardFunc()`
- Verify key codes match your implementation
- Test with simple printf/console output

---

## ?? Useful Resources

**OpenGL/GLUT Reference:**
- GLUT Functions: https://www.opengl.org/resources/libraries/glut/spec3/spec3.html
- OpenGL 2.0 Reference: https://www.khronos.org/registry/OpenGL-Refpages/gl2.1/

**Learning:**
- GLUT Tutorial: http://www.lighthouse3d.com/tutorials/glut-tutorial/
- OpenGL Lighting: http://www.glprogramming.com/red/chapter05.html

**Debugging:**
- Use `printf()` or `std::cout` liberally to debug
- Check OpenGL errors: `glGetError()`
- Visual Studio debugger: Set breakpoints in your code

---

## ?? Development Milestones

### Milestone 1: Basic Setup (Week 1)
- [ ] Project builds successfully
- [ ] Libraries integrated (stb_image, irrKlang optional)
- [ ] Basic model loading works
- [ ] Simple test scene renders

### Milestone 2: Core Gameplay (Week 2)
- [ ] Player car moves with keyboard
- [ ] Camera follows car (both modes)
- [ ] City level basic layout
- [ ] Tokens spawn and can be collected
- [ ] Basic HUD displays

### Milestone 3: Full Features (Week 3)
- [ ] Both levels complete
- [ ] All animations working
- [ ] Collision detection
- [ ] Scoring and timer
- [ ] Menu screens
- [ ] Win/lose conditions

### Milestone 4: Polish (Week 4)
- [ ] Lighting and effects
- [ ] Sound effects (optional)
- [ ] Bug fixes
- [ ] Performance optimization
- [ ] Final testing

---

## ?? Collaboration Tips

1. **Commit often**: Save your work frequently
2. **Test your part**: Make sure your code works before integrating
3. **Comment your code**: Help teammates understand your implementation
4. **Ask for help**: Don't hesitate to ask team members
5. **Stay organized**: Keep files in correct folders

---

## ?? Support

If you encounter issues:
1. Check this README first
2. Search online (StackOverflow, OpenGL forums)
3. Ask your teammates
4. Review the TODO comments in source files

---

**Good luck, team! Let's make this game awesome! ??????**
