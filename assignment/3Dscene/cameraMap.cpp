#include "cameraMap.h"
#include <GLUT/glut.h>

// ============================================================
// DEFINE THE GLOBAL CAMERA STATE
// ============================================================
glm::vec3 cameraPos   = glm::vec3(0.0f, 1.0f,  3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp    = glm::vec3(0.0f, 1.0f,  0.0f);

bool cameraMovementEnabled = false;
const float cameraSpeed = 0.5f;
bool isSceneRotating = false;
float sceneRotationAngle = 0.0f;

// ============================================================
// STANDARD KEYBOARD HANDLER (For 'T', '+', and '-')
// ============================================================
void handleKeyboard(unsigned char key, int x, int y) {
    if (key == 't' || key == 'T') {
        cameraMovementEnabled = !cameraMovementEnabled;
    }

    if (key == 'r' || key == 'R') {
        sceneRotationAngle += 3.0f; // Turn 3 degrees per tick
        if (sceneRotationAngle >= 360.0f) {
            sceneRotationAngle -= 360.0f;
        }
    }

    if (cameraMovementEnabled) {
        if (key == '+') {
            // Move forward (Zoom In)
            cameraPos += cameraSpeed * cameraFront;
        }
        if (key == '-') {
            // Move backward (Zoom Out)
            cameraPos -= cameraSpeed * cameraFront;
        }
    }
}

// ============================================================
// SPECIAL KEY HANDLER (For Arrow Keys)
// ============================================================
void handleSpecialKeys(int key, int x, int y) {
    if (!cameraMovementEnabled) return;

    // Cross product gets the vector pointing directly to the right
    glm::vec3 cameraRight = glm::normalize(glm::cross(cameraFront, cameraUp));

    switch (key) {
        case GLUT_KEY_UP:
            // Fly straight up (Y-axis)
            cameraPos += cameraSpeed * cameraUp;
            break;
        case GLUT_KEY_DOWN:
            // Fly straight down (Y-axis)
            cameraPos -= cameraSpeed * cameraUp;
            break;
        case GLUT_KEY_LEFT:
            // Strafe left
            cameraPos -= cameraSpeed * cameraRight;
            break;
        case GLUT_KEY_RIGHT:
            // Strafe right
            cameraPos += cameraSpeed * cameraRight;
            break;
    }
}