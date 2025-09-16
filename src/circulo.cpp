// circulo.cpp
#include <GL/freeglut.h>
#include <cmath>
#include "circulo.h"

// helper
static inline void plotPixelC(int x,int y, const Color &c, int thickness){
    glColor3ub(c.r,c.g,c.b);
    if(thickness <= 1){ glBegin(GL_POINTS); glVertex2i(x,y); glEnd(); }
    else {
        int t = thickness;
        for(int dx=-t/2; dx<=t/2; ++dx)
            for(int dy=-t/2; dy<=t/2; ++dy){
                glBegin(GL_POINTS); glVertex2i(x+dx,y+dy); glEnd();
            }
    }
}

void drawCircleMidpoint(int xc,int yc,int r, Color col, int thickness){
    if(r <= 0) return;
    int x=0, y=r;
    int d = 1 - r;
    auto plot8 = [&](int px,int py){
        plotPixelC(xc + px, yc + py, col, thickness);
        plotPixelC(xc - px, yc + py, col, thickness);
        plotPixelC(xc + px, yc - py, col, thickness);
        plotPixelC(xc - px, yc - py, col, thickness);
        plotPixelC(xc + py, yc + px, col, thickness);
        plotPixelC(xc - py, yc + px, col, thickness);
        plotPixelC(xc + py, yc - px, col, thickness);
        plotPixelC(xc - py, yc - px, col, thickness);
    };
    plot8(x,y);
    while(x < y){
        x++;
        if(d < 0) d += 2*x + 1;
        else { y--; d += 2*(x - y) + 1; }
        plot8(x,y);
    }
}
