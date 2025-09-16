

#include "pico_vga.h"
#include <math.h>
#include "framebuffer.h"

struct framebuffer * active_buffer;


struct pio_data {
    uint sm;
    uint offset;
    PIO pio;
    pio_sm_config cfg;
};

    struct pio_data h_pio;
    struct pio_data v_pio;
    struct pio_data c_pio;
    static int machine = 0;

static inline void create_pio(struct pio_data *pio, const struct pio_program *program) {

    pio->offset = pio_add_program(pio->pio, program);

    pio_sm_claim(pio->pio, machine);
    pio->sm = machine++;
}

static inline void pio_cfg() {

    h_pio.pio = pio0;
    v_pio.pio = pio0;
    c_pio.pio = pio0;

    create_pio(&h_pio,&hsync_program);
    create_pio(&v_pio,&vsync_program);
    create_pio(&c_pio,&rgb_program);

    h_pio.cfg = hsync_program_get_default_config(h_pio.offset);
    v_pio.cfg = vsync_program_get_default_config(v_pio.offset);
    c_pio.cfg = rgb_program_get_default_config(c_pio.offset);

    hsync_program_init(h_pio.pio, h_pio.sm, h_pio.offset, HSYNC);
    vsync_program_init(v_pio.pio, v_pio.sm, v_pio.offset, VSYNC);
    rgb_program_init(c_pio.pio, c_pio.sm, c_pio.offset, BASE_COLOR);

    pio_sm_put(h_pio.pio, h_pio.sm, 655); 
    pio_sm_put(v_pio.pio, v_pio.sm, 479); 
    pio_sm_put(c_pio.pio, c_pio.sm, 319); 

    pio_enable_sm_mask_in_sync(pio0, ((1u << 0) | (1u << 1) | (1u << 2)));

}


static inline void dma_cfg() {

    // DMA channels - 0 sends color data, 1 reconfigures and restarts 0
    int rgb_chan_0 = dma_claim_unused_channel(true);
    int rgb_chan_1 = dma_claim_unused_channel(true);

    // change this to true of other DMA channels interfer with video
    #define rgb_high_priority false

    // Channel Zero (sends color data to PIO VGA machine)
    dma_channel_config c0 = dma_channel_get_default_config(rgb_chan_0);  // default configs
    channel_config_set_transfer_data_size(&c0, DMA_SIZE_8);              // 8-bit txfers
    channel_config_set_read_increment(&c0, true);                        // yes read incrementing
    channel_config_set_write_increment(&c0, false);                      // no write incrementing
    channel_config_set_dreq(&c0, DREQ_PIO0_TX2) ;                        // DREQ_PIO0_TX2 pacing (FIFO)
    channel_config_set_chain_to(&c0, rgb_chan_1);                        // chain to other channel
    channel_config_set_high_priority (&c0, rgb_high_priority) ;

    dma_channel_configure(
        rgb_chan_0,                 // Channel to be configured
        &c0,                        // The configuration we just created
        &pio0->txf[c_pio.sm],          // write address (RGB PIO TX FIFO)
        &active_buffer,            // The initial read address (pixel color array)
        SIZE,                    // Number of transfers; in this case each is 1 byte.
        false                       // Don't start immediately.
    );

    // Channel One (reconfigures the first channel)
    dma_channel_config c1 = dma_channel_get_default_config(rgb_chan_1);   // default configs
    channel_config_set_transfer_data_size(&c1, DMA_SIZE_32);              // 32-bit txfers
    channel_config_set_read_increment(&c1, false);                        // no read incrementing
    channel_config_set_write_increment(&c1, false);                       // no write incrementing
    channel_config_set_chain_to(&c1, rgb_chan_0);                         // chain to other channel

    dma_channel_configure(
        rgb_chan_1,                         // Channel to be configured
        &c1,                                // The configuration we just created
        &dma_hw->ch[rgb_chan_0].read_addr,  // Write address (channel 0 read address)
        &active_buffer,                   // Read address (POINTER TO AN ADDRESS)
        1,                                  // Number of transfers, in this case each is 4 byte
        false                               // Don't start immediately.
    );

    /////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////

    // Initialize PIO state machine counters. This passes the information to the state machines
    // that they retrieve in the first 'pull' instructions, before the .wrap_target directive



    // Start the two pio machine IN SYNC
    // Note that the RGB state machine is running at full speed,
    // so synchronization doesn't matter for that one. But, we'll
    // start them all simultaneously anyway.

    // Start DMA channel 0. Once started, the contents of the pixel color array
    // will be continously DMA's to the PIO machines that are driving the screen.
    // To change the contents of the screen, we need only change the contents
    // of that array.
    dma_start_channel_mask((1u << rgb_chan_0)) ;
}





