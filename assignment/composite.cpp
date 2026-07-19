#include <OpenGL/gl3.h>
 #ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <iostream>
#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


// ============================================================
// GLOBAL VARIABLES
// ============================================================

GLuint shaderProgram;
GLuint VAO;
GLuint VBO;

float rotationAngle = 45.0f;


// ============================================================
// VERTEX SHADER
// ============================================================

const char* vertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 color;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position =
        projection *
        view *
        model *
        vec4(aPos, 1.0);

    color = aColor;
}
)";


// ============================================================
// FRAGMENT SHADER
// ============================================================

const char* fragmentShaderSource = R"(
#version 330 core

in vec3 color;

out vec4 FragColor;

void main()
{
    FragColor = vec4(color, 1.0);
}
)";


// ============================================================
// CUBE VERTICES
// ============================================================
//
// Every vertex contains:
//
// Position: x, y, z
// Color:    r, g, b
//
// Total:
// 6 faces
// × 2 triangles
// × 3 vertices
// = 36 vertices
//
// Each vertex has 6 floats.
// ============================================================

float vertices[] =
{
    // ========================================================
    // FRONT FACE
    // ========================================================

    // Position                  // Color
    -0.5f, -0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 1.0f,

     0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,          0.0f, 1.0f, 1.0f,


    // ========================================================
    // BACK FACE
    // ========================================================

    -0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 1.0f,

     0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 1.0f,


    // ========================================================
    // LEFT FACE
    // ========================================================

    -0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 1.0f,

    -0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 1.0f,


    // ========================================================
    // RIGHT FACE
    // ========================================================

     0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 1.0f,

     0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 1.0f,


    // ========================================================
    // TOP FACE
    // ========================================================

    -0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 1.0f,

     0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 1.0f,


    // ========================================================
    // BOTTOM FACE
    // ========================================================

    -0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,          0.0f, 1.0f, 1.0f,

     0.5f, -0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,          0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 1.0f,



// ========================================================
// Pyramid section 
// ========================================================

// TOP-PYRAMID FRONT FACE
-0.5f,  0.5f,  0.5f,          1.0f, 0.0f, 0.0f, // Red
 0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 0.0f, // Green
 0.0f,  1.5f,  0.0f,         0.0f, 0.0f, 1.0f, // Blue (tip)


// TOP-PYRAMID RIGHT FACE
 0.5f,  0.5f,  0.5f,          1.0f, 0.0f, 0.0f,
 0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 0.0f,
 0.0f,  1.5f,  0.0f,         0.0f, 0.0f, 1.0f,

// TOP-PYRAMID BACK FACE
 0.5f,  0.5f, -0.5f,          1.0f, 0.0f, 0.0f,
-0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 0.0f,
 0.0f,  1.5f,  0.0f,          0.0f, 0.0f, 1.0f,


// TOP-PYRAMID LEFT FACE
-0.5f,  0.5f, -0.5f,          1.0f, 0.0f, 0.0f,
-0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 0.0f,
 0.0f,  1.5f,  0.0f,         0.0f, 0.0f, 1.0f,

// ======================================================
// LEFT SIDE PYRAMID (apex points left)
// Apex: (-1.0, 0.0, 0.0)
// ========================================================

// Front face
-0.5f,  0.5f,  0.5f,          1.0f, 0.0f, 0.0f,
-0.5f, -0.5f,  0.5f,          0.0f, 1.0f, 0.0f,
-1.5f,  0.0f,  0.0f,          0.0f, 0.0f, 1.0f,

// Top face
-0.5f,  0.5f, -0.5f,          1.0f, 0.0f, 0.0f,
-0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 0.0f,
-1.5f,  0.0f,  0.0f,          0.0f, 0.0f, 1.0f,

// Back face
-0.5f, -0.5f, -0.5f,          1.0f, 0.0f, 0.0f,
-0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 0.0f,
-1.5f,  0.0f,  0.0f,          0.0f, 0.0f, 1.0f,

// Bottom face
-0.5f, -0.5f,  0.5f,          1.0f, 0.0f, 0.0f,
-0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 0.0f,
-1.5f,  0.0f,  0.0f,         0.0f, 0.0f, 1.0f,


// ========================================================
// RIGHT SIDE PYRAMID (apex points right)
// Apex: (1.0, 0.0, 0.0)
// ========================================================

// Front face
 0.5f,  0.5f,  0.5f,          1.0f, 0.0f, 0.0f,
 0.5f, -0.5f,  0.5f,          0.0f, 1.0f, 0.0f,
 1.5f,  0.0f,  0.0f,          0.0f, 0.0f, 1.0f,

// Top face
 0.5f,  0.5f, -0.5f,          1.0f, 0.0f, 0.0f,
 0.5f,  0.5f,  0.5f,          0.0f, 1.0f, 0.0f,
 1.5f,  0.0f,  0.0f,          0.0f, 0.0f, 1.0f,

// Back face
 0.5f, -0.5f, -0.5f,          1.0f, 0.0f, 0.0f,
 0.5f,  0.5f, -0.5f,          0.0f, 1.0f, 0.0f,
 1.5f,  0.0f,  0.0f,          0.0f, 0.0f, 1.0f,

 // Bottom face
 0.5f, -0.5f,  0.5f,          1.0f, 0.0f, 0.0f,
 0.5f, -0.5f, -0.5f,          0.0f, 1.0f, 0.0f,
 1.5f,  0.0f,  0.0f,          0.0f, 0.0f, 1.0f

};


