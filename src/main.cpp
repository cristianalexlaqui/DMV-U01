// main.cpp
// Proyecto DMV - Unidad 01
// Autor: Cristian Alex Laqui Alferez
// Docente: Hugo Manuel Barraza Vizcarra
// Universidad Privada de Tacna

#include <GL/freeglut.h>
#include <vector>
#include <stack>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "linea.h"
#include "circulo.h"
#include "elipse.h"
#include <cmath>
#include <algorithm>
#include "common.h"



int WIN_W = 1000;
int WIN_H = 700;

bool showGrid = true;
bool showAxes = true;
bool showCoords = true;

enum AlgType { NONE, LINE_DIRECT, LINE_DDA, CIRCLE_MP, ELLIPSE_MP };
struct Shape {
    AlgType type;
    Color color;
    int thickness;
    std::vector<std::pair<int,int>> pts;
};

std::vector<Shape> shapes;
std::stack<Shape> undoStack;
std::stack<Shape> redoStack;

AlgType currentAlg = LINE_DIRECT;
Color currentColor = {0,0,0};
int currentThickness = 1;

bool awaitingSecond = false;
std::pair<int,int> firstPoint;

int mouseXw=0, mouseYw=0;

void drawAllShapes();
void createMenus();
void exportPPM(const std::string &fname);


void renderBitmapString(float x, float y, void *font, const std::string &s){
    glRasterPos2f(x,y);
    for(char c : s) glutBitmapCharacter(font, c);
}

void displayGrid(){
    if(!showGrid) return;
    glColor3ub(220,220,220);
    glBegin(GL_LINES);
    int step = 25;
    for(int x=0;x<=WIN_W;x+=step){ glVertex2i(x,0); glVertex2i(x,WIN_H); }
    for(int y=0;y<=WIN_H;y+=step){ glVertex2i(0,y); glVertex2i(WIN_W,y); }
    glEnd();
}

void displayAxes(){
    if(!showAxes) return;
    glLineWidth(1.0f);
    glColor3ub(140,140,140);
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

    drawAllShapes();

    if(awaitingSecond){
        Shape preview;
        preview.type = currentAlg;
        preview.color = currentColor;
        preview.thickness = currentThickness;
        preview.pts.push_back(firstPoint);
        preview.pts.push_back({mouseXw, mouseYw});
        Color old = currentColor;
        Color light = {(old.r+255)/2, (old.g+255)/2, (old.b+255)/2};
        preview.color = light;
        switch(preview.type){
            case LINE_DIRECT: drawLineDirect(preview.pts[0].first, preview.pts[0].second, preview.pts[1].first, preview.pts[1].second, preview.color, preview.thickness); break;
            case LINE_DDA:    drawLineDDA(preview.pts[0].first, preview.pts[0].second, preview.pts[1].first, preview.pts[1].second, preview.color, preview.thickness); break;
            case CIRCLE_MP: {
                int xc = preview.pts[0].first, yc = preview.pts[0].second;
                int xr = preview.pts[1].first, yr = preview.pts[1].second;
                int r = (int)std::round(std::sqrt((xr-xc)*(xr-xc) + (yr-yc)*(yr-yc)));
                drawCircleMidpoint(xc,yc,r,preview.color,preview.thickness);
                break;
            }
            case ELLIPSE_MP: {
                int xc = preview.pts[0].first, yc = preview.pts[0].second;
                int ex = preview.pts[1].first, ey = preview.pts[1].second;
                int rx = std::abs(ex - xc);
                int ry = std::abs(ey - yc);
                if(rx>0 && ry>0) drawEllipseMidpoint(xc,yc,rx,ry,preview.color,preview.thickness);
                break;
            }
            default: break;
        }
    }

    if(showCoords){
        std::ostringstream ss;
        ss << "x: " << mouseXw << "  y: " << mouseYw;
        glColor3ub(0,0,0);
        renderBitmapString(10, WIN_H - 18, GLUT_BITMAP_HELVETICA_12, ss.str());
    }

    glutSwapBuffers();
}

void reshape(int w,int h){
    WIN_W = w; WIN_H = h;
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
    if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN){
        int wx = x;
        int wy = WIN_H - y;
        if(!awaitingSecond){
            firstPoint = {wx,wy};
            awaitingSecond = true;
        } else {
            Shape s;
            s.type = currentAlg;
            s.color = currentColor;
            s.thickness = currentThickness;
            s.pts.push_back(firstPoint);
            s.pts.push_back({wx,wy});
            shapes.push_back(s);
            undoStack.push(s);
            while(!redoStack.empty()) redoStack.pop();
            awaitingSecond = false;
        }
        glutPostRedisplay();
    }
}

void keyPress(unsigned char key, int x, int y){
    switch(std::toupper(key)){
        case 'G': showGrid = !showGrid; break;
        case 'E': showAxes = !showAxes; break;
        case 'C': shapes.clear(); while(!undoStack.empty()) undoStack.pop(); while(!redoStack.empty()) redoStack.pop(); break;
        case 'S': exportPPM("export.ppm"); std::cout << "Exportado export.ppm\n"; break;
        case 'Z': {
            if(!undoStack.empty()){
                Shape s = undoStack.top(); undoStack.pop();
                for(auto it = shapes.rbegin(); it!=shapes.rend(); ++it){
                    if(it->type==s.type && it->pts==s.pts){
                        shapes.erase(std::next(it).base());
                        break;
                    }
                }
                redoStack.push(s);
            }
            break;
        }
        case 'Y': {
            if(!redoStack.empty()){
                Shape s = redoStack.top(); redoStack.pop();
                shapes.push_back(s);
                undoStack.push(s);
            }
            break;
        }
        case 27: exit(0); break;
        default: break;
    }
    glutPostRedisplay();
}

