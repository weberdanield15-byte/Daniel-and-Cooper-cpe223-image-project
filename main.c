#include <stdio.h>
#include <stdlib.h>
#include "image_io.h"
#include "Task1.h"
#include "Task2.h"

/* Bridge: loads a 2D grayscale image using professor's readImage() into an Image struct */
static int loadImage(const char *filename, Image *img)
{
    static unsigned char buf[MAX_HEIGHT][MAX_WIDTH];

    if (!readImage(filename, buf, &img->width, &img->height)) {
        return 0;
    }

    img->channels = 1;
    img->data = malloc(img->width * img->height);
    if (img->data == NULL) {
        return 0;
    }

    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            img->data[r * img->width + c] = buf[r][c];
        }
    }
    return 1;
}

/* Bridge: saves an Image struct using professor's writeImage() */
static int saveImage(const char *filename, const Image *img)
{
    static unsigned char buf[MAX_HEIGHT][MAX_WIDTH];

    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            buf[r][c] = img->data[r * img->width + c];
        }
    }
    return writeImage(filename, buf, img->width, img->height);
}

int main(void)
{
    /* Task 1.1: Low pass filter */
    Image cat, blurred;
    int size;

    if (!loadImage("images/cat.jpg", &cat)) {
        printf("Could not read images/cat.jpg\n");
        return 1;
    }

    blurred.width = cat.width;
    blurred.height = cat.height;
    blurred.channels = cat.channels;
    blurred.data = malloc(cat.width * cat.height * cat.channels);

    printf("Enter kernel size (odd, e.g. 3): ");
    scanf("%d", &size);
    lowPassFilter(&cat, &blurred, size);
    saveImage("output/lowpass.png", &blurred);
    printf("Low pass image saved to output/lowpass.png\n");

    /* Task 1.2: High pass filter */
    Image sharpened;

    sharpened.width = cat.width;
    sharpened.height = cat.height;
    sharpened.channels = cat.channels;
    sharpened.data = malloc(cat.width * cat.height * cat.channels);

    highPassFilter(&cat, &sharpened);
    saveImage("output/highpass.png", &sharpened);
    printf("High pass image saved to output/highpass.png\n");

    /* Task 1.3: Histogram equalization */
    Image moon, gray, equalized;

    if (!loadImage("images/moon.png", &moon)) {
        printf("Could not read images/moon.png\n");
        free(cat.data);
        free(blurred.data);
        free(sharpened.data);
        return 1;
    }

    gray.width = equalized.width = moon.width;
    gray.height = equalized.height = moon.height;
    gray.channels = equalized.channels = 1;
    gray.data = malloc(moon.width * moon.height);
    equalized.data = malloc(moon.width * moon.height);

    toGrayscale(&moon, &gray);
    histogramEqualization(&gray, &equalized);
    saveImage("output/gray.png", &gray);
    saveImage("output/equalized.png", &equalized);
    printf("Equalized image saved to output/equalized.png\n");

    /* Task 2: K-Means segmentation */
    Image coins, segmented;
    int k;

    if (!loadImage("images/coins.jpg", &coins)) {
        printf("Could not read images/coins.jpg\n");
        free(cat.data);
        free(blurred.data);
        free(sharpened.data);
        free(moon.data);
        free(gray.data);
        free(equalized.data);
        return 1;
    }

    segmented.width = coins.width;
    segmented.height = coins.height;
    segmented.channels = coins.channels;
    segmented.data = malloc(coins.width * coins.height * coins.channels);

    printf("Enter number of clusters k (e.g. 2 or 3): ");
    scanf("%d", &k);
    kMeansSegmentation(&coins, &segmented, k, 50);
    saveImage("output/kmeans.png", &segmented);
    printf("Segmented image saved to output/kmeans.png\n");

    /* free memory */
    free(cat.data);
    free(blurred.data);
    free(sharpened.data);
    free(moon.data);
    free(gray.data);
    free(equalized.data);
    free(coins.data);
    free(segmented.data);
    return 0;
}
