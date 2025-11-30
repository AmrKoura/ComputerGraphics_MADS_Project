# QUICK START GUIDE

## ? What's Been Created

All starter code files have been created in your project!

### ?? File Structure:
```
C:\Users\amrok\Desktop\VS\OpenGL3DTemplate\
??? src/                          ? Created
?   ??? main.cpp                 ? Entry point
?   ??? Game.h / Game.cpp        ? Game manager
?   ??? Player.h / Player.cpp    ? Daniel
?   ??? Camera.h / Camera.cpp    ? Daniel
?   ??? CityLevel.h / CityLevel.cpp      ? Amr
?   ??? AirportLevel.h / AirportLevel.cpp ? Marwan
?   ??? HUD.h / HUD.cpp          ? Salma
?   ??? ModelLoader.h / ModelLoader.cpp  ? Shared
?   ??? TextureLoader.h / TextureLoader.cpp ? Shared
?   ??? Collision.h              ? Shared (header only)
?
??? models/                       ? Created with your models
?   ??? street/                  ? 5 road pieces + textures
?   ??? car 1/                   ? Blue car + textures
?   ??? car 2/                   ? Audi + textures
?   ??? AI car/                  ? Nissan
?   ??? building city/           ? Building + textures
?   ??? street lamp/             ? Lamp + textures
?   ??? traffic light/           ? Traffic light + textures
?   ??? tree/                    ? Tree + textures
?   ??? cone/                    ? Cone + textures
?   ??? road barrier/            ? Barrier + textures
?   ??? coin token/              ? Gold coin + textures
?
??? sounds/                       ? Created (empty - add later)
??? README.md                     ? Full documentation
??? TEAM_ASSIGNMENTS.md           ? Quick reference for team
??? glut.h                        ? Already had
??? glut32.lib                    ? Already had
??? OpenGL3DTemplate.cpp          ? Original (can remove after testing)
```

---

## ?? NEXT STEPS (Do These NOW)

### Step 1: Add Files to Visual Studio (5 minutes)

1. Open `OpenGL3DTemplate.sln` in Visual Studio
2. In Solution Explorer:
   - Right-click "Source Files" ? Add ? Existing Item
   - Navigate to `src/` folder
   - Select ALL `.cpp` files (hold Ctrl + click each):
     - main.cpp
     - Game.cpp
     - Player.cpp
     - Camera.cpp
     - CityLevel.cpp
     - AirportLevel.cpp
     - HUD.cpp
     - ModelLoader.cpp
     - TextureLoader.cpp
   - Click "Add"
   
3. Right-click "Header Files" ? Add ? Existing Item
   - Navigate to `src/` folder
   - Select ALL `.h` files:
     - Game.h
     - Player.h
     - Camera.h
     - CityLevel.h
     - AirportLevel.h
     - HUD.h
     - ModelLoader.h
     - TextureLoader.h
     - Collision.h
   - Click "Add"

4. Right-click `OpenGL3DTemplate.cpp` ? Remove (NOT Delete!)

---

### Step 2: Download stb_image.h (3 minutes)

**Option A: Manual Download**
1. Go to: https://raw.githubusercontent.com/nothings/stb/master/stb_image.h
2. Right-click ? Save As
3. Save to: `C:\Users\amrok\Desktop\VS\OpenGL3DTemplate\stb_image.h`

**Option B: Copy from Web**
1. Open the URL above in browser
2. Ctrl+A to select all
3. Ctrl+C to copy
4. In Visual Studio: Right-click project ? Add ? New Item ? Header File (.h)
5. Name it `stb_image.h`
6. Ctrl+V to paste
7. Save

---

### Step 3: Try Building (2 minutes)

1. Press **Ctrl+Shift+B** to build
2. You'll get ONE expected error in `TextureLoader.cpp` line 10:
   ```
   Cannot open include file: 'stb_image.h'
   ```
3. This is normal! It means you need to download stb_image.h (Step 2)

**After adding stb_image.h**, rebuild:
- Press Ctrl+Shift+B again
- Should compile successfully!
- If you get errors, check TEAM_ASSIGNMENTS.md "Common Issues" section

---

### Step 4: Test Run (1 minute)

1. Press **F5** to run
2. You should see:
   - A window titled "Urban Drift: City & Runway"
   - A simple gray ground plane (placeholder)
   - Console output with TODO messages
3. Press ESC to exit

**If it works: Congrats! You're ready to start coding! ??**

---

## ?? Team: What to Do Next

### Amr (You):
1. Open `src/CityLevel.cpp`
2. Find the first TODO comment with your name
3. Start implementing `LoadModels()` function
4. Load your street models first
5. Test by running the game

**First task:**
```cpp
void CityLevel::LoadModels() {
    roadStraight = ModelLoader::LoadOBJ("models/street/Road-2-Lane-Straight.obj");
    if (roadStraight) {
        printf("Road loaded successfully!\n");
    }
    // Continue with other models...
}
```

### Marwan:
1. Focus on getting airport models first
2. Once Amr gets city working, you can copy his pattern
3. Open `src/AirportLevel.cpp` when ready

### Daniel:
1. Open `src/Player.cpp`
2. Start with `UpdatePhysics()` function
3. Get basic car movement working first
4. Then do `Camera.cpp`

### Salma:
1. Open `src/HUD.cpp`
2. Start with `DrawText()` helper function
3. Then implement `RenderMainMenu()`
4. Text rendering is key - get that working first

---

## ?? Documentation

- **README.md** - Full detailed documentation, library setup
- **TEAM_ASSIGNMENTS.md** - Quick reference for each person
- **This file** - Quick start guide

---

## ?? Important Notes

1. **Don't worry about warnings** - Some warnings are normal
2. **Audio can wait** - Focus on gameplay first, add irrKlang later
3. **Start simple** - Get basic functionality working before adding fancy features
4. **Test often** - Build and run frequently to catch errors early
5. **Help each other** - Share code and solutions

---

## ?? If Something Goes Wrong

**Build fails:**
- Check all `.cpp` files are added to project
- Check `stb_image.h` is in project root
- Read error messages carefully

**Game crashes:**
- Check for null pointers before using
- Make sure models loaded successfully
- Use printf() to debug

**Models don't appear:**
- Check file paths are correct
- Verify models loaded (check console output)
- Check camera position

---

## ? Success Checklist

- [ ] All source files added to Visual Studio project
- [ ] stb_image.h downloaded and in project root
- [ ] Project builds without errors
- [ ] Game runs and shows window
- [ ] Console shows TODO messages
- [ ] Each team member knows their files
- [ ] Each team member has read their section in TEAM_ASSIGNMENTS.md

---

## ?? Milestone Goals

**Week 1:**
- ? Starter code created
- [ ] Project builds successfully
- [ ] Basic model loading works
- [ ] Car moves with keyboard
- [ ] Camera follows car
- [ ] Simple HUD displays text

**Week 2:**
- [ ] City level layout complete
- [ ] Tokens can be collected
- [ ] Basic collision detection
- [ ] Menu screens functional

**Week 3:**
- [ ] Airport level complete
- [ ] All animations working
- [ ] Scoring and timer working
- [ ] Both levels playable

**Week 4:**
- [ ] Polish and bug fixes
- [ ] Sound effects (optional)
- [ ] Final testing
- [ ] Presentation ready

---

**You're all set! Start coding! ??**

Any questions? Check the README.md or TEAM_ASSIGNMENTS.md!
