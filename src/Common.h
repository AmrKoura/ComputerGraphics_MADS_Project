/*
 * Common.h
 * 
 * Common includes and definitions for the entire project
 * Include this file in all .cpp files BEFORE any other includes
 */

#ifndef COMMON_H
#define COMMON_H

// Include standard library headers BEFORE glut.h to avoid redefinition errors
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Now include glut.h (which will use the exit() from stdlib.h)
#include <glut.h>

#endif // COMMON_H
