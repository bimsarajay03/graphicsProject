#pragma once

#include <vector>

// ── Types ────────────────────────────────────────────────────────────────────

enum ShapeType {
    POLYGON,          // filled polygon (GL_POLYGON)
    LINE_CONNECTED    // open/closed line strip (GL_LINE_STRIP)
};

struct Color {
    float r, g, b;
    Color(float r, float g, float b) : r(r), g(g), b(b) {}
};

struct Point {
    float x, y;
    Point(float x, float y) : x(x), y(y) {}
};

// ── Draw API ─────────────────────────────────────────────────────────────────

// Draw a shape inside a GLUT display() function.
//
//   type   - POLYGON for a filled shape, LINE_CONNECTED for an outline/path
//   color  - RGB color (each component 0.0 – 1.0)
//   points - ordered list of (x, y) vertices in normalised device coordinates
//
// Example:
//   draw(POLYGON, Color(1,0,0), { {-0.5,-0.5}, {0.5,-0.5}, {0,0.5} });
//   draw(LINE_CONNECTED, Color(0,1,0), { {-0.8,0}, {0,0.8}, {0.8,0} });

void draw(ShapeType type, Color color, std::vector<Point> points);
