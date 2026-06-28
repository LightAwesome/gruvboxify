#include <fcntl.h>
#include <stdio.h>
#include <sys/fcntl.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define STRIDE 4


typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char b;
} Color;


Color gruvbox_dark[] = {
    {0x24, 0x2a, 0x2d}, // bg
    {0xeb, 0xdb, 0xb2}, // fg
    {0xfb, 0x49, 0x34}, // red
    {0xb8, 0xbb, 0x26}, // green
    {0xfa, 0xbd, 0x2f}, // yellow
    {0x83, 0xa5, 0x98}, // blue
    {0xd3, 0x86, 0x9b}, // purple
    {0x8e, 0xc0, 0x7c}, // aqua
    {0xfe, 0x80, 0x19}  // orange
};


int color_distance_sq(Color a, Color b) {
    int dr = (int)a.r - (int)b.r;
    int dg = (int)a.g - (int)b.g;
    int db = (int)a.b - (int)b.b;

    return dr * dr + dg * dg + db * db;
}

Color nearest_color(Color input, Color *palette, int palette_size) {
    Color best = palette[0];
    int best_distance = color_distance_sq(input, palette[0]);

    for (int i = 1; i < palette_size; i++) {
        int distance = color_distance_sq(input, palette[i]);

        if (distance < best_distance) {
            best_distance = distance;
            best = palette[i];
        }
    }

    return best;
}

int main(int argc, char *argv[]) {
	int width, height;
	int chan, desired_chan;

	if (argc != 3) {
		fprintf(stderr,"Incorrect number of arguments: %d\n", argc -1); 
		return 1;
	}



	if (open(argv[1], O_RDONLY) <= 0) {
		fprintf(stderr,"File not found or error opening: %s\n", argv[1]);
		return 1;
	}
	
	unsigned char* pixels;
	pixels = stbi_load(argv[1], &width, &height, &chan, STRIDE);

	if(!pixels){
		fprintf(stderr,"Failed to load image: %s\n", argv[1]);
		return 1;
	}

	for (int y = 0; y <height; y++) {
		for (int x = 0; x < width; x++) {
			int index = (y*width + x) * STRIDE;
			// int r = pixels[index];
			// int g = pixels[index + 1];
			// int b = pixels[index + 2];
			// int a = pixels[index + 3];
	
			unsigned char r = pixels[index + 0];
			unsigned char g = pixels[index + 1];
			unsigned char b = pixels[index + 2];
			unsigned char a = pixels[index + 3];
			Color original = { r, g, b };

			int palette_size = sizeof(gruvbox_dark) / sizeof(gruvbox_dark[0]);
			Color mapped = nearest_color(original, gruvbox_dark, palette_size);

			pixels[index + 0] = mapped.r;
			pixels[index + 1] = mapped.g;
			pixels[index + 2] = mapped.b;
			pixels[index + 3] = a;

			// unsigned char gray = (unsigned char)( 0.299 * r + 0.587 * g + 0.114 * b);
			// pixels[index + 0] = gray;
			// pixels[index + 1] = gray;
			// pixels[index + 2] = gray;
			// pixels[index + 3] = a;

		}

	}

	int row_len = width * STRIDE;
	int success = stbi_write_png( argv[2], width, height, 4, pixels, row_len);
	
	if (!success) {
		fprintf(stderr,"Failed to write to image: %s\n", argv[2]);
		stbi_image_free(pixels);
		return 1;
	}

	stbi_image_free(pixels);


	return 0;
	

}
