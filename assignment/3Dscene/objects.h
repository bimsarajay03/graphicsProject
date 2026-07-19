#ifndef OBJECTS_H
#define OBJECTS_H

#include <vector>
#include <glm/glm.hpp>
#include "mesh.h"

// Struct representing an entity in our 3D scene
struct SceneEntity {
    const Mesh* mesh;
    glm::vec3 position;
    glm::vec3 rotationAxis;
    float rotationAngle;
    glm::vec3 scale;
    GLuint textureID;
    bool enableColor;
};

// 3D Object Vertices declarations
extern const std::vector<float> cubeVertices;
extern const std::vector<float> pyramidVertices;
extern const std::vector<float> groundPlane;
extern const std::vector<float> roadPlane;


std::vector<float> generateCylinder(float radius, float height, int sectors);
std::vector<float> generateCone(float radius, float height, int sectors);

#endif // OBJECTS_H