// ============================================================
// CHECK SHADER COMPILATION
// ============================================================

void checkShaderCompilation(GLuint shader)
{
    GLint success;

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[512];

        glGetShaderInfoLog(
            shader,
            512,
            nullptr,
            infoLog
        );

        std::cerr
            << "Shader compilation failed:\n"
            << infoLog
            << std::endl;
    }
}


// ============================================================
// CHECK PROGRAM LINKING
// ============================================================

void checkProgramLinking(GLuint program)
{
    GLint success;

    glGetProgramiv(
        program,
        GL_LINK_STATUS,
        &success
    );

    if (!success)
    {
        char infoLog[512];

        glGetProgramInfoLog(
            program,
            512,
            nullptr,
            infoLog
        );

        std::cerr
            << "Shader program linking failed:\n"
            << infoLog
            << std::endl;
    }
}


// ============================================================
// CREATE SHADERS
// ============================================================

void createShaders()
{
    // --------------------------------------------------------
    // CREATE VERTEX SHADER
    // --------------------------------------------------------

    GLuint vertexShader =
        glCreateShader(GL_VERTEX_SHADER);


    // --------------------------------------------------------
    // PROVIDE VERTEX SHADER SOURCE
    // --------------------------------------------------------

    glShaderSource(
        vertexShader,
        1,
        &vertexShaderSource,
        nullptr
    );


    // --------------------------------------------------------
    // COMPILE VERTEX SHADER
    // --------------------------------------------------------

    glCompileShader(vertexShader);

    checkShaderCompilation(vertexShader);


    // --------------------------------------------------------
    // CREATE FRAGMENT SHADER
    // --------------------------------------------------------

    GLuint fragmentShader =
        glCreateShader(GL_FRAGMENT_SHADER);


    // --------------------------------------------------------
    // PROVIDE FRAGMENT SHADER SOURCE
    // --------------------------------------------------------

    glShaderSource(
        fragmentShader,
        1,
        &fragmentShaderSource,
        nullptr
    );


    // --------------------------------------------------------
    // COMPILE FRAGMENT SHADER
    // --------------------------------------------------------

    glCompileShader(fragmentShader);

    checkShaderCompilation(fragmentShader);


    // --------------------------------------------------------
    // CREATE SHADER PROGRAM
    // --------------------------------------------------------

    shaderProgram =
        glCreateProgram();


    // --------------------------------------------------------
    // ATTACH SHADERS
    // --------------------------------------------------------

    glAttachShader(
        shaderProgram,
        vertexShader
    );

    glAttachShader(
        shaderProgram,
        fragmentShader
    );


    // --------------------------------------------------------
    // LINK SHADERS
    // --------------------------------------------------------

    glLinkProgram(shaderProgram);

    checkProgramLinking(shaderProgram);


    // --------------------------------------------------------
    // SHADERS ARE NO LONGER NEEDED
    // AFTER LINKING
    // --------------------------------------------------------

    glDeleteShader(vertexShader);

    glDeleteShader(fragmentShader);
}


// ============================================================
// CREATE CUBE
// ============================================================

void createCube()
{
    // --------------------------------------------------------
    // CREATE VAO
    // --------------------------------------------------------

    glGenVertexArrays(
        1,
        &VAO
    );


    // --------------------------------------------------------
    // CREATE VBO
    // --------------------------------------------------------

    glGenBuffers(
        1,
        &VBO
    );


    // --------------------------------------------------------
    // BIND VAO
    // --------------------------------------------------------

    glBindVertexArray(VAO);


    // --------------------------------------------------------
    // BIND VBO
    // --------------------------------------------------------

    glBindBuffer(
        GL_ARRAY_BUFFER,
        VBO
    );


    // --------------------------------------------------------
    // SEND VERTEX DATA TO GPU
    // --------------------------------------------------------

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );


    // ========================================================
    // POSITION ATTRIBUTE
    // ========================================================

    /*
        Each vertex:

        x y z r g b

        Position starts at index 0
    */

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        6 * sizeof(float),
        (void*)0
    );


    glEnableVertexAttribArray(0);


    // ========================================================
    // COLOR ATTRIBUTE
    // ========================================================

    /*
        Color starts after 3 floats:

        x y z | r g b
              ↑
              color starts here
    */

    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float))
    );


    glEnableVertexAttribArray(1);


    // --------------------------------------------------------
    // UNBIND
    // --------------------------------------------------------

    glBindBuffer(
        GL_ARRAY_BUFFER,
        0
    );

    glBindVertexArray(0);
}


