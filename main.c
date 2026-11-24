#include <stdio.h>
#include <stdlib.h>
#include "image_io.h"
#include "Task1.h"

int main(void)
{
    /* Task 1.1: Low pass filter */
    Image cat, blurred;
    int size;

    cat.data = readImage("images/cat.jpg", &cat.width, &cat.height, &cat.channels);
    if (cat.data == NULL) {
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
    writeImage("output/lowpass.png", blurred.data, blurred.width, blurred.height, blurred.channels);
    printf("Low pass image saved to output/lowpass.png\n");

    /* Task 1.3: Histogram equalization */
    Image moon, gray, equalized;

    moon.data = readImage("images/moon.png", &moon.width, &moon.height, &moon.channels);
    if (moon.data == NULL) {
        printf("Could not read images/moon.png\n");
        return 1;
    }

    gray.width = equalized.width = moon.width;
    gray.height = equalized.height = moon.height;
    gray.channels = equalized.channels = 1;
    gray.data = malloc(moon.width * moon.height);
    equalized.data = malloc(moon.width * moon.height);

    toGrayscale(&moon, &gray);
    histogramEqualization(&gray, &equalized);
    writeImage("output/gray.png", gray.data, gray.width, gray.height, 1);
    writeImage("output/equalized.png", equalized.data, equalized.width, equalized.height, 1);
    printf("Equalized image saved to output/equalized.png\n");

    /* free memory  */
    free(cat.data);
    free(blurred.data);
    free(moon.data);
    free(gray.data);
    free(equalized.data);
    return 0;
}
