/*
 * LevelCommon.h
 * 
 * Shared structures used by both CityLevel and AirportLevel
 */

#ifndef LEVELCOMMON_H
#define LEVELCOMMON_H

// Forward declaration
class Model;

// =============================================================================
// TOKEN STRUCT - Collectible items in both levels
// =============================================================================

struct Token {
    float x, y, z;
    float rotation;     // Spinning animation
    bool collected;
    float radius;       // For collision detection
};

// =============================================================================
// OBSTACLE STRUCT - Static obstacles in both levels
// =============================================================================

struct Obstacle {
    float x, y, z;
    float rotation;
    float radius;       // For collision detection
    Model* model;
    int type;          // Different types of obstacles
};

#endif // LEVELCOMMON_H