// ============================================================
// INITIALIZATION
// ============================================================

void initialize()
{
    // --------------------------------------------------------
    // BACKGROUND COLOR
    // --------------------------------------------------------

    glClearColor(
        0.1f,
        0.1f,
        0.1f,
        1.0f
    );


    // --------------------------------------------------------
    // ENABLE DEPTH TESTING
    // --------------------------------------------------------

    glEnable(GL_DEPTH_TEST);


    // --------------------------------------------------------
    // CREATE SHADERS
    // --------------------------------------------------------

    createShaders();


    // --------------------------------------------------------
    // CREATE CUBE
    // --------------------------------------------------------

    createCube();
}


// ============================================================
// DISPLAY / RENDER LOOP
// ============================================================

void display()
{
    // --------------------------------------------------------
    // CLEAR COLOR AND DEPTH BUFFER
    // --------------------------------------------------------

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );


    // --------------------------------------------------------
    // USE SHADER PROGRAM
    // --------------------------------------------------------

    glUseProgram(shaderProgram);


    // ========================================================
    // MODEL MATRIX
    // ========================================================

    glm::mat4 model =
        glm::mat4(1.0f);


    model =
        glm::rotate(
            model,
            glm::radians(rotationAngle),
            glm::vec3(
                0.0f,
                1.0f,
                0.0f
            )
        );


    // ========================================================
    // VIEW MATRIX
    // ========================================================

    glm::mat4 view =
        glm::mat4(1.0f);


    view =
        glm::translate(
            view,
            glm::vec3(
                0.0f,
                -0.2f,
                -3.5f
            )
        );


    // ========================================================
    // PROJECTION MATRIX
    // ========================================================

    glm::mat4 projection =
        glm::perspective(
            glm::radians(45.0f),
            800.0f / 600.0f,
            0.1f,
            100.0f
        );


    // ========================================================
    // SEND MATRICES TO SHADER
    // ========================================================

    GLuint modelLocation =
        glGetUniformLocation(
            shaderProgram,
            "model"
        );


    GLuint viewLocation =
        glGetUniformLocation(
            shaderProgram,
            "view"
        );


    GLuint projectionLocation =
        glGetUniformLocation(
            shaderProgram,
            "projection"
        );


    glUniformMatrix4fv(
        modelLocation,
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );


    glUniformMatrix4fv(
        viewLocation,
        1,
        GL_FALSE,
        glm::value_ptr(view)
    );


    glUniformMatrix4fv(
        projectionLocation,
        1,
        GL_FALSE,
        glm::value_ptr(projection)
    );


    // ========================================================
    // DRAW CUBE
    // ========================================================

    glBindVertexArray(VAO);


    glDrawArrays(
        GL_TRIANGLES,
        0,
        72
    );


    glBindVertexArray(0);


    // --------------------------------------------------------
    // SWAP BUFFERS
    // --------------------------------------------------------

    glutSwapBuffers();
}


// ============================================================
// ANIMATION
// ============================================================

void update()
{
    rotationAngle += 0.5f;


    if (rotationAngle >= 360.0f)
    {
        rotationAngle -= 360.0f;
    }


    glutPostRedisplay();
}


// ============================================================
// WINDOW RESIZE
// ============================================================

void reshape(
    int width,
    int height
)
{
    if (height == 0)
    {
        height = 1;
    }


    glViewport(
        0,
        0,
        width,
        height
    );
}


// ============================================================
// MAIN
// ============================================================

int main(
    int argc,
    char** argv
)
{
    // --------------------------------------------------------
    // INITIALIZE GLUT
    // --------------------------------------------------------

    glutInit(
        &argc,
        argv
    );


    // --------------------------------------------------------
    // REQUEST DOUBLE BUFFERING
    // AND DEPTH BUFFER
    // --------------------------------------------------------

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGBA |
        GLUT_DEPTH |
        GLUT_3_2_CORE_PROFILE
    );


    // --------------------------------------------------------
    // WINDOW SIZE
    // --------------------------------------------------------

    glutInitWindowSize(
        800,
        600
    );


    // --------------------------------------------------------
    // CREATE WINDOW
    // --------------------------------------------------------

    glutCreateWindow(
        "OpenGL 3D Cube"
    );


    // --------------------------------------------------------
    // INITIALIZE OPENGL
    // --------------------------------------------------------

    initialize();


    // --------------------------------------------------------
    // REGISTER CALLBACK FUNCTIONS
    // --------------------------------------------------------

    glutDisplayFunc(display);

    glutIdleFunc(update);

    glutReshapeFunc(reshape);


    // --------------------------------------------------------
    // START MAIN LOOP
    // --------------------------------------------------------

    glutMainLoop();


    return 0;
}