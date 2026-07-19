#include "objects.h"
#include <cmath>


const std::vector<float> cubeVertices = {
    // FRONT
    -0.5f, -0.5f,  0.5f,  1.0f, 0.2f, 0.2f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.2f, 0.2f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.2f, 0.2f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.2f, 0.2f,  1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 0.2f, 0.2f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  1.0f, 0.2f, 0.2f,  0.0f, 0.0f,
    // BACK
    -0.5f, -0.5f, -0.5f,  0.2f, 0.2f, 1.0f,  0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.2f, 0.2f, 1.0f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.2f, 0.2f, 1.0f,  1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  0.2f, 0.2f, 1.0f,  1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0.2f, 0.2f, 1.0f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.2f, 0.2f, 1.0f,  0.0f, 0.0f,
    // LEFT
    -0.5f,  0.5f,  0.5f,  0.2f, 1.0f, 0.2f,  1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.2f, 1.0f, 0.2f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.2f, 1.0f, 0.2f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.2f, 1.0f, 0.2f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.2f, 1.0f, 0.2f,  0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.2f, 1.0f, 0.2f,  1.0f, 0.0f,
    // RIGHT
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.2f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.2f,  1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.2f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.2f,  0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 1.0f, 0.2f,  0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.2f,  1.0f, 0.0f,
    // TOP
    -0.5f,  0.5f, -0.5f,  0.2f, 1.0f, 1.0f,  0.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  0.2f, 1.0f, 1.0f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.2f, 1.0f, 1.0f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.2f, 1.0f, 1.0f,  1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.2f, 1.0f, 1.0f,  0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.2f, 1.0f, 1.0f,  0.0f, 1.0f,
    // BOTTOM
    -0.5f, -0.5f, -0.5f,  1.0f, 0.2f, 1.0f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.2f, 1.0f,  1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.2f, 1.0f,  1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.2f, 1.0f,  1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  1.0f, 0.2f, 1.0f,  0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  1.0f, 0.2f, 1.0f,  0.0f, 1.0f
};

const std::vector<float> pyramidVertices = {
    // FRONT
    -0.5f, -0.5f,  0.5f,  1.0f, 0.5f, 0.0f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.5f, 0.0f,  1.0f, 0.0f,
     0.0f,  0.5f,  0.0f,  1.0f, 0.5f, 0.0f,  0.5f, 1.0f,
    // RIGHT
     0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 1.0f,  0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,  1.0f, 0.0f,
     0.0f,  0.5f,  0.0f,  0.0f, 1.0f, 1.0f,  0.5f, 1.0f,
    // BACK
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f,  1.0f, 0.0f,
     0.0f,  0.5f,  0.0f,  1.0f, 0.0f, 1.0f,  0.5f, 1.0f,
    // LEFT
    -0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 1.0f,  0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  1.0f, 1.0f, 1.0f,  1.0f, 0.0f,
     0.0f,  0.5f,  0.0f,  1.0f, 1.0f, 1.0f,  0.5f, 1.0f
};

const std::vector<float> groundPlane = {
    1.5f, 0.0f, 1.5f,   0.0f, 1.0f, 0.0f,  1.0f, 1.0f,
    1.5f, 0.0f, -1.5f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
    -1.5f, 0.0f, 1.5f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f,

    -1.5f, 0.0f, -1.5f, 0.0f, 1.0f, 0.0f,  0.0f, 0.0f,
    1.5f, 0.0f, -1.5f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
    -1.5f, 0.0f, 1.5f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f
};

const std::vector<float> roadPlane = {
    1.5f, 0.0f, 1.5f,  0.5f, 0.5f, 0.5f,  1.0f, 1.0f,
    1.5f, 0.0f, -1.5f, 0.5f, 0.5f, 0.5f,  1.0f, 0.0f,
    -1.5f, 0.0f, 1.5f, 0.5f, 0.5f, 0.5f,  0.0f, 1.0f,

    -1.5f, 0.0f, -1.5f, 0.5f, 0.5f, 0.5f,  0.0f, 0.0f,
    1.5f, 0.0f, -1.5f,  0.5f, 0.5f, 0.5f,  1.0f, 0.0f,
    -1.5f, 0.0f, 1.5f,  0.5f, 0.5f, 0.5f,  0.0f, 1.0f
};

