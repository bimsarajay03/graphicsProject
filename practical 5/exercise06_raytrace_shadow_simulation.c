#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdbool.h>

typedef struct {
    float left;
    float right;
    float bottom;
    float top;
} Rect;

static const float floorY = -0.6f;
static float lightX = -0.55f;
static float lightY = 0.75f;
static Rect block = {-0.1f, 0.2f, -0.2f, 0.3f};

static void clampLight(void) {
    if (lightX < -0.95f) lightX = -0.95f;
    if (lightX > 0.95f) lightX = 0.95f;
    if (lightY < -0.1f) lightY = -0.1f;
    if (lightY > 0.95f) lightY = 0.95f;
}

static bool isBlocked(float floorX) {
    // Cast a segment from light to the floor point and test intersection
    // with vertical sides of the rectangle; if intersection y is inside
    // rectangle bounds, the light is blocked.
    float dx = floorX - lightX;
    if (dx == 0.0f) {
        return floorX >= block.left && floorX <= block.right;
    }

    float tLeft = (block.left - lightX) / dx;
    if (tLeft > 0.0f && tLeft < 1.0f) {
        float y = lightY + tLeft * (floorY - lightY);
        if (y >= block.bottom && y <= block.top) return true;
    }

    float tRight = (block.right - lightX) / dx;
    if (tRight > 0.0f && tRight < 1.0f) {
        float y = lightY + tRight * (floorY - lightY);
        if (y >= block.bottom && y <= block.top) return true;
    }

    return false;
}

static void drawFloorSampling(void) {
    const float startX = -1.0f;
    const float endX = 1.0f;
    const float step = 0.01f;

    glBegin(GL_QUADS);
    for (float x = startX; x < endX; x += step) {
        bool blocked = isBlocked(x + step * 0.5f);
        if (blocked) {
            glColor3f(0.18f, 0.18f, 0.18f); // shadowed
        } else {
            glColor3f(0.95f, 0.90f, 0.60f); // illuminated
        }

        glVertex2f(x, floorY - 0.04f);
        glVertex2f(x + step, floorY - 0.04f);
        glVertex2f(x + step, floorY + 0.04f);
        glVertex2f(x, floorY + 0.04f);
    }
    glEnd();
}

static void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    // Floor base line
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(-1.0f, floorY);
    glVertex2f(1.0f, floorY);
    glEnd();

    // Ray-traced style floor shading (blocked vs illuminated)
    drawFloorSampling();

    // Blocking object
    glColor3f(0.1f, 0.3f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(block.left, block.bottom);
    glVertex2f(block.right, block.bottom);
    glVertex2f(block.right, block.top);
    glVertex2f(block.left, block.top);
    glEnd();

    // Light source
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
    glutInitWindowSize(950, 650);
    glutCreateWindow("Exercise 06 - Simple Ray-Tracing Shadow Simulation");

    init();
    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}
