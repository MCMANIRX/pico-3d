#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/dma.h"
#include "hardware/pio.h"
#include "hardware/timer.h"
#include "hardware/clocks.h"

#include "hsync.pio.h"
#include "vsync.pio.h"
#include "rgb.pio.h"


#define HSYNC 16   
#define VSYNC 17
#define BASE_COLOR 18

#define FRONT_PORCH 16 
#define BACK_PORCH 48

#define H_ACTIVE   655    
#define V_ACTIVE   479   
#define RGB_ACTIVE 319  


struct rect {
    int x,y,w,h;
};




void fill_framebuffer(uint8_t color);
void drawRect(struct rect *r);
void writePixel(int x, int y, uint8_t byte);
void drawLine(float x1, float y1, float x2, float y2);

int c_main();