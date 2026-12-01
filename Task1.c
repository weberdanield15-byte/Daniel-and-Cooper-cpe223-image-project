
#include <stdlib.h>
#include "Task1.h"

/* Convolution: multiply-and-add each pixel's neighborhood with the kernel.
 * Border pixels use border replication */
void convolve(const Image *in, Image *out, const double *kernel, int size)
{
    int r = size / 2;    /* 3x3 -> 1 */

    for (int row = 0; row < in->height; row++) {
        for (int col = 0; col < in->width; col++) {
            for (int c = 0; c < in->channels; c++) {
                double sum = 0.0;

                for (int i = -r; i <= r; i++) {
                    for (int j = -r; j <= r; j++) {
                        int y = row + i;
                        int x = col + j;

                        /* border replication: use the nearest edge pixel */
                        if (y < 0) y = 0;
                        if (y >= in->height) y = in->height - 1;
                        if (x < 0) x = 0;
                        if (x >= in->width) x = in->width - 1;

                        sum += in->data[(y * in->width + x) * in->channels + c]
                             * kernel[(i + r) * size + (j + r)];
                    }
                }

                /* keep the result in 0-255 */
                if (sum < 0)   sum = 0;
                if (sum > 255) sum = 255;
                out->data[(row * in->width + col) * in->channels + c] =
                    (unsigned char)(sum + 0.5);
            }
        }
    }
}

/* Task 1.1: Low pass filter (blurring)
 * 3x3 low pass kernel
 *     | 1/9  1/9  1/9 |
 *     | 1/9  1/9  1/9 |
 *     | 1/9  1/9  1/9 |
 * Each output pixel is the average of its 3x3 neighborhood.
 * Bonus: works for any odd size, e.g. 5x5 uses 1/25 for every value. */

void lowPassFilter(const Image *in, Image *out, int size)
{
    double *kernel = malloc(size * size * sizeof(double));

    for (int i = 0; i < size * size; i++)
        kernel[i] = 1.0 / (size * size);    /* 3x3 -> 1/9 */

    convolve(in, out, kernel, size);
    free(kernel);
}

/* Task 1.2: High pass filter (sharpening / edge detection)
 * 3x3 high pass kernel:
 *     |  0  -1   0 |
 *     | -1   4  -1 |
 *     |  0  -1   0 |
 */
 /*
 * Bonus: works for any odd kernel size.
 * All outer weights are -1, and the center is (size*size - 1) so weights sum to 0. */

void highPassFilter(const Image *in, Image *out, int size)
{
    int total = size * size;
    double *kernel = malloc((size_t)total * sizeof(double));
    if (kernel == NULL) {
        return;
    }
       for(int i=0; i < total; i++){
       kernel[i] = -1;
}
kernel[total / 2] = (double)(total - 1);

    convolve(in, out, kernel, size);
    free(kernel);
}

void toGrayscale(const Image *in, Image *out)
{
    for (int i = 0; i < in->width * in->height; i++) {
        if (in->channels < 3) {
            out->data[i] = in->data[i * in->channels];   /* already gray */
        } else {
            unsigned char r = in->data[i * in->channels + 0];
            unsigned char g = in->data[i * in->channels + 1];
            unsigned char b = in->data[i * in->channels + 2];
            out->data[i] = (unsigned char)(0.299 * r + 0.587 * g + 0.114 * b + 0.5);
        }
    }
}

/* Task 1.3: Histogram equalization
 * 1. Count the number of pixels at each intensity (0-255)
 * 2. Probability = count / total pixels
 * 3. Cumulative probability = running sum of the probabilities
 * 4. New intensity = cumulative probability * 255, rounded */



void histogramEqualization(const Image *in, Image *out)
{
    int count[256] = {0};
    int newValue[256];
    int total = in->width * in->height;
    double cumulative = 0.0;

    /* 1. count pixels at each intensity */
    for (int i = 0; i < total; i++)
        count[in->data[i]]++;

    /* 2, 3, 4. probability, cumulative probability, new intensity */
    for (int v = 0; v < 256; v++) {
        cumulative += (double)count[v] / total;
        newValue[v] = (int)(cumulative * 255 + 0.5);
    }

    /* replace every pixel with its new intensity */
    for (int i = 0; i < total; i++)
        out->data[i] = (unsigned char)newValue[in->data[i]];
}
