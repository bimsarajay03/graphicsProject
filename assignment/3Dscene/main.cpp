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
#include "cameraMap.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// ============================================================
// GLOBAL SCENE OBJECTS
// ============================================================
GLuint shaderProgram;

// Texture IDs
GLuint grassTexture;
GLuint brickTexture;
GLuint roofTexture;
GLuint doorTexture;
GLuint roadTexture;
GLuint treeTexture;
GLuint woodTexture;

// Mesh pointers
Mesh* groundMesh = nullptr;
Mesh* cubeMesh = nullptr;
Mesh* pyramidMesh = nullptr;
Mesh* cylinderMesh = nullptr;
Mesh* coneMesh = nullptr;
Mesh* roadMesh = nullptr;

std::vector<SceneEntity> sceneEntities;

// ============================================================
// SHADERS & STATIC GEOMETRY DATA
// ============================================================
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec2 aTexCoord;
out vec3 color;
out vec2 TexCoord;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    color = aColor;
    TexCoord = aTexCoord;
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
in vec3 color;
in vec2 TexCoord;
out vec4 FragColor;
uniform sampler2D textureSampler;
uniform bool useTexture;
uniform bool enableColor;
void main() {
    if (useTexture) {
        vec4 texColor = texture(textureSampler, TexCoord);
        // If enableColor is true, tint the texture with vertex color; otherwise show texture as-is
        if (enableColor) {
            FragColor = texColor * vec4(color, 1.0);
        } else {
            FragColor = texColor;
        }
    } else {
        // No texture: always use vertex color
        FragColor = vec4(color, 1.0);
    }
}
)";


