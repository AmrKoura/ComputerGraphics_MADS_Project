/*
 * ModelLoader.h
 * 
 * Simple OBJ file loader
 * Shared utility - can be used by all team members
 */

#ifndef MODELLOADER_H
#define MODELLOADER_H

#include <stdlib.h>  // Include BEFORE glut.h to avoid exit() redefinition
#include <glut.h>
#include <vector>
#include <string>

// =============================================================================
// MODEL CLASS
// =============================================================================

class Model {
public:
    Model();
    ~Model();
    
    // Draw the model
    void Draw();
    
    // Model data (public for simplicity)
    std::vector<float> vertices;   // x,y,z coordinates
    std::vector<float> normals;    // nx,ny,nz for lighting
    std::vector<float> texCoords;  // u,v for textures
    std::vector<unsigned int> indices;  // Face indices
    
    GLuint textureID;  // Texture (if loaded)
    bool hasTexture;
};

// =============================================================================
// MODEL LOADER CLASS
// =============================================================================

class ModelLoader {
public:
    /*
     * Load an OBJ file and return a Model object
     * Returns nullptr if loading fails
     * 
     * Usage:
     * Model* car = ModelLoader::LoadOBJ("models/car 1/blue car obj.obj");
     * if (car) {
     *     car->Draw();
     * }
     */
    static Model* LoadOBJ(const char* filename);
    
private:
    // Helper function to parse OBJ file
    static bool ParseOBJ(const char* filename, Model* model);
    
    // Helper function to load MTL file (material/texture)
    static bool LoadMTL(const char* filename, Model* model);
};

#endif // MODELLOADER_H
