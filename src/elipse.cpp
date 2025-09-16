// elipse.cpp
#include <GL/freeglut.h>
#include <cmath>
#include "elipse.h"

// helper
static inline void plotPixelE(int x,int y, const Color &c, int thickness){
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

void drawEllipseMidpoint(int xc,int yc,int rx,int ry, Color col, int thickness){
    if(rx <= 0 || ry <= 0) return;
    int x = 0;
    int y = ry;
    long rx2 = 1L * rx * rx;
    long ry2 = 1L * ry * ry;
    long two_rx2 = 2 * rx2;
    long two_ry2 = 2 * ry2;

    long px = 0;
    long py = two_rx2 * y;

    // Region 1
    long p = (long)std::round(ry2 - (rx2 * ry) + (0.25 * rx2));
    while(px < py){
        plotPixelE(xc + x, yc + y, col, thickness);
        plotPixelE(xc - x, yc + y, col, thickness);
        plotPixelE(xc + x, yc - y, col, thickness);
        plotPixelE(xc - x, yc - y, col, thickness);

        x++;
        px += two_ry2;
        if(p < 0) p += ry2 + px;
        else {
            y--;
            py -= two_rx2;
            p += ry2 + px - py;
        }
    }

    // Region 2
    p = (long)std::round(ry2*(x + 0.5)*(x + 0.5) + rx2*(y-1)*(y-1) - rx2*ry2);
    while(y >= 0){
        plotPixelE(xc + x, yc + y, col, thickness);
        plotPixelE(xc - x, yc + y, col, thickness);
        plotPixelE(xc + x, yc - y, col, thickness);
        plotPixelE(xc - x, yc - y, col, thickness);

        y--;
        py -= two_rx2;
        if(p > 0) p += rx2 - py;
        else {
            x++;
            px += two_ry2;
            p += rx2 - py + px;
        }
    }
}
