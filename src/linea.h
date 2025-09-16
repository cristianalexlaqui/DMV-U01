// linea.h
#ifndef LINEA_H
#define LINEA_H

#include "common.h"

void drawLineDirect(int x0,int y0,int x1,int y1, Color col, int thickness);
void drawLineDDA(int x0,int y0,int x1,int y1, Color col, int thickness);

#endif
