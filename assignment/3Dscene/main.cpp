#include <OpenGL/gl3.h>
#include <GLUT/glut.h>

#include <iostream>
#include <vector>
#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Include our custom Mesh blueprint and objects
#include "objects.h"

// ============================================================
// GLOBAL SCENE OBJECTS
// ============================================================
GLuint shaderProgram;
Mesh* cubeMesh = nullptr;
Mesh* pyramidMesh = nullptr;
Mesh* groundMesh = nullptr;
std::vector<SceneEntity> sceneEntities;

// ============================================================
// SHADERS & STATIC GEOMETRY DATA
// ============================================================
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
out vec3 color;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    color = aColor;
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
in vec3 color;
out vec4 FragColor;
void main() { FragColor = vec4(color, 1.0); }
)";


// ============================================================
// ENGINE LIFECYCLE
// ============================================================
void createShaders() {
    GLuint vs = glCreateShader(GL_VERTEX_SHADER); glShaderSource(vs, 1, &vertexShaderSource, nullptr); glCompileShader(vs);
    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER); glShaderSource(fs, 1, &fragmentShaderSource, nullptr); glCompileShader(fs);
    shaderProgram = glCreateProgram(); glAttachShader(shaderProgram, vs); glAttachShader(shaderProgram, fs); glLinkProgram(shaderProgram);
    glDeleteShader(vs); glDeleteShader(fs);
}

void initialize() {
    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    createShaders();

    // Instantiate geometries on the heap using our clean headers
    groundMesh = new Mesh(groundPlane);

    sceneEntities = {
        { groundMesh, glm::vec3(0.0f, -1.5f, -2.0f), glm::vec3(1.0f, 0.0f, 0.0f), 0.0f, glm::vec3(3.0f, 1.0f, 3.0f) }
    };
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(shaderProgram);

    GLuint modelLoc = glGetUniformLocation(shaderProgram, "model");
    GLuint viewLoc  = glGetUniformLocation(shaderProgram, "view");
    GLuint projLoc  = glGetUniformLocation(shaderProgram, "projection");

    float time = glutGet(GLUT_ELAPSED_TIME) * 0.0003f;
    // Puts the camera at x = 0, y = 4, z = 7, looking directly at the center
    glm::mat4 view = glm::lookAt(
        glm::vec3(0.0f, 4.0f, 7.0f),   // Fixed camera location position
        glm::vec3(0.0f, 0.0f, -1.0f),  // Point the camera looks at
        glm::vec3(0.0f, 1.0f, 0.0f)    // Straight up vector orientation
    );
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

    for (const auto& entity : sceneEntities) {
        glm::mat4 model = glm::mat4(1.0f);
        
        // 1. Move it into place
        model = glm::translate(model, entity.position);
        
        // 2. Rotate it
        if (entity.rotationAngle != 0.0f) {
            model = glm::rotate(model, glm::radians(entity.rotationAngle), entity.rotationAxis);
        }

        // 3. SCALE IT! 
        model = glm::scale(model, entity.scale);

        // Send the finalized matrix to the GPU
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        
        entity.mesh->Draw();
    }

    glutSwapBuffers();
}

void cleanUp() {
    delete cubeMesh;
    delete pyramidMesh;
    delete groundMesh;
}

void update() { glutPostRedisplay(); }
void reshape(int w, int h) { if (h == 0) h = 1; glViewport(0, 0, w, h); }

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH | GLUT_3_2_CORE_PROFILE);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Multi-File Scene Architecture");

    initialize();

    glutDisplayFunc(display);
    glutIdleFunc(update);
    glutReshapeFunc(reshape);

    glutMainLoop();
    cleanUp();
    return 0;
}