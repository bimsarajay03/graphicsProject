#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

typedef struct {
    float left;
    float right;
    float bottom;
    float top;
    float r;
    float g;
    float b;
} RectObj;

static const float floorY = -0.65f;
static float lightX = 0.0f;
static float lightY = 0.85f;

static RectObj objects[3] = {
    {-0.8f, -0.55f, -0.25f, 0.15f, 0.9f, 0.2f, 0.2f},
    {-0.15f, 0.15f, -0.2f, 0.25f, 0.2f, 0.8f, 0.3f},
    {0.5f, 0.8f, -0.3f, 0.1f, 0.2f, 0.4f, 0.95f}
};

static void clampLight(void) {
    if (lightX < -0.95f) lightX = -0.95f;
    if (lightX > 0.95f) lightX = 0.95f;
    if (lightY < -0.1f) lightY = -0.1f;
    if (lightY > 0.95f) lightY = 0.95f;
}

static void projectToFloor(float px, float py, float *outX) {
    float dy = py - lightY;
    if (dy == 0.0f) {
        *outX = px;
        return;
    }
    float t = (floorY - lightY) / dy;
    *outX = lightX + t * (px - lightX);
}

static void drawShadow(const RectObj *o) {
    float sxLeft, sxRight;
    projectToFloor(o->left, o->top, &sxLeft);
    projectToFloor(o->right, o->top, &sxRight);

    glColor3f(0.22f, 0.22f, 0.22f);
    glBegin(GL_QUADS);
    glVertex2f(o->left, o->bottom);
    glVertex2f(o->right, o->bottom);
    glVertex2f(sxRight, floorY);
    glVertex2f(sxLeft, floorY);
    glEnd();
}

static void drawObject(const RectObj *o) {
    glColor3f(o->r, o->g, o->b);
    glBegin(GL_QUADS);
    glVertex2f(o->left, o->bottom);
    glVertex2f(o->right, o->bottom);
    glVertex2f(o->right, o->top);
    glVertex2f(o->left, o->top);
    glEnd();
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

    // Shadows for all objects
    drawShadow(&objects[0]);
    drawShadow(&objects[1]);
    drawShadow(&objects[2]);

    // Draw objects with different colors
    drawObject(&objects[0]);
    drawObject(&objects[1]);
    drawObject(&objects[2]);

    // Single light source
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
    glutCreateWindow("Exercise 05 - Multiple Object Shadows");

    init();
    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}
