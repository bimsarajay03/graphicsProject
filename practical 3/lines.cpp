#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

void display(){

    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1,0,0);

    glBegin(GL_LINES);
        glVertex2f(-0.5,0.0);
        glVertex2f(0.5,0.0);
    glEnd();

    glFlush();

}

void init(){

    glClearColor(0.0,0.0,0.0,1.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-1,1,-1,1);

}



int main(int argc, char** argv){

    glutInit( &argc, argv);
    glutInitDisplayMode( GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1000,1000);
    glutCreateWindow("simple line");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;

}