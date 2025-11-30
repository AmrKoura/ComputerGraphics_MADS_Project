/*
 * TextureLoader.h
 * 
 * Texture loading utility using stb_image.h
 * Shared utility
 */

#ifndef TEXTURELOADER_H
#define TEXTURELOADER_H

#include <stdlib.h>  // Include BEFORE glut.h to avoid exit() redefinition
#include <glut.h>

class TextureLoader {
public:
    /*
     * Load a texture from an image file
     * Supports: PNG, JPG, BMP, TGA, GIF
     * Returns OpenGL texture ID (0 if failed)
     * 
     * Usage:
     * GLuint textureID = TextureLoader::LoadTexture("models/car 1/textures/paint.png");
     * glBindTexture(GL_TEXTURE_2D, textureID);
     */
    static GLuint LoadTexture(const char* filename);
};

#endif // TEXTURELOADER_H
