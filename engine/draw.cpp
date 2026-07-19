#include "draw.h"

#ifdef __APPLE__
    #include <GLUT/glut.h>
    #include <OpenGL/gl.h>
#else
    #include <GL/glut.h>
    #include <GL/gl.h>
#endif

void draw(ShapeType type, Color color, std::vector<Point> points) {
    if (points.empty()) return;

    glColor3f(color.r, color.g, color.b);

    switch (type) {
        case POLYGON:
            glBegin(GL_POLYGON);
            for (const Point& p : points)
                glVertex2f(p.x, p.y);
            glEnd();
            break;

        case LINE_CONNECTED:
            glBegin(GL_LINE_STRIP);
            for (const Point& p : points)
                glVertex2f(p.x, p.y);
            glEnd();
            break;
    }
}
