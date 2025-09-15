// linea.cpp - solo recta directa
#include <GL/freeglut.h>
#include <cmath>
#include <algorithm>
#include "linea.h"

static inline void plotPixel(int x,int y, const Color &c, int thickness){
    glColor3ub(c.r,c.g,c.b);
    glBegin(GL_POINTS);
    glVertex2i(x,y);
    glEnd();
}

// Metodo directo: y = m x + b
void drawLineDirect(int x0,int y0,int x1,int y1, Color col, int thickness){
    if(x0==x1){
        if(y0>y1) std::swap(y0,y1);
        for(int y=y0;y<=y1;++y) plotPixel(x0,y,col,thickness);
        return;
    }
    double dx = x1 - x0;
    double dy = y1 - y0;
    double m = dy/dx;
    if(std::fabs(m) <= 1.0){
        if(x0 > x1){ std::swap(x0,x1); std::swap(y0,y1); }
        for(int x=x0;x<=x1;++x){
            int y = (int)std::round(m*(x - x0) + y0);
            plotPixel(x,y,col,thickness);
        }
    } else {
        if(y0 > y1){ std::swap(x0,x1); std::swap(y0,y1); }
        double invm = dx/dy;
        for(int y=y0;y<=y1;++y){
            int x = (int)std::round(invm*(y - y0) + x0);
            plotPixel(x,y,col,thickness);
        }
    }
}
