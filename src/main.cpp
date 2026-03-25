#include <iostream>
#include <gst/gst.h>
#include <cuda_runtime.h>

int main(int argc, char *argv[]) {
    std::cout << "Starting GStreamer + CUDA Demo..." << std::endl;

    // Initialize GStreamer
    gst_init(&argc, &argv);
    std::cout << "GStreamer initialized successfully. Version: " 
              << gst_version_string() << std::endl;

    // Initialize/Query CUDA
    int deviceCount = 0;
    cudaError_t error = cudaGetDeviceCount(&deviceCount);
    
    if (error != cudaSuccess) {
        std::cerr << "CUDA error: " << cudaGetErrorString(error) << std::endl;
        return -1;
    }

    std::cout << "CUDA initialized successfully. Number of devices found: " 
              << deviceCount << std::endl;

    return 0;
}