// ============================================================
// Helper function to load texture from file
GLuint loadTexture(const char* path) {
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Set texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // Set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Load image, create texture and generate mipmaps
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(path, &width, &height, &nrChannels, 0);
    if (data) {
        GLenum format = GL_RGB;
        if (nrChannels == 1)
            format = GL_RED;
        else if (nrChannels == 3)
            format = GL_RGB;
        else if (nrChannels == 4)
            format = GL_RGBA;

        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture at path: " << path << std::endl;
    }
    stbi_image_free(data);

    return textureID;
}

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

    // Load textures
    grassTexture = loadTexture("assets/textures/grass.jpg");
    treeTexture = loadTexture("assets/textures/tree.jpg");
    brickTexture = loadTexture("assets/textures/brick.png");
    roofTexture = loadTexture("assets/textures/roof.png");
    doorTexture = loadTexture("assets/textures/door.png");
    roadTexture = loadTexture("assets/textures/road.png");
    woodTexture = loadTexture("assets/textures/wood.jpg");

    // Instantiate geometries on the heap using our clean headers
    groundMesh = new Mesh(groundPlane);
    cubeMesh = new Mesh(cubeVertices);
    pyramidMesh = new Mesh(pyramidVertices);
    roadMesh = new Mesh(roadPlane);

    
    // Procedural cylinder (for trunk) and cone (for leaves)
    cylinderMesh = new Mesh(generateCylinder(0.2f, 1.0f, 16));
    coneMesh = new Mesh(generateCone(0.6f, 1.2f, 16));

    sceneEntities = {
        //                                                                                         textureID      enableColor
        // 1. Grass Field (beneath the house) — texture only, no vertex color tint
        { groundMesh,   glm::vec3( 0.0f, -1.5f,  -5.0f), glm::vec3(1.0f, 0.0f, 0.0f), 0.0f, glm::vec3(5.0f, 1.0f, 5.0f), grassTexture, false },
        
        // 2. Road (in front of the house) — texture only
        { roadMesh,     glm::vec3( 0.0f, -1.49f, -1.5f), glm::vec3(1.0f, 0.0f, 0.0f), 0.0f, glm::vec3(5.0f, 1.0f, 0.5f), roadTexture,  false },
        
        // 3. House Body — brick texture, color tinting enabled
        { cubeMesh,     glm::vec3( 0.0f, -0.7f,  -5.0f), glm::vec3(0.0f, 1.0f, 0.0f), 0.0f, glm::vec3(1.6f, 1.6f, 1.6f), brickTexture, false },
        
        // 4. House Roof — roof tile texture, color tinting enabled
        { pyramidMesh,  glm::vec3( 0.0f,  0.5f,  -5.0f), glm::vec3(0.0f, 1.0f, 0.0f), 0.0f, glm::vec3(1.8f, 0.8f, 1.8f), roofTexture,  false },
        
        // 5. Front Door — texture only
        { cubeMesh,     glm::vec3( 0.0f, -1.0f,  -4.18f), glm::vec3(0.0f, 1.0f, 0.0f), 0.0f, glm::vec3(0.5f, 1.0f, 0.02f), doorTexture, false },
        
        // 6. Tree 1 Left — trunk texture only, foliage with color tinting
        { cylinderMesh, glm::vec3(-2.0f, -1.0f,  -5.0f), glm::vec3(1.0f, 0.0f, 0.0f), 0.0f, glm::vec3(1.0f, 1.0f, 1.0f), woodTexture,  false },
        { coneMesh,     glm::vec3(-2.0f, -0.1f,  -5.0f), glm::vec3(1.0f, 0.0f, 0.0f), 0.0f, glm::vec3(1.0f, 1.0f, 1.0f), treeTexture, true },
        
        // 7. Tree 2 Right — trunk texture only, foliage with color tinting
        { cylinderMesh, glm::vec3( 2.0f, -1.0f,  -5.0f), glm::vec3(1.0f, 0.0f, 0.0f), 0.0f, glm::vec3(1.0f, 1.0f, 1.0f), woodTexture,  false },
        { coneMesh,     glm::vec3( 2.0f, -0.1f,  -5.0f), glm::vec3(1.0f, 0.0f, 0.0f), 0.0f, glm::vec3(1.0f, 1.0f, 1.0f), treeTexture, true }
    };
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(shaderProgram);

    GLuint useTexLoc      = glGetUniformLocation(shaderProgram, "useTexture");
    GLuint texSamplerLoc  = glGetUniformLocation(shaderProgram, "textureSampler");
    GLuint enableColorLoc = glGetUniformLocation(shaderProgram, "enableColor");

    GLuint modelLoc = glGetUniformLocation(shaderProgram, "model");
    GLuint viewLoc  = glGetUniformLocation(shaderProgram, "view");
    GLuint projLoc  = glGetUniformLocation(shaderProgram, "projection");

    float time = glutGet(GLUT_ELAPSED_TIME) * 0.0003f;
    
    glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

    for (const auto& entity : sceneEntities) {
        glm::mat4 model = glm::mat4(1.0f);

        // Rotate the entire world 
        model = glm::rotate(model, glm::radians(sceneRotationAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        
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
        
        // 4. Configure textures and color blending for this entity
        if (entity.textureID != 0) {
            glUniform1i(useTexLoc, GL_TRUE);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, entity.textureID);
            glUniform1i(texSamplerLoc, 0);
        } else {
            glUniform1i(useTexLoc, GL_FALSE);
        }
        // enableColor controls whether vertex color is blended onto the texture
        glUniform1i(enableColorLoc, entity.enableColor ? GL_TRUE : GL_FALSE);

        entity.mesh->Draw();
    }

    glutSwapBuffers();
}

void cleanUp() {
    delete groundMesh;
    delete cubeMesh;
    delete pyramidMesh;
    delete cylinderMesh;
    delete coneMesh;
    
    glDeleteTextures(1, &grassTexture);
    glDeleteTextures(1, &brickTexture);
    glDeleteTextures(1, &roofTexture);
    glDeleteTextures(1, &doorTexture);
    glDeleteTextures(1, &roadTexture);
    glDeleteTextures(1, &treeTexture);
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

    glutKeyboardFunc(handleKeyboard);
    glutSpecialFunc(handleSpecialKeys);

    glutMainLoop();
    cleanUp();
    return 0;
}