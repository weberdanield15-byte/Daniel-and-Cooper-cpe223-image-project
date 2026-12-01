#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "Task2.h"

/* Task 2: K-Means
 * Runs K-Means and fills in cluster[] (one label per pixel) and center[].
 * Returns the SSE: the sum of squared distances from each pixel to its
 * cluster center (smaller = tighter clusters).
 * If show is 1, it prints each iteration.
 *
 * 1. Pick k starting centers (spread evenly from dark to bright)
 * 2. Assign each pixel to the closest center
 * 3. Move each center to the average of the pixels assigned to it
 * 4. Repeat steps 2 and 3 until no pixel changes cluster (or maxIterations) */
static double runKMeans(const Image *in, int k, int maxIterations,
                        int *cluster, double center[MAX_K][4], int show)
{
    int total = in->width * in->height;
    int ch = in->channels;
    double sum[MAX_K][4];
    int    count[MAX_K];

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
        for (int j = 0; j < k; j++) {
            if (count[j] > 0) {
                for (int c = 0; c < ch; c++)
                    center[j][c] = sum[j][c] / count[j];
            } else {
                /* empty cluster: move its center to the pixel that is
                   farthest from its own center, so it gets used */
                int far = 0;
                double farDist = -1;
                for (int i = 0; i < total; i++) {
                    double dist = 0;
                    for (int c = 0; c < ch; c++) {
                        double d = in->data[i * ch + c] - center[cluster[i]][c];
                        dist += d * d;
                    }
                    if (dist > farDist) {
                        farDist = dist;
                        far = i;
                    }
                }
                for (int c = 0; c < ch; c++)
                    center[j][c] = in->data[far * ch + c];
                changed++;    /* keep iterating */
            }
        }

        if (show)
            printf("Iteration %d: %d pixels changed cluster\n", iter, changed);

        /* 4. stop when nothing changed */
        if (changed == 0)
            break;
    }

    /* SSE: how far the pixels are from their cluster centers */
    double sse = 0;
    for (int i = 0; i < total; i++)
        for (int c = 0; c < ch; c++) {
            double d = in->data[i * ch + c] - center[cluster[i]][c];
            sse += d * d;
        }
    return sse;
}

/* Task 2: K-Means segmentation
 * Runs K-Means with the chosen k, then:
 * 5. Replace each pixel with the color of its cluster center */
void kMeansSegmentation(const Image *in, Image *out, int k, int maxIterations)
{
    int total = in->width * in->height;
    int ch = in->channels;
    double center[MAX_K][4];
    int    count[MAX_K] = {0};
    int   *cluster = malloc(total * sizeof(int));

    if (k > MAX_K) k = MAX_K;
    if (k < 1) k = 1;

    /* steps 1-4 */
    runKMeans(in, k, maxIterations, cluster, center, 1);

    /* count the pixels in each cluster */
    for (int i = 0; i < total; i++)
        count[cluster[i]]++;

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

/* Bonus #1: Elbow Method
 * 1. Run K-Means for k = 1, 2, and so on, maxK and record the SSE for each
 * 2. SSE always drops as k grows, but after the best k it only drops a little
 * 3. The "elbow" is the k farthest from the straight line joining the first
  and last points of the SSE curve: that is where the curve bends most */
int chooseKElbow(const Image *in, int maxK, int maxIterations)
{
    int total = in->width * in->height;
    double sse[MAX_K + 1];
    double center[MAX_K][4];
    int *cluster = malloc(total * sizeof(int));

    if (maxK > MAX_K) maxK = MAX_K;
    if (maxK < 2) maxK = 2;

    /* 1. SSE for each k */
    printf("Elbow Method:\n  k   SSE\n");
    for (int k = 1; k <= maxK; k++) {
        sse[k] = runKMeans(in, k, maxIterations, cluster, center, 0);
        printf("%3d   %.0f\n", k, sse[k]);
    }

    /* 2-3. find the point farthest from the line (1, sse[1]), (maxK, sse[maxK]) */
    double x1 = 1,    y1 = sse[1];
    double x2 = maxK, y2 = sse[maxK];
    double lineLength = sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
    int bestK = 1;
    double bestDistance = -1;

    for (int k = 1; k <= maxK; k++) {
        double distance = fabs((y2 - y1) * k - (x2 - x1) * sse[k] + x2 * y1 - y2 * x1)
                          / lineLength;
        if (distance > bestDistance) {
            bestDistance = distance;
            bestK = k;
        }
    }

    printf("Elbow found at k = %d\n", bestK);
    free(cluster);
    return bestK;
}
