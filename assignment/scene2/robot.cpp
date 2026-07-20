#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <cmath>
#include <cstring>
#include <string>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

// ============================================================
// STUDENT & NIC DATA CONSTANTS
// ============================================================
const char* STUDENT_INDEX = "Index No: 23000783";

// PART A: Top-Left Vertex derived from Index '0783'
const float HEAD_TOP_LEFT_X = -0.28f; // -0.35f + (07 / 100)
const float HEAD_TOP_LEFT_Y =  0.83f; // 83 / 100

// Head dimensions (All head vertices depend on HEAD_TOP_LEFT)
const float HEAD_WIDTH  = 0.56f;
const float HEAD_HEIGHT = 0.40f;

// PART B: Eye dimensions derived from NIC '200322010646'
const float EYE_X_OFFSET = 0.20f;  // Derived from NIC first two digits ('20')
const float EYE_Y_OFFSET = 0.23f;  // Derived from NIC last two digits ('46' / 200)
const float EYE_RADIUS   = 0.06f;  // Derived from NIC last digit ('6')

// PART C: Design rules derived from NIC
const float MOUTH_WIDTH    = 0.26f; // Derived from NIC digit sum (26 / 100)
const float ANTENNA_HEIGHT = 0.20f; // Derived from NIC 2nd-last digit (4 * 0.05)


// ============================================================
// HELPER DRAWING FUNCTIONS
// ============================================================

