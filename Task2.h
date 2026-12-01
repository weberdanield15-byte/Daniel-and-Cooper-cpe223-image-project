#ifndef TASK2_H
#define TASK2_H

#include "Task1.h"     /* for the Image struct */

#define MAX_K 10       /* most clusters allowed */

/* Task 2: K-Means segmentation.
 * Groups the pixels into k clusters and replaces each pixel
 * with the average value of its cluster.
 * Stops when no pixel changes cluster, or after maxIterations. */
void kMeansSegmentation(const Image *in, Image *out, int k, int maxIterations);

/* Bonus #1: chooses k automatically with the Elbow Method.
 * Tries k = 1 to maxK and returns the k at the "elbow". */
int chooseKElbow(const Image *in, int maxK, int maxIterations);

#endif