void menuSelect(int option){
    switch(option){
        case 1: currentAlg = LINE_DIRECT; break;
        case 2: currentAlg = LINE_DDA; break;
        case 3: currentAlg = CIRCLE_MP; break;
        case 4: currentAlg = ELLIPSE_MP; break;
        case 10: currentColor = {0,0,0}; break;
        case 11: currentColor = {255,0,0}; break;
        case 12: currentColor = {0,255,0}; break;
        case 13: currentColor = {0,0,255}; break;
        case 20: currentThickness = 1; break;
        case 21: currentThickness = 2; break;
        case 22: currentThickness = 3; break;
        case 23: currentThickness = 5; break;
        case 30: showGrid = !showGrid; break;
        case 31: showAxes = !showAxes; break;
        case 40: shapes.clear(); while(!undoStack.empty()) undoStack.pop(); while(!redoStack.empty()) redoStack.pop(); break;
        case 41: if(!shapes.empty()){ undoStack.push(shapes.back()); shapes.pop_back(); } break;
        case 50: exportPPM("export.ppm"); std::cout << "Exportado export.ppm\n"; break;
        default: break;
    }
    awaitingSecond = false;
    glutPostRedisplay();
}

void createMenus(){
    int menuDraw = glutCreateMenu(menuSelect);
    glutAddMenuEntry("Recta (Directo)", 1);
    glutAddMenuEntry("Recta (ADD/DDA)", 2);
    glutAddMenuEntry("Círculo (Punto Medio)", 3);
    glutAddMenuEntry("Elipse (Punto Medio)", 4);

    int menuColor = glutCreateMenu(menuSelect);
    glutAddMenuEntry("Negro", 10);
    glutAddMenuEntry("Rojo", 11);
    glutAddMenuEntry("Verde", 12);
    glutAddMenuEntry("Azul", 13);

    int menuTh = glutCreateMenu(menuSelect);
    glutAddMenuEntry("1 px", 20);
    glutAddMenuEntry("2 px", 21);
    glutAddMenuEntry("3 px", 22);
    glutAddMenuEntry("5 px", 23);

    int menuView = glutCreateMenu(menuSelect);
    glutAddMenuEntry("Mostrar/Ocultar cuadrícula", 30);
    glutAddMenuEntry("Mostrar/Ocultar ejes", 31);

    int menuTools = glutCreateMenu(menuSelect);
    glutAddMenuEntry("Limpiar lienzo", 40);
    glutAddMenuEntry("Borrar última figura", 41);
    glutAddMenuEntry("Exportar imagen (PPM)", 50);

    int mainMenu = glutCreateMenu(menuSelect);
    glutAddSubMenu("Dibujo", menuDraw);
    glutAddSubMenu("Color", menuColor);
    glutAddSubMenu("Grosor", menuTh);
    glutAddSubMenu("Vista", menuView);
    glutAddSubMenu("Herramientas", menuTools);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

void initGL(){
    glPointSize(1.0f);
    glEnable(GL_POINT_SMOOTH);
    glShadeModel(GL_FLAT);
}

void drawAllShapes(){
    for(const auto &s : shapes){
        switch(s.type){
            case LINE_DIRECT:
                if(s.pts.size()>=2)
                    drawLineDirect(s.pts[0].first, s.pts[0].second, s.pts[1].first, s.pts[1].second, s.color, s.thickness);
                break;
            case LINE_DDA:
                if(s.pts.size()>=2)
                    drawLineDDA(s.pts[0].first, s.pts[0].second, s.pts[1].first, s.pts[1].second, s.color, s.thickness);
                break;
            case CIRCLE_MP:
                if(s.pts.size()>=2){
                    int xc = s.pts[0].first, yc = s.pts[0].second;
                    int xr = s.pts[1].first, yr = s.pts[1].second;
                    int r = (int)std::round(std::sqrt((xr-xc)*(xr-xc) + (yr-yc)*(yr-yc)));
                    drawCircleMidpoint(xc,yc,r,s.color,s.thickness);
                }
                break;
            case ELLIPSE_MP:
                if(s.pts.size()>=2){
                    int xc = s.pts[0].first, yc = s.pts[0].second;
                    int ex = s.pts[1].first, ey = s.pts[1].second;
                    int rx = std::abs(ex - xc);
                    int ry = std::abs(ey - yc);
                    if(rx>0 && ry>0) drawEllipseMidpoint(xc,yc,rx,ry,s.color,s.thickness);
                }
                break;
            default: break;
        }
    }
}

void exportPPM(const std::string &fname){
    std::vector<unsigned char> pixels(WIN_W * WIN_H * 3);
    glReadPixels(0,0,WIN_W,WIN_H,GL_RGB,GL_UNSIGNED_BYTE,pixels.data());
    std::ofstream ofs(fname, std::ios::binary);
    ofs << "P6\n" << WIN_W << " " << WIN_H << "\n255\n";
    for(int row = WIN_H-1; row>=0; --row){
        int offset = row * WIN_W * 3;
        ofs.write((char*)&pixels[offset], WIN_W*3);
    }
    ofs.close();
}

int main(int argc, char** argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(WIN_W, WIN_H);
    glutCreateWindow("DMV - Proyecto U01 - Cristian Laqui");
    initGL();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutPassiveMotionFunc(passiveMotion);
    glutMouseFunc(mouseClick);
    glutKeyboardFunc(keyPress);
    createMenus();
    glutMainLoop();
    return 0;
}
