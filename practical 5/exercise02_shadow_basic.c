#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

static float lightX = 0.0f;
static float lightY = 0.8f;

static void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    // Floor line
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(-1.0f, -0.5f);
    glVertex2f(1.0f, -0.5f);
    glEnd();

    // Light source directly above
    glColor3f(1.0f, 1.0f, 0.0f);
    glPointSize(12.0f);
    glBegin(GL_POINTS);
    glVertex2f(lightX, lightY);
    glEnd();

    // Object
    glColor3f(0.0f, 0.2f, 0.9f);
    glBegin(GL_QUADS);
    glVertex2f(-0.12f, -0.1f);
    glVertex2f(0.12f, -0.1f);
    glVertex2f(0.12f, 0.25f);
    glVertex2f(-0.12f, 0.25f);
    glEnd();

    // Shadow under object
    glColor3f(0.25f, 0.25f, 0.25f);
    glBegin(GL_QUADS);
    glVertex2f(-0.16f, -0.5f);
    glVertex2f(0.16f, -0.5f);
    glVertex2f(0.1f, -0.35f);
    glVertex2f(-0.1f, -0.35f);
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
    glutCreateWindow("Exercise 02 - Basic Shadow");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
