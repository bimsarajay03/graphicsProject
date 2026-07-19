#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

static float lightX = -0.75f;
static float lightY = 0.75f;

static void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    // Floor
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(-1.0f, -0.5f);
    glVertex2f(1.0f, -0.5f);
    glEnd();

    // Light source on left
    glColor3f(1.0f, 1.0f, 0.0f);
    glPointSize(12.0f);
    glBegin(GL_POINTS);
    glVertex2f(lightX, lightY);
    glEnd();

    // Object at center
    float objLeft = -0.1f;
    float objRight = 0.1f;
    float objBottom = -0.1f;
    float objTop = 0.25f;

    glColor3f(0.0f, 0.4f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(objLeft, objBottom);
    glVertex2f(objRight, objBottom);
    glVertex2f(objRight, objTop);
    glVertex2f(objLeft, objTop);
    glEnd();

    // Shadow opposite to light direction (towards right)
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(0.02f, -0.5f);
    glVertex2f(0.42f, -0.5f);
    glVertex2f(0.24f, -0.36f);
    glVertex2f(0.04f, -0.36f);
    glEnd();

    glutSwapBuffers();
}

static void init(void) {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Exercise 03 - Light Left, Shadow Right");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
