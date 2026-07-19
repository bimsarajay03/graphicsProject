 #ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif



void display(){

    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1,0,0);

    glBegin(GL_POLYGON);
        glVertex2f(-0.6,-0.3);
        glVertex2f(0.6,-0.3);
        glVertex2f(0.6, 0.3);
        glVertex2f(-0.6, 0.3);
    glEnd();

    glFlush();

}




void init(){

    glClearColor(0.0,0.0,0.0,1.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-1,1,-1,1);

}



int main(int argv, char** argc){

    glutInit(&argv, argc);      //initialize glut library
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1000,1000);
    glutCreateWindow("triangle");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;

}