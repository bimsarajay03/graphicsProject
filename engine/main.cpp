#include "../engine/engine.h"

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Red filled rectangle (polygon)
    draw(POLYGON, Color(1, 0, 0), {
        {-0.6f, -0.3f},
        { 0.6f, -0.3f},
        { 0.6f,  0.3f},
        {-0.6f,  0.3f}
    });

    // Green triangle outline (line_connected)
    draw(LINE_CONNECTED, Color(0, 1, 0), {
        {-0.4f, -0.6f},
        { 0.4f, -0.6f},
        { 0.0f,  0.6f},
        {-0.4f, -0.6f}   // close the loop manually
    });

    glFlush();
}

void init() {
    glClearColor(0, 0, 0, 1);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-1, 1, -1, 1);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Engine Demo");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
