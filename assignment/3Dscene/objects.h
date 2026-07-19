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
};

// 3D Object Vertices declarations
extern const std::vector<float> cubeVertices;
extern const std::vector<float> pyramidVertices;
extern const std::vector<float> groundPlane;

#endif // OBJECTS_H
