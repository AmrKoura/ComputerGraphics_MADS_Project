/*
 * Collision.h
 * 
 * Simple collision detection utilities
 * Shared by all team members
 */

#ifndef COLLISION_H
#define COLLISION_H

#include <math.h>

class Collision {
public:
    /*
     * Check collision between two spheres (simple bounding sphere test)
     * Returns true if spheres overlap
     * 
     * Usage:
     * bool hit = Collision::CheckSphereCollision(
     *     playerX, playerY, playerZ, playerRadius,
     *     obstacleX, obstacleY, obstacleZ, obstacleRadius
     * );
     */
    static bool CheckSphereCollision(
        float x1, float y1, float z1, float radius1,
        float x2, float y2, float z2, float radius2)
    {
        float dx = x2 - x1;
        float dy = y2 - y1;
        float dz = z2 - z1;
        float distanceSquared = dx*dx + dy*dy + dz*dz;
        float radiusSum = radius1 + radius2;
        return (distanceSquared < radiusSum * radiusSum);
    }
    
    /*
     * Check collision in 2D (ignore Y axis)
     * Useful for ground-based objects
     */
    static bool CheckSphereCollision2D(
        float x1, float z1, float radius1,
        float x2, float z2, float radius2)
    {
        float dx = x2 - x1;
        float dz = z2 - z1;
        float distanceSquared = dx*dx + dz*dz;
        float radiusSum = radius1 + radius2;
        return (distanceSquared < radiusSum * radiusSum);
    }
    
    /*
     * Calculate distance between two points
     */
    static float Distance(float x1, float y1, float z1, float x2, float y2, float z2) {
        float dx = x2 - x1;
        float dy = y2 - y1;
        float dz = z2 - z1;
        return sqrtf(dx*dx + dy*dy + dz*dz);
    }
    
    /*
     * Calculate 2D distance (ignore Y axis)
     */
    static float Distance2D(float x1, float z1, float x2, float z2) {
        float dx = x2 - x1;
        float dz = z2 - z1;
        return sqrtf(dx*dx + dz*dz);
    }
};

#endif // COLLISION_H
