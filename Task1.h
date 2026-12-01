#ifndef TASK1_H
#define TASK1_H

/* Pixel (row, col), channel c is at data[(row * width + col) * channels + c] */
typedef struct {
    int width;
    int height;
    int channels;
    unsigned char *data;
} Image;

/* Applies a size x size kernel to the image. */
void convolve(const Image *in, Image *out, const double *kernel, int size);

/* Task 1.1: low pass filter (blur), every kernel value = 1/(size*size) */
void lowPassFilter(const Image *in, Image *out, int size);

/* Task 1.2: high pass filter (sharpening / edge detection) */
void highPassFilter(const Image *in, Image *out, int size);

/* Task 1.3: histogram equalization for grayscale images */
void histogramEqualization(const Image *in, Image *out);

void toGrayscale(const Image *in, Image *out);


#endif
