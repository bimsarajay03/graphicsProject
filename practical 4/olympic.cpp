 #ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <math.h>



void display(){

    glClear(GL_COLOR_BUFFER_BIT);
    float radius = 0.3;
    glLineWidth(5.0);   // Thickness = 5 pixels

    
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
    
    //blue
    glColor3f(0,0,1.0);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 360; i++){
            float theta = i*3.14159/180;
            glVertex2f(radius*cos(theta)-0.61,radius*sin(theta)+0.25);
        }
    glEnd();

     //black
    glColor3f(0.0,0.0,0.0);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 360; i++){
            float theta = i*3.14159/180;
            glVertex2f(radius*cos(theta),radius*sin(theta)+0.25);
        }
    glEnd();

     //red
    glColor3f(1.0,0,0);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 360; i++){
            float theta = i*3.14159/180;
            glVertex2f(radius*cos(theta)+0.61,radius*sin(theta)+0.25);
        }
    glEnd();


    //bottom row
     //black
    glColor3f(1.0,1.0,0.0);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 360; i++){
            float theta = i*3.14159/180;
            glVertex2f(radius*cos(theta)-0.305,radius*sin(theta)-0.20);
        }
    glEnd();

     //red
    glColor3f(0.0,1.0,0);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 360; i++){
            float theta = i*3.14159/180;
            glVertex2f(radius*cos(theta)+0.305,radius*sin(theta)-0.20);
        }
    glEnd();
    glFlush();

}




void init(){

    glClearColor(1.0, 1.0, 1.0, 1.0); //white window
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-1,1,-1,1);

}



int main(int argv, char** argc){

    glutInit(&argv, argc);      //initialize glut library
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1000,1000);
    glutCreateWindow("olympic");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;

}