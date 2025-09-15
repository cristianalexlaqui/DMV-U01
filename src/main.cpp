// main.cpp - Version Avance (solo recta directa)
// Autor: Cristian Alex Laqui Alferez

#include <GL/freeglut.h>
#include <vector>
#include <stack>
#include <string>
#include <iostream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include "common.h"
#include "linea.h"

int WIN_W = 800;
int WIN_H = 600;

bool showGrid = true;
bool showAxes = true;

enum AlgType { LINE_DIRECT };
struct Shape {
    AlgType type;
    Color color;
    int thickness;
    std::vector<std::pair<int,int>> pts;
};

std::vector<Shape> shapes;
Color currentColor = {0,0,0};
int currentThickness = 1;
bool awaitingSecond = false;
std::pair<int,int> firstPoint;
int mouseXw=0, mouseYw=0;

// helpers
void displayGrid(){
    if(!showGrid) return;
    glColor3ub(220,220,220);
    glBegin(GL_LINES);
    for(int x=0;x<=WIN_W;x+=25){ glVertex2i(x,0); glVertex2i(x,WIN_H); }
    for(int y=0;y<=WIN_H;y+=25){ glVertex2i(0,y); glVertex2i(WIN_W,y); }
    glEnd();
}
void displayAxes(){
    if(!showAxes) return;
    glColor3ub(150,150,150);
    glBegin(GL_LINES);
    glVertex2i(0, WIN_H/2); glVertex2i(WIN_W, WIN_H/2);
    glVertex2i(WIN_W/2, 0); glVertex2i(WIN_W/2, WIN_H);
    glEnd();
}

void display(){
    glClearColor(1,1,1,1);
    glClear(GL_COLOR_BUFFER_BIT);
    displayGrid();
    displayAxes();
    for(const auto &s : shapes){
        if(s.type==LINE_DIRECT && s.pts.size()>=2)
            drawLineDirect(s.pts[0].first, s.pts[0].second, s.pts[1].first, s.pts[1].second, s.color, s.thickness);
    }
    if(awaitingSecond){
        drawLineDirect(firstPoint.first, firstPoint.second, mouseXw, mouseYw, {200,0,0}, currentThickness);
    }
    glutSwapBuffers();
}

void reshape(int w,int h){
    WIN_W=w; WIN_H=h;
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, WIN_W, 0, WIN_H, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void passiveMotion(int x,int y){
    mouseXw = x;
    mouseYw = WIN_H - y;
    glutPostRedisplay();
}

void mouseClick(int button,int state,int x,int y){
    if(button == GLUT_LEFT_BUTTON && state==GLUT_DOWN){
        int wx=x, wy=WIN_H-y;
        if(!awaitingSecond){
            firstPoint={wx,wy};
            awaitingSecond=true;
        } else {
            Shape s;
            s.type=LINE_DIRECT;
            s.color=currentColor;
            s.thickness=currentThickness;
            s.pts.push_back(firstPoint);
            s.pts.push_back({wx,wy});
            shapes.push_back(s);
            awaitingSecond=false;
        }
        glutPostRedisplay();
    }
}

void keyPress(unsigned char key,int x,int y){
    switch(std::toupper(key)){
        case 'G': showGrid=!showGrid; break;
        case 'E': showAxes=!showAxes; break;
        case 'C': shapes.clear(); break;
        case 27: exit(0); break;
    }
    glutPostRedisplay();
}

// menu simple
void menuSelect(int option){
    switch(option){
        case 1: currentColor={0,0,0}; break;
        case 2: currentColor={255,0,0}; break;
    }
    glutPostRedisplay();
}

void createMenus(){
    int menuColor = glutCreateMenu(menuSelect);
    glutAddMenuEntry("Negro",1);
    glutAddMenuEntry("Rojo",2);
    glutCreateMenu(menuSelect);
    glutAddSubMenu("Color",menuColor);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

int main(int argc,char**argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGBA);
    glutInitWindowSize(WIN_W,WIN_H);
    glutCreateWindow("Proyecto Unidad - Avance (Solo Linea Directa)");
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutPassiveMotionFunc(passiveMotion);
    glutMouseFunc(mouseClick);
    glutKeyboardFunc(keyPress);
    createMenus();
    glutMainLoop();
    return 0;
}