void drawRect(struct rect *r) {
    for(int i = 0; i < r->h; ++i)
        for(int j = 0; j < r->w/2; ++j) 
                active_buffer->pixels[(i+r->y)*320 + j+r->x] = 0;
}

void writePixel(int x, int y, uint8_t px) {

    if(x<0 || x > 640)
        return;
    if(y<0 || y > 480)
        return;

    px&0xf;
    x/=2;
    unsigned char *_px = &active_buffer->pixels[ y * 320 + x ];
    *_px&=0xf0;
    *_px|=px;
    /*

    else if(x > 2){
        px <<= 4;
        x = (x/2) + 1;
        unsigned char *_px = &active_buffer->pixels[ y * 320 + x ];
        *_px = (px & 0xF0) | (*_px & 0x0F);
    }

    else{
        px <<= 4;
        x /=2;
        unsigned char *_px = &active_buffer->pixels[ y * 320 + x ];
        *_px = (px & 0xF0) | (*_px & 0x0F);
    }
*/
    
}


void drawLine(float x1, float y1, float x2, float y2) {

    float xdiff = (x2 - x1);
    float ydiff = (y2 - y1);

    if(xdiff == 0.0f && ydiff == 0.0f) {
        writePixel(x1, y1,0xff);
        return;
    }

    if(fabs(xdiff) > fabs(ydiff)) {

        float xmin, xmax;

        // set xmin to the lower x value given
        // and xmax to the higher value
        if(x1 < x2) {
            xmin = x1;
            xmax = x2;
        } else {
            xmin = x2;
            xmax = x1;
        }

        float slope = ydiff / xdiff;
        for(float x = xmin; x <= xmax; x += 1.0f) {
            float y = y1 + ((x - x1) * slope);
        //    printf("(%.2f,%.2f)\n",x,y);
            writePixel(x, y,0xff);
        }


    } else {
        float ymin, ymax;

        // set ymin to the lower y value given
        // and ymax to the higher value
        if(y1 < y2) {
            ymin = y1;
            ymax = y2;
        } else {
            ymin = y2;
            ymax = y1;
        }

        // draw line in terms of x slope
        float slope = xdiff / ydiff;
        for(float y = ymin; y <= ymax; y += 1.0f) {
            float x = x1 + ((y - y1) * slope);
        //    printf("(%.2f,%.2f)\n",x,y);
            writePixel(x, y,0xff);
        }
    }
}



void fill_framebuffer(uint8_t color) {

    memset(active_buffer->pixels,color,SIZE);

}


void init_framebuffer(struct framebuffer *fbuf) {
    fbuf->isReady = false;
    memset(fbuf->pixels,0,SIZE);
    fbuf->next = NULL;
}

int c_main()
{
    stdio_init_all();


    int32_t clk_freq = clock_get_hz(clk_sys);

    active_buffer = malloc(sizeof(struct framebuffer));
   // active_buffer->next = malloc(sizeof(struct framebuffer));
    init_framebuffer(active_buffer);

   // memset(vga_data_array,0xff,TXCOUNT);
    pio_cfg();
    dma_cfg();

    struct rect r;
    r.x = 40;
    r.y = 40;
    r.w = 40;
    r.h = 40;

    drawRect(&r);



}
