#include "Task1.h"

//Task 1.1 Low Pass Filter
void lowPassFilter()
{

}

// Task 1.2 High Pass Filter
void highPassFilter(unsigned char *input, unsigned char *output, int width, int height)
                    //unsigned char nunmbers 0-255 now it will use 1 byte per pixle instead of four
{
    // 3x3 high-pass kernel
    int kernel[3][3] = {
        {  0, -1,  0 },
        { -1,  4, -1 },
        {  0, -1,  0 }
    };

    // TO DO: loop through pixels (y, x) and apply 3x3 kernel with zero padding then try to make for loop
    // TO DO: clamp result 0-255 and save to output
