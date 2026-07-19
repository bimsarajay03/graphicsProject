 #ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <math.h>



void display(){

    glClear(GL_COLOR_BUFFER_BIT);
    
    //grid lines
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_LINES);
        // x-axis
        glVertex2f(-1.0, 0.0);
        glVertex2f( 1.0, 0.0);
        // y-axis
        glVertex2f(0.0, -1.0);
        glVertex2f(0.0,  1.0);
    glEnd();
    
    //circle
    glColor3f(1.0,0,0);
    float radius = 0.5;
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 360; i++){
            float theta = i*3.14159/180;
            glVertex2f(radius*cos(theta),radius*sin(theta));
        }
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