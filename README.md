# GStreamer CUDA Split-Screen Demo

![](video/Screenshot.png)
A high-performance C++ prototype demonstrating real-time video processing using **GStreamer** and **NVIDIA CUDA**. 

This application reads an MP4 video file, intercepts the raw video frames using a GStreamer pad probe, and applies a custom CUDA kernel to convert the right half of the video into grayscale while keeping the left half in its original color.

## Key Features
*   **GStreamer Pipeline:** Uses `decodebin` for dynamic format decoding and `autovideosink` for rendering.
*   **CUDA Acceleration:** A custom `splitScreenKernel` processes the image matrix directly on the GPU.
*   **Memory Optimization:** Uses pre-allocation during capability (`caps`) negotiation to avoid expensive `cudaMalloc` and `cudaFree` calls on every frame, ensuring low latency.
*   **C++ Integration:** Written in C++17 using the `GST_MAP_READWRITE` flag to seamlessly modify buffers.

## Prerequisites

Before building, ensure you have the following installed on your system (targeted for Ubuntu/WSL2 with NVIDIA Container Toolkit):

*   **CMake** (>= 3.18)
*   **GCC/G++** (version 11 is recommended for CUDA 12.x compatibility)
*   **NVIDIA CUDA Toolkit**
*   **GStreamer 1.0** development packages:
    ```bash
    sudo apt-get install libgstreamer1.0-dev libgstreamer-plugins-base1.0-dev
    ```

## Building the Project

This project includes a helper script (`build.sh`) that explicitly configures CMake to use `gcc-11` and `g++-11` to ensure compatibility with `nvcc`.

1.  Make the build script executable (if it isn't already):
    ```bash
    chmod +x build.sh
    ```

2.  Run the build script:
    ```bash
    ./build.sh
    ```

*Alternatively, you can build manually using CMake:*
```bash
cmake -B build -DCMAKE_C_COMPILER=gcc-11 -DCMAKE_CXX_COMPILER=g++-11 -DCMAKE_CUDA_HOST_COMPILER=g++-11
cmake --build build
```

## Running the Demo

The application expects a video file located at `video/video.mp4` relative to the execution directory. Ensure you have a valid video file in that path before running.

```bash
./build/gstreamer_cuda_demo
```

The video window will appear, displaying the left half in full color and the right half in grayscale. Press `Ctrl+C` in the terminal to exit the application gracefully.
