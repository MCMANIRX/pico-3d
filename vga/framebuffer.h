
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#ifndef FBUF_H
#define FBUF_H

#define HEIGHT 480
#define WIDTH 640
#define SIZE 153600

struct framebuffer
{
    unsigned char pixels[SIZE];
    
    bool isReady;
    struct framebuffer * next;
};




#endif