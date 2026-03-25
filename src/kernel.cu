#include "kernel.h"
#include <cuda_runtime.h>
#include <iostream>

__global__ void splitScreenKernel(uint8_t* data, int width, int height, int stride) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= width || y >= height) return;

    // x < width / 2: Original color
    // x >= width / 2: Convert to Grayscale
    if (x <= width / 2) {
        // Assuming RGBA format
        int pixel_idx = y * stride + x * 4;
        
        uint8_t r = data[pixel_idx];
        uint8_t g = data[pixel_idx + 1];
        uint8_t b = data[pixel_idx + 2];
        
        // Standard luminance formula
        uint8_t gray = (uint8_t)(0.299f * r + 0.587f * g + 0.114f * b);
        
        data[pixel_idx] = gray;
        data[pixel_idx + 1] = gray;
        data[pixel_idx + 2] = gray;
        // Keep alpha channel intact
    }
}

void launch_split_screen_kernel(uint8_t* d_data, int width, int height, int stride) {
    dim3 blockSize(16, 16);
    dim3 gridSize((width + blockSize.x - 1) / blockSize.x, 
                  (height + blockSize.y - 1) / blockSize.y);

    splitScreenKernel<<<gridSize, blockSize>>>(d_data, width, height, stride);
    
    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess) {
        std::cerr << "CUDA kernel failed: " << cudaGetErrorString(err) << std::endl;
    }
}
