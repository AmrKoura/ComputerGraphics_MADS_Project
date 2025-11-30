/*
 * TextureLoader.cpp
 * 
 * Implementation of texture loading
 * Uses stb_image.h (single-header library)
 */

#include "TextureLoader.h"
#include <stdio.h>

// Define STB_IMAGE_IMPLEMENTATION before including stb_image.h (only once in project)
#define STB_IMAGE_IMPLEMENTATION
#include "../stb_image.h"  // Download this file from: https://github.com/nothings/stb/blob/master/stb_image.h

GLuint TextureLoader::LoadTexture(const char* filename) {
    printf("Loading texture: %s\n", filename);
    
    // Load image using stb_image
    int width, height, channels;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 0);
    
    if (!data) {
        printf("ERROR: Failed to load texture: %s\n", filename);
        printf("  stb_image error: %s\n", stbi_failure_reason());
        return 0;
    }
    
    // Determine format (OpenGL 1.x compatible)
    GLenum format = GL_RGB;
    if (channels == 1) format = GL_LUMINANCE;  // Grayscale
    else if (channels == 2) format = GL_LUMINANCE_ALPHA;  // Grayscale + Alpha
    else if (channels == 3) format = GL_RGB;
    else if (channels == 4) format = GL_RGBA;
    
    // Generate OpenGL texture
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    // Upload texture data to GPU
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    
    // Generate mipmaps the old-fashioned way (OpenGL 1.x compatible)
    gluBuild2DMipmaps(GL_TEXTURE_2D, format, width, height, format, GL_UNSIGNED_BYTE, data);
    
    // Free image data
    stbi_image_free(data);
    
    printf("  Texture loaded successfully: %dx%d, %d channels\n", width, height, channels);
    
    return textureID;
}
