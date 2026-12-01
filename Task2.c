#include <stdio.h>
#include <stdlib.h>
#include "Task2.h"

/* Task 2: K-Means segmentation
 * 1. Pick k starting centers (spread evenly from dark to bright)
 * 2. Assign each pixel to the closest center
 * 3. Move each center to the average of the pixels assigned to it
 * 4. Repeat steps 2 and 3 until no pixel changes cluster (or maxIterations)
 * 5. Replace each pixel with the color of its cluster center */
void kMeansSegmentation(const Image *in, Image *out, int k, int maxIterations)
{
    int total = in->width * in->height;
    int ch = in->channels;
    double center[MAX_K][4];
    double sum[MAX_K][4];
    int    count[MAX_K] = {0};
    int   *cluster = malloc(total * sizeof(int));

    if (k > MAX_K) k = MAX_K;
    if (k < 1) k = 1;

    /* 1. starting centers: evenly spaced from 0 to 255 */
    for (int j = 0; j < k; j++)
        for (int c = 0; c < ch; c++)
            center[j][c] = (k == 1) ? 128 : 255.0 * j / (k - 1);

    for (int i = 0; i < total; i++)
        cluster[i] = -1;

    for (int iter = 1; iter <= maxIterations; iter++) {
        int changed = 0;

        /* 2. assign each pixel to the closest center */
        for (int i = 0; i < total; i++) {
            int best = 0;
            double bestDist = -1;

            for (int j = 0; j < k; j++) {
                double dist = 0;
                for (int c = 0; c < ch; c++) {
                    double d = in->data[i * ch + c] - center[j][c];
                    dist += d * d;
                }
                if (bestDist < 0 || dist < bestDist) {
                    bestDist = dist;
                    best = j;
                }
            }

            if (cluster[i] != best) {
                cluster[i] = best;
                changed++;
            }
        }

        /* 3. move each center to the average of its pixels */
        for (int j = 0; j < k; j++) {
            count[j] = 0;
            for (int c = 0; c < ch; c++)
                sum[j][c] = 0;
        }
        for (int i = 0; i < total; i++) {
            count[cluster[i]]++;
            for (int c = 0; c < ch; c++)
                sum[cluster[i]][c] += in->data[i * ch + c];
        }
        for (int j = 0; j < k; j++)
            if (count[j] > 0)
                for (int c = 0; c < ch; c++)
                    center[j][c] = sum[j][c] / count[j];

        printf("Iteration %d: %d pixels changed cluster\n", iter, changed);

        /* 4. stop when nothing changed */
        if (changed == 0)
            break;
    }

    /* print the final centers */
    for (int j = 0; j < k; j++) {
        printf("Cluster %d: %d pixels, center =", j, count[j]);
        for (int c = 0; c < ch; c++)
            printf(" %.0f", center[j][c]);
        printf("\n");
    }

    /* 5. replace each pixel with its cluster's center color */
    for (int i = 0; i < total; i++)
        for (int c = 0; c < ch; c++)
            out->data[i * ch + c] = (unsigned char)(center[cluster[i]][c] + 0.5);

    free(cluster);
}
