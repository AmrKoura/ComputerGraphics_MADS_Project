/*
 * ModelLoader.cpp
 * 
 * Implementation of OBJ file loader
 * Shared utility
 */

#include "ModelLoader.h"
#include "TextureLoader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// =============================================================================
// MODEL CLASS IMPLEMENTATION
// =============================================================================

Model::Model()
    : textureID(0), hasTexture(false)
{
}

Model::~Model() {
    if (hasTexture && textureID != 0) {
        glDeleteTextures(1, &textureID);
    }
}

void Model::Draw() {
    // Enable texturing if model has texture
    if (hasTexture) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textureID);
    }
    
    // Draw model using vertices, normals, and texture coordinates
    glBegin(GL_TRIANGLES);
    for (size_t i = 0; i < indices.size(); i++) {
        unsigned int idx = indices[i];
        
        // Set normal (for lighting)
        if (idx * 3 + 2 < normals.size()) {
            glNormal3f(normals[idx * 3], normals[idx * 3 + 1], normals[idx * 3 + 2]);
        }
        
        // Set texture coordinate
        if (hasTexture && idx * 2 + 1 < texCoords.size()) {
            glTexCoord2f(texCoords[idx * 2], texCoords[idx * 2 + 1]);
        }
        
        // Set vertex position
        if (idx * 3 + 2 < vertices.size()) {
            glVertex3f(vertices[idx * 3], vertices[idx * 3 + 1], vertices[idx * 3 + 2]);
        }
    }
    glEnd();
    
    if (hasTexture) {
        glDisable(GL_TEXTURE_2D);
    }
}

// =============================================================================
// MODEL LOADER IMPLEMENTATION
// =============================================================================

Model* ModelLoader::LoadOBJ(const char* filename) {
    printf("Loading model: %s\n", filename);
    
    Model* model = new Model();
    
    if (!ParseOBJ(filename, model)) {
        printf("ERROR: Failed to load OBJ file: %s\n", filename);
        delete model;
        return nullptr;
    }
    
    printf("Model loaded successfully: %s\n", filename);
    printf("  Vertices: %zu, Indices: %zu\n", model->vertices.size() / 3, model->indices.size());
    
    return model;
}

bool ModelLoader::ParseOBJ(const char* filename, Model* model) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("ERROR: Cannot open file: %s\n", filename);
        return false;
    }
    
    std::vector<float> tempVertices;
    std::vector<float> tempNormals;
    std::vector<float> tempTexCoords;
    
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Vertex position (v x y z)
        if (strncmp(line, "v ", 2) == 0) {
            float x, y, z;
            sscanf(line, "v %f %f %f", &x, &y, &z);
            tempVertices.push_back(x);
            tempVertices.push_back(y);
            tempVertices.push_back(z);
        }
        // Vertex normal (vn nx ny nz)
        else if (strncmp(line, "vn ", 3) == 0) {
            float nx, ny, nz;
            sscanf(line, "vn %f %f %f", &nx, &ny, &nz);
            tempNormals.push_back(nx);
            tempNormals.push_back(ny);
            tempNormals.push_back(nz);
        }
        // Texture coordinate (vt u v)
        else if (strncmp(line, "vt ", 3) == 0) {
            float u, v;
            sscanf(line, "vt %f %f", &u, &v);
            tempTexCoords.push_back(u);
            tempTexCoords.push_back(v);
        }
        // Face (f v1/vt1/vn1 v2/vt2/vn2 v3/vt3/vn3)
        else if (strncmp(line, "f ", 2) == 0) {
            unsigned int v[3], vt[3], vn[3];
            int matches = sscanf(line, "f %u/%u/%u %u/%u/%u %u/%u/%u",
                &v[0], &vt[0], &vn[0],
                &v[1], &vt[1], &vn[1],
                &v[2], &vt[2], &vn[2]);
            
            if (matches == 9) {
                // OBJ indices start at 1, convert to 0-based
                for (int i = 0; i < 3; i++) {
                    model->indices.push_back(v[i] - 1);
                }
            }
            // Handle f v1 v2 v3 (no texture/normal)
            else if (sscanf(line, "f %u %u %u", &v[0], &v[1], &v[2]) == 3) {
                for (int i = 0; i < 3; i++) {
                    model->indices.push_back(v[i] - 1);
                }
            }
        }
        // Material library (mtllib filename.mtl)
        else if (strncmp(line, "mtllib ", 7) == 0) {
            char mtlFile[256];
            sscanf(line, "mtllib %s", mtlFile);
            
            // Build full path to MTL file
            char mtlPath[512];
            // Extract directory from OBJ filename
            const char* lastSlash = strrchr(filename, '/');
            if (!lastSlash) lastSlash = strrchr(filename, '\\');
            
            if (lastSlash) {
                size_t dirLen = lastSlash - filename + 1;
                strncpy(mtlPath, filename, dirLen);
                mtlPath[dirLen] = '\0';
                strcat(mtlPath, mtlFile);
            } else {
                strcpy(mtlPath, mtlFile);
            }
            
            LoadMTL(mtlPath, model);
        }
    }
    
    fclose(file);
    
    // Copy temp data to model
    model->vertices = tempVertices;
    model->normals = tempNormals;
    model->texCoords = tempTexCoords;
    
    return true;
}

bool ModelLoader::LoadMTL(const char* filename, Model* model) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("WARNING: Cannot open MTL file: %s\n", filename);
        return false;
    }
    
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Texture map (map_Kd filename.png)
        if (strncmp(line, "map_Kd ", 7) == 0) {
            char texFile[256];
            sscanf(line, "map_Kd %s", texFile);
            
            // Build full path to texture file
            char texPath[512];
            const char* lastSlash = strrchr(filename, '/');
            if (!lastSlash) lastSlash = strrchr(filename, '\\');
            
            if (lastSlash) {
                size_t dirLen = lastSlash - filename + 1;
                strncpy(texPath, filename, dirLen);
                texPath[dirLen] = '\0';
                
                // Check if texture is in textures/ subfolder
                char texPathWithSubfolder[512];
                strcpy(texPathWithSubfolder, texPath);
                strcat(texPathWithSubfolder, "textures/");
                strcat(texPathWithSubfolder, texFile);
                
                // Try loading from textures/ subfolder first
                model->textureID = TextureLoader::LoadTexture(texPathWithSubfolder);
                if (model->textureID == 0) {
                    // Try direct path
                    strcat(texPath, texFile);
                    model->textureID = TextureLoader::LoadTexture(texPath);
                }
            } else {
                model->textureID = TextureLoader::LoadTexture(texFile);
            }
            
            if (model->textureID != 0) {
                model->hasTexture = true;
                printf("  Texture loaded: %s\n", texFile);
            }
            
            break;  // Only load first texture for simplicity
        }
    }
    
    fclose(file);
    return true;
}
