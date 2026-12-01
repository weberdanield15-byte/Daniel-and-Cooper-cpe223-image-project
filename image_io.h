/*
 * image_io.h - Load and save images (JPG, PNG, BMP, PGM)
 * CPE 223 - Engineering Programming II, Fall 2026
 * Course Project: Image Processing (Engineering Track)
 *
 * Images are stored as grayscale: image[row][col], 0 (black) to 255 (white).
 * Color photos are converted to grayscale automatically when loaded.
 * Declare image arrays static or global - they are too large for the stack:
 *
 *     static unsigned char image[MAX_HEIGHT][MAX_WIDTH];
 */

#ifndef IMAGE_IO_H
#define IMAGE_IO_H

#define MAX_WIDTH  1024
#define MAX_HEIGHT 1024

/* Load a JPG, PNG, BMP or PGM file as grayscale.
 * Stores the size in *width and *height. Returns 1 on success, 0 on failure. */
int readImage(const char *filename, unsigned char image[][MAX_WIDTH],
              int *width, int *height);

/* Save image[][] (width x height) as a grayscale image.
 * The file name's extension picks the format: .png, .jpg or .bmp
 * Returns 1 on success, 0 on failure. */
int writeImage(const char *filename, unsigned char image[][MAX_WIDTH],
               int width, int height);

/* Bonus #2: color (RGB) images */
unsigned char *readImageRGB(const char *filename, int *width, int *height);
int writeImageRGB(const char *filename, const unsigned char *data, int width, int height);

#endif