// Draws a filled circle
void drawCircle(float cx, float cy, float r, int num_segments = 30) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < num_segments; i++) {
        float theta = 2.0f * M_PI * float(i) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

// Draws a circle outline
void drawCircleOutline(float cx, float cy, float r, int num_segments = 30) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < num_segments; i++) {
        float theta = 2.0f * M_PI * float(i) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

// PART C: Renders text using native GLUT bitmap font
void renderText(float x, float y, const char* text) {
    glColor3f(0.10f, 0.15f, 0.30f); // Dark text color
    glRasterPos2f(x, y);
    for (int i = 0; i < strlen(text); i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}


// ============================================================
// MAIN DISPLAY FUNCTION
// ============================================================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Calculated Head Vertex Positions (Strictly relative to HEAD_TOP_LEFT)
    float headTL_X = HEAD_TOP_LEFT_X;
    float headTL_Y = HEAD_TOP_LEFT_Y;
    float headTR_X = HEAD_TOP_LEFT_X + HEAD_WIDTH;
    float headTR_Y = HEAD_TOP_LEFT_Y;
    float headBR_X = HEAD_TOP_LEFT_X + HEAD_WIDTH;
    float headBR_Y = HEAD_TOP_LEFT_Y - HEAD_HEIGHT;
    float headBL_X = HEAD_TOP_LEFT_X;
    float headBL_Y = HEAD_TOP_LEFT_Y - HEAD_HEIGHT;

    float headCenterX = headTL_X + (HEAD_WIDTH / 2.0f);


    // ============================================================
    // 1. CIRCULAR TYRES / WHEELS (Rendered behind body)
    // ============================================================
    // Left Tyre
    glColor3f(0.20f, 0.20f, 0.25f); drawCircle(-0.22f, -0.52f, 0.11f);
    glColor3f(0.70f, 0.75f, 0.80f); drawCircle(-0.22f, -0.52f, 0.055f);
    glColor3f(0.30f, 0.35f, 0.40f); drawCircleOutline(-0.22f, -0.52f, 0.11f);

    // Right Tyre
    glColor3f(0.20f, 0.20f, 0.25f); drawCircle(0.22f, -0.52f, 0.11f);
    glColor3f(0.70f, 0.75f, 0.80f); drawCircle(0.22f, -0.52f, 0.055f);
    glColor3f(0.30f, 0.35f, 0.40f); drawCircleOutline(0.22f, -0.52f, 0.11f);


    // ============================================================
    // 2. SIDE ARMS
    // ============================================================
    // Left Arm
    glColor3f(0.35f, 0.55f, 0.70f); drawCircle(-0.45f, -0.10f, 0.04f);
    glColor3f(0.65f, 0.80f, 0.88f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.45f, -0.08f); glVertex2f(-0.60f, -0.20f);
        glVertex2f(-0.55f, -0.25f); glVertex2f(-0.45f, -0.15f);
    glEnd();
    glColor3f(0.40f, 0.62f, 0.80f); drawCircle(-0.58f, -0.23f, 0.045f);

    // Right Arm
    glColor3f(0.35f, 0.55f, 0.70f); drawCircle(0.45f, -0.10f, 0.04f);
    glColor3f(0.65f, 0.80f, 0.88f);
    glBegin(GL_POLYGON);
        glVertex2f(0.45f, -0.08f); glVertex2f(0.60f, -0.20f);
        glVertex2f(0.55f, -0.25f); glVertex2f(0.45f, -0.15f);
    glEnd();
    glColor3f(0.40f, 0.62f, 0.80f); drawCircle(0.58f, -0.23f, 0.045f);


    // ============================================================
    // 3. PART C: SINGLE CIRCULAR ANTENNA (Height = 0.20f)
    // ============================================================
    float antennaBaseY = headTL_Y;
    float antennaTipY  = headTL_Y + ANTENNA_HEIGHT;

    // Antenna Pole
    glColor3f(0.5f, 0.5f, 0.5f);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
        glVertex2f(headCenterX, antennaBaseY);
        glVertex2f(headCenterX, antennaTipY);
    glEnd();

    // Circular Bulb Tip
    glColor3f(1.0f, 0.85f, 0.0f);
    drawCircle(headCenterX, antennaTipY + 0.03f, 0.045f);
    glColor3f(0.8f, 0.60f, 0.0f);
    glLineWidth(1.5f);
    drawCircleOutline(headCenterX, antennaTipY + 0.03f, 0.045f);


    // ============================================================
    // 4. PART A: HEAD POLYGON (Calculated from Top-Left Vertex)
    // ============================================================
    glColor3f(0.75f, 0.88f, 0.95f);
    glBegin(GL_POLYGON);
        glVertex2f(headTL_X, headTL_Y);
        glVertex2f(headTR_X, headTR_Y);
        glVertex2f(headBR_X, headBR_Y);
        glVertex2f(headBL_X, headBL_Y);
    glEnd();

    // Head Outline
    glColor3f(0.30f, 0.50f, 0.65f);
    glLineWidth(2.5f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(headTL_X, headTL_Y);
        glVertex2f(headTR_X, headTR_Y);
        glVertex2f(headBR_X, headBR_Y);
        glVertex2f(headBL_X, headBL_Y);
    glEnd();


    // ============================================================
    // 5. PART B: TWO CIRCULAR EYES (Positioned via NIC '20' & '46')
    // ============================================================
    float leftEyeX  = headTL_X + EYE_X_OFFSET;
    float rightEyeX = headTR_X - EYE_X_OFFSET;
    float eyeY      = headTL_Y - EYE_Y_OFFSET;

    // Left Circular Eye
    glColor3f(1.0f, 1.0f, 1.0f);   drawCircle(leftEyeX, eyeY, EYE_RADIUS);
    glColor3f(0.0f, 0.0f, 1.0f);   drawCircleOutline(leftEyeX, eyeY, EYE_RADIUS);
    glColor3f(0.1f, 0.1f, 0.15f); drawCircle(leftEyeX, eyeY, EYE_RADIUS * 0.45f); // Pupil

    // Right Circular Eye
    glColor3f(1.0f, 1.0f, 1.0f);   drawCircle(rightEyeX, eyeY, EYE_RADIUS);
    glColor3f(0.0f, 0.0f, 1.0f);   drawCircleOutline(rightEyeX, eyeY, EYE_RADIUS);
    glColor3f(0.1f, 0.1f, 0.15f); drawCircle(rightEyeX, eyeY, EYE_RADIUS * 0.45f); // Pupil


    // ============================================================
    // 6. PART C: MOUTH STRUCTURE (Width = 0.26f derived from NIC sum)
    // ============================================================
    float mouthHalfW = MOUTH_WIDTH / 2.0f;
    float mouthY     = headBL_Y + 0.06f;

    // Mouth background
    glColor3f(0.20f, 0.20f, 0.25f);
    glBegin(GL_POLYGON);
        glVertex2f(headCenterX - mouthHalfW, mouthY);
        glVertex2f(headCenterX + mouthHalfW, mouthY);
        glVertex2f(headCenterX + mouthHalfW, mouthY + 0.08f);
        glVertex2f(headCenterX - mouthHalfW, mouthY + 0.08f);
    glEnd();

    // Teeth row
    glColor3f(0.95f, 0.95f, 0.95f);
    glBegin(GL_POLYGON);
        glVertex2f(headCenterX - mouthHalfW + 0.01f, mouthY + 0.03f);
        glVertex2f(headCenterX + mouthHalfW - 0.01f, mouthY + 0.03f);
        glVertex2f(headCenterX + mouthHalfW - 0.01f, mouthY + 0.07f);
        glVertex2f(headCenterX - mouthHalfW + 0.01f, mouthY + 0.07f);
    glEnd();

    // Mouth outline
    glColor3f(0.20f, 0.35f, 0.50f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(headCenterX - mouthHalfW, mouthY);
        glVertex2f(headCenterX + mouthHalfW, mouthY);
        glVertex2f(headCenterX + mouthHalfW, mouthY + 0.08f);
        glVertex2f(headCenterX - mouthHalfW, mouthY + 0.08f);
    glEnd();


    
    // Neck
    glColor3f(0.65f, 0.80f, 0.88f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.08f, -0.05f); glVertex2f(0.08f, -0.05f);
        glVertex2f(0.08f,   headBL_Y); glVertex2f(-0.08f, headBL_Y);
    glEnd();

    // Body Body
    glColor3f(0.55f, 0.75f, 0.88f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.45f, -0.45f); glVertex2f(0.45f, -0.45f);
        glVertex2f(0.45f,  -0.05f); glVertex2f(-0.45f, -0.05f);
    glEnd();

    // Body Outline
    glColor3f(0.25f, 0.45f, 0.60f);
    glLineWidth(2.5f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-0.45f, -0.45f); glVertex2f(0.45f, -0.45f);
        glVertex2f(0.45f,  -0.05f); glVertex2f(-0.45f, -0.05f);
    glEnd();

    // Chest Panel
    glColor3f(0.40f, 0.62f, 0.80f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.28f, -0.38f); glVertex2f(0.28f, -0.38f);
        glVertex2f(0.28f,  -0.12f); glVertex2f(-0.28f, -0.12f);
    glEnd();

    // PART B: Circular Decoration Dots on Chest
    glColor3f(0.10f, 0.90f, 0.40f); drawCircle(-0.08f, -0.25f, 0.035f);
    glColor3f(1.0f,  0.70f, 0.0f);  drawCircle( 0.08f, -0.25f, 0.035f);


    
    renderText(-0.28f, -0.82f, STUDENT_INDEX);

    glFlush();
}


void init() {
    glClearColor(0.92f, 0.95f, 0.98f, 1.0f); // Soft blue background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
   gluOrtho2D(-1.5, 1.5, -1.5, 1.5);
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1000, 1000);
    glutCreateWindow("Robot - Index 23000783");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}