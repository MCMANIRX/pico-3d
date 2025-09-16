#include "Rasterizer.h"
extern "C"{
    #include "vga/pico_vga.h"
    #include "vga/framebuffer.h"
}
   int Rasterizer::drawWireFrame(Mesh m, float scale){


                for(int i = 0; i < m.faces.size(); i+=3){
            drawLine(
                m.verts[m.faces[i+0]].pos.x * WIDTH * scale,
                m.verts[m.faces[i+0]].pos.y * HEIGHT * scale,
                m.verts[m.faces[i+1]].pos.x * WIDTH * scale,
                m.verts[m.faces[i+1]].pos.y * HEIGHT * scale
                    );
            drawLine(
                m.verts[m.faces[i+1]].pos.x * WIDTH * scale,
                m.verts[m.faces[i+1]].pos.y * HEIGHT * scale,
                m.verts[m.faces[i+2]].pos.x * WIDTH * scale,
                m.verts[m.faces[i+2]].pos.y * HEIGHT * scale
                    );
            drawLine(
                m.verts[m.faces[i+2]].pos.x * WIDTH * scale,
                m.verts[m.faces[i+2]].pos.y * HEIGHT * scale,
                m.verts[m.faces[i+0]].pos.x * WIDTH * scale,
                m.verts[m.faces[i+0]].pos.y * HEIGHT * scale
            );
        }

        return 0;


}