std::vector<float> generateCylinder(float radius, float height, int sectors) {
    std::vector<float> vertices;
    const float PI = 3.14159265359f;
    
    // Side vertices
    for (int i = 0; i < sectors; ++i) {
        float angle1 = (2.0f * PI * i) / sectors;
        float angle2 = (2.0f * PI * (i + 1)) / sectors;
        
        float cos1 = std::cos(angle1);
        float sin1 = std::sin(angle1);
        float cos2 = std::cos(angle2);
        float sin2 = std::sin(angle2);
        
        float u1 = (float)i / sectors;
        float u2 = (float)(i + 1) / sectors;
        
        // Triangle 1: Bottom 1, Bottom 2, Top 2
        vertices.insert(vertices.end(), { radius * cos1, -height / 2.0f, radius * sin1,  1.0f, 1.0f, 1.0f,  u1, 0.0f });
        vertices.insert(vertices.end(), { radius * cos2, -height / 2.0f, radius * sin2,  1.0f, 1.0f, 1.0f,  u2, 0.0f });
        vertices.insert(vertices.end(), { radius * cos2,  height / 2.0f, radius * sin2,  1.0f, 1.0f, 1.0f,  u2, 1.0f });
        
        // Triangle 2: Bottom 1, Top 2, Top 1
        vertices.insert(vertices.end(), { radius * cos1, -height / 2.0f, radius * sin1,  1.0f, 1.0f, 1.0f,  u1, 0.0f });
        vertices.insert(vertices.end(), { radius * cos2,  height / 2.0f, radius * sin2,  1.0f, 1.0f, 1.0f,  u2, 1.0f });
        vertices.insert(vertices.end(), { radius * cos1,  height / 2.0f, radius * sin1,  1.0f, 1.0f, 1.0f,  u1, 1.0f });
    }
    
    // Top cap
    for (int i = 0; i < sectors; ++i) {
        float angle1 = (2.0f * PI * i) / sectors;
        float angle2 = (2.0f * PI * (i + 1)) / sectors;
        
        float cos1 = std::cos(angle1);
        float sin1 = std::sin(angle1);
        float cos2 = std::cos(angle2);
        float sin2 = std::sin(angle2);
        
        vertices.insert(vertices.end(), { 0.0f, height / 2.0f, 0.0f,  1.0f, 1.0f, 1.0f,  0.5f, 0.5f });
        vertices.insert(vertices.end(), { radius * cos1, height / 2.0f, radius * sin1,  1.0f, 1.0f, 1.0f,  0.5f + 0.5f * cos1, 0.5f + 0.5f * sin1 });
        vertices.insert(vertices.end(), { radius * cos2, height / 2.0f, radius * sin2,  1.0f, 1.0f, 1.0f,  0.5f + 0.5f * cos2, 0.5f + 0.5f * sin2 });
    }
    
    // Bottom cap
    for (int i = 0; i < sectors; ++i) {
        float angle1 = (2.0f * PI * i) / sectors;
        float angle2 = (2.0f * PI * (i + 1)) / sectors;
        
        float cos1 = std::cos(angle1);
        float sin1 = std::sin(angle1);
        float cos2 = std::cos(angle2);
        float sin2 = std::sin(angle2);
        
        vertices.insert(vertices.end(), { 0.0f, -height / 2.0f, 0.0f,  1.0f, 1.0f, 1.0f,  0.5f, 0.5f });
        vertices.insert(vertices.end(), { radius * cos2, -height / 2.0f, radius * sin2,  1.0f, 1.0f, 1.0f,  0.5f + 0.5f * cos2, 0.5f + 0.5f * sin2 });
        vertices.insert(vertices.end(), { radius * cos1, -height / 2.0f, radius * sin1,  1.0f, 1.0f, 1.0f,  0.5f + 0.5f * cos1, 0.5f + 0.5f * sin1 });
    }
    
    return vertices;
}

std::vector<float> generateCone(float radius, float height, int sectors) {
    std::vector<float> vertices;
    const float PI = 3.14159265359f;
    
    // Side vertices
    for (int i = 0; i < sectors; ++i) {
        float angle1 = (2.0f * PI * i) / sectors;
        float angle2 = (2.0f * PI * (i + 1)) / sectors;
        
        float cos1 = std::cos(angle1);
        float sin1 = std::sin(angle1);
        float cos2 = std::cos(angle2);
        float sin2 = std::sin(angle2);
        
        float u1 = (float)i / sectors;
        float u2 = (float)(i + 1) / sectors;
        
        vertices.insert(vertices.end(), { radius * cos1, -height / 2.0f, radius * sin1,  1.0f, 1.0f, 1.0f,  u1, 0.0f });
        vertices.insert(vertices.end(), { radius * cos2, -height / 2.0f, radius * sin2,  1.0f, 1.0f, 1.0f,  u2, 0.0f });
        vertices.insert(vertices.end(), { 0.0f,  height / 2.0f, 0.0f,  1.0f, 1.0f, 1.0f,  (u1 + u2) / 2.0f, 1.0f });
    }
    
    // Bottom cap
    for (int i = 0; i < sectors; ++i) {
        float angle1 = (2.0f * PI * i) / sectors;
        float angle2 = (2.0f * PI * (i + 1)) / sectors;
        
        float cos1 = std::cos(angle1);
        float sin1 = std::sin(angle1);
        float cos2 = std::cos(angle2);
        float sin2 = std::sin(angle2);
        
        vertices.insert(vertices.end(), { 0.0f, -height / 2.0f, 0.0f,  1.0f, 1.0f, 1.0f,  0.5f, 0.5f });
        vertices.insert(vertices.end(), { radius * cos2, -height / 2.0f, radius * sin2,  1.0f, 1.0f, 1.0f,  0.5f + 0.5f * cos2, 0.5f + 0.5f * sin2 });
        vertices.insert(vertices.end(), { radius * cos1, -height / 2.0f, radius * sin1,  1.0f, 1.0f, 1.0f,  0.5f + 0.5f * cos1, 0.5f + 0.5f * sin1 });
    }
    
    return vertices;
}
