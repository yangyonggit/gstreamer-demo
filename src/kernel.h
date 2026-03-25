#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>

void launch_split_screen_kernel(uint8_t* d_data, int width, int height, int stride);

#endif // KERNEL_H
