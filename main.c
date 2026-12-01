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

/* Clears any leftover characters from stdin after scanf() to prevent infinite loops on bad input */
static void clearBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/*
 * Interactive menu loop with input validation (added to meet project requirements).
 * Wraps each image-processing task so the user can choose which task to run
 * repeatedly without modifying the underlying Task 1 and Task 2 functions.
 */
int main(void)
{
    int choice;

    do {
        /* Display menu options */
        printf("\n Image Processing Menu \n");
        printf("1. Task 1.1: Low Pass Filter (Blur)\n");
        printf("2. Task 1.2: High Pass Filter (Edge Detection)\n");
        printf("3. Task 1.3: Histogram Equalization\n");
        printf("4. Task 2:   K-Means Segmentation\n");
        printf("0. Exit\n");
        printf("Enter choice (0-4): ");

        /* Validate menu selection: must be an integer between 0 and 4 */
        if (scanf("%d", &choice) != 1 || choice < 0 || choice > 4) {
            printf("Invalid choice. Please enter a number from 0 to 4.\n");
            clearBuffer();
            choice = -1;
            continue;
        }
        clearBuffer();

        if (choice == 1) {
            /* Task 1.1: Low pass filter */
            Image cat, blurred;
            int size;

            if (!loadImage("images/cat.jpg", &cat)) {
                printf("Could not read images/cat.jpg\n");
                continue;
            }

            blurred.width = cat.width;
            blurred.height = cat.height;
            blurred.channels = cat.channels;
            blurred.data = malloc((size_t)cat.width * cat.height * cat.channels);
            if (blurred.data == NULL) {
                printf("Memory allocation failed.\n");
                free(cat.data);
                continue;
            }

            /* Validate kernel size: must be an odd integer between 3 and 31 */
            while (1) {
                printf("Enter odd kernel size (3-31, e.g. 3): ");
                if (scanf("%d", &size) == 1 && size >= 3 && size <= 31 && size % 2 == 1) {
                    clearBuffer();
                    break;
                }
                printf("Invalid size. Enter an odd number from 3 to 31.\n");
                clearBuffer();
            }

            lowPassFilter(&cat, &blurred, size);
            saveImage("output/lowpass.png", &blurred);
            printf("Low pass image saved to output/lowpass.png\n");

            free(cat.data);
            free(blurred.data);

        } else if (choice == 2) {
            /* Task 1.2: High pass filter */
            Image cat, sharpened;
            int size;
            if (!loadImage("images/cat.jpg", &cat)) {
                printf("Could not read images/cat.jpg\n");
                continue;
            }

            sharpened.width = cat.width;
            sharpened.height = cat.height;
            sharpened.channels = cat.channels;
            sharpened.data = malloc((size_t)cat.width * cat.height * cat.channels);
            if (sharpened.data == NULL) {
                printf("Memory allocation failed.\n");
                free(cat.data);
                continue;
            }
            while (1) {
                printf("Enter odd kernel size (3-31, e.g. 3 or 5): ");
                if (scanf("%d", &size) == 1 && size >= 3 && size <= 31 && size % 2 == 1) {
                clearBuffer();
                break;
                      }
    printf("Invalid size. Enter an odd number from 3 to 31.\n");
    clearBuffer();
}
        highPassFilter(&cat, &sharpened, size);
            saveImage("output/highpass.png", &sharpened);
            printf("High pass image saved to output/highpass.png\n");

            free(cat.data);
            free(sharpened.data);

        } else if (choice == 3) {
            /* Task 1.3: Histogram equalization */
            Image moon, gray, equalized;

            if (!loadImage("images/moon.png", &moon)) {
                printf("Could not read images/moon.png\n");
                continue;
            }

            gray.width = equalized.width = moon.width;
            gray.height = equalized.height = moon.height;
            gray.channels = equalized.channels = 1;
            gray.data = malloc((size_t)moon.width * moon.height);
            equalized.data = malloc((size_t)moon.width * moon.height);
            if (gray.data == NULL || equalized.data == NULL) {
                printf("Memory allocation failed.\n");
                free(moon.data);
                free(gray.data);
                free(equalized.data);
                continue;
            }

            toGrayscale(&moon, &gray);
            histogramEqualization(&gray, &equalized);
            saveImage("output/gray.png", &gray);
            saveImage("output/equalized.png", &equalized);
            printf("Equalized image saved to output/equalized.png\n");

            free(moon.data);
            free(gray.data);
            free(equalized.data);

        } else if (choice == 4) {
            /* Task 2: K-Means segmentation */
            Image coins, segmented;
            int k;

            if (!loadImage("images/coins.jpg", &coins)) {
                printf("Could not read images/coins.jpg\n");
                continue;
            }

            segmented.width = coins.width;
            segmented.height = coins.height;
            segmented.channels = coins.channels;
            segmented.data = malloc((size_t)coins.width * coins.height * coins.channels);
            if (segmented.data == NULL) {
                printf("Memory allocation failed.\n");
                free(coins.data);
                continue;
            }

            /* Validate cluster count k: must be an integer between 1 and MAX_K */
            while (1) {
                printf("Enter number of clusters k (1-%d, e.g. 2 or 3): ", MAX_K);
                if (scanf("%d", &k) == 1 && k >= 1 && k <= MAX_K) {
                    clearBuffer();
                    break;
                }
                printf("Invalid k. Enter a number from 1 to %d.\n", MAX_K);
                clearBuffer();
            }

            kMeansSegmentation(&coins, &segmented, k, 50);
            saveImage("output/kmeans.png", &segmented);
            printf("Segmented image saved to output/kmeans.png\n");

            free(coins.data);
            free(segmented.data);
        }

    } while (choice != 0);

    printf("Exiting program.\n");
    return 0;
}
