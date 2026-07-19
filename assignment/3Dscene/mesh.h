#ifndef MESH_H
#define MESH_H

#include <OpenGL/gl3.h>
#include <vector>

class Mesh {
private:
    GLuint VAO, VBO;
    GLsizei vertexCount;

public:
    // Constructor: Expects a vector of vertex data containing interleaved positions and colors
    Mesh(const std::vector<float>& vertices);
    
    // Destructor: Handles GPU memory cleanup automatically
    ~Mesh();
    
    // Renders the underlying VAO geometry
    void Draw() const;
};

#endif // MESH_H