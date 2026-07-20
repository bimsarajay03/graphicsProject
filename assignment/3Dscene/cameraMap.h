#ifndef CAMERAMAP_H
#define CAMERAMAP_H

#include <glm/glm.hpp>

// The physical location of the camera in the world
extern glm::vec3 cameraPos;

// The direction the camera is currently pointing
extern glm::vec3 cameraFront;

// The universal "Up" direction
extern glm::vec3 cameraUp;

// Global toggle for movement mode
extern bool cameraMovementEnabled;

//scene rotation
extern bool isSceneRotating;
extern float sceneRotationAngle;

// Function declarations for input handlers
void handleKeyboard(unsigned char key, int x, int y);
void handleSpecialKeys(int key, int x, int y);

#endif // CAMERAMAP_H