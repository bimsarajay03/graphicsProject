#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

static float lightX = 0.0f;
static float lightY = 0.75f;

static float objLeft = -0.12f;
static float objRight = 0.12f;
static float objBottom = -0.1f;
static float objTop = 0.25f;

static const float floorY = -0.5f;

static void clampLight(void) {
    if (lightX < -0.95f) lightX = -0.95f;
    if (lightX > 0.95f) lightX = 0.95f;
    if (lightY < -0.2f) lightY = -0.2f;
    if (lightY > 0.95f) lightY = 0.95f;
}

static void projectToFloor(float px, float py, float *outX, float *outY) {
    float dy = py - lightY;
    if (dy == 0.0f) {
        *outX = px;
        *outY = floorY;
        return;
    }

    float t = (floorY - lightY) / dy;
    *outX = lightX + t * (px - lightX);
    *outY = floorY;
}

static void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    // Floor
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(-1.0f, floorY);
    glVertex2f(1.0f, floorY);
    glEnd();

    // Compute dynamic shadow endpoints from top object corners
    float shadowLX, shadowLY;
    float shadowRX, shadowRY;
    projectToFloor(objLeft, objTop, &shadowLX, &shadowLY);
    projectToFloor(objRight, objTop, &shadowRX, &shadowRY);

    // Shadow polygon
    glColor3f(0.22f, 0.22f, 0.22f);
    glBegin(GL_QUADS);
    glVertex2f(objLeft, objBottom);
    glVertex2f(objRight, objBottom);
    glVertex2f(shadowRX, shadowRY);
    glVertex2f(shadowLX, shadowLY);
    glEnd();

    // Object
    glColor3f(0.1f, 0.3f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(objLeft, objBottom);
    glVertex2f(objRight, objBottom);
    glVertex2f(objRight, objTop);
    glVertex2f(objLeft, objTop);
    glEnd();

    // Light
    glColor3f(1.0f, 1.0f, 0.0f);
    glPointSize(12.0f);
    glBegin(GL_POINTS);
    glVertex2f(lightX, lightY);
    glEnd();

    glutSwapBuffers();
}

static void specialKeys(int key, int x, int y) {
    (void)x;
    (void)y;
    const float step = 0.05f;

    if (key == GLUT_KEY_LEFT) lightX -= step;
    if (key == GLUT_KEY_RIGHT) lightX += step;
    if (key == GLUT_KEY_UP) lightY += step;
    if (key == GLUT_KEY_DOWN) lightY -= step;

    clampLight();
    glutPostRedisplay();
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
    glutInitWindowSize(900, 650);
    glutCreateWindow("Exercise 04 - Interactive Shadow (Arrow Keys)");

    init();
    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}
