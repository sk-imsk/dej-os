#include <dej/kernel.h>
#include <dej/log.h>

#include <limine.h>

static const char mod[] = "boot";

static uint32_t fb_channel(uint8_t value, uint8_t mask_size, uint8_t mask_shift) {
    uint64_t max = ((uint64_t)1 << mask_size) - 1;
    return (uint32_t)((value * max / 255) << mask_shift);
}

// Build a pixel from 8-bit red, green and blue values following the channel
// layout of the framebuffer.
static uint32_t fb_pixel(struct limine_framebuffer *fb, uint8_t red, uint8_t green, uint8_t blue) {
    return fb_channel(red, fb->red_mask_size, fb->red_mask_shift)
         | fb_channel(green, fb->green_mask_size, fb->green_mask_shift)
         | fb_channel(blue, fb->blue_mask_size, fb->blue_mask_shift);
}



#define LOAD_IMG_W 256
#define LOAD_IMG_H 256

static const uint8_t load_img[] = {
	#embed "loading_screen.bin"
};

struct limine_framebuffer *g_framebuffer = {0};



void HaPrintLoadingScreen(struct limine_framebuffer *framebuffer) {
	g_framebuffer = framebuffer;
    	if (!framebuffer || framebuffer->bpp != 32) {
        	log_error("Hey framebuffer is wrong");
         	return;
     	}

     	const uint8_t bg_r = 0x10;
      	const uint8_t bg_g = 0x10;
       	const uint8_t bg_b = 0x14;

        volatile uint8_t *base = framebuffer->address;
        uint32_t bg = fb_pixel(framebuffer, bg_r, bg_g, bg_b);

        // Fill background using pitch (bytes per row)
        for (uint64_t y = 0; y < framebuffer->height; y++) {
        	volatile uint32_t *row = (volatile uint32_t *)(base + y * framebuffer->pitch);
         	for (uint64_t x = 0; x < framebuffer->width; x++) {
            		row[x] = bg;
          	}
        }

        // Center the logo
        uint64_t ox = (framebuffer->width > LOAD_IMG_W) ? (framebuffer->width - LOAD_IMG_W) / 2 : 0;
        uint64_t oy = (framebuffer->height > LOAD_IMG_H) ? (framebuffer->height - LOAD_IMG_H) / 2 : 0;
        uint64_t draw_w = (framebuffer->width < LOAD_IMG_W) ? framebuffer->width : LOAD_IMG_W;
        uint64_t draw_h = (framebuffer->height < LOAD_IMG_H) ? framebuffer->height : LOAD_IMG_H;

        for (uint64_t y = 0; y < draw_h; y++) {
        	volatile uint32_t *row = (volatile uint32_t *)(base + (oy + y) * framebuffer->pitch);
         	for (uint64_t x = 0; x < draw_w; x++) {
            		size_t i = (y * LOAD_IMG_W + x) * 4;
              		uint8_t r = load_img[i + 0];
                	uint8_t g = load_img[i + 1];
                 	uint8_t b = load_img[i + 2];
                  	uint8_t a = load_img[i + 3];
                   	if (a == 0) {
                    		continue;
                    	}
                    	if (a < 255) {
                     		r = (uint8_t)((r * a + bg_r * (255 - a)) / 255);
                       		g = (uint8_t)((g * a + bg_g * (255 - a)) / 255);
                         	b = (uint8_t)((b * a + bg_b * (255 - a)) / 255);
                     	}
                row[ox + x] = fb_pixel(framebuffer, r, g, b);
          	}
        }
}
