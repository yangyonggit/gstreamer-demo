#!/bin/bash

# Exit on any error
set -e

# Create and enter the build directory
cmake -B build \
    -DCMAKE_C_COMPILER=gcc-11 \
    -DCMAKE_CXX_COMPILER=g++-11 \
    -DCMAKE_CUDA_HOST_COMPILER=g++-11

# Build the project
cmake --build build

echo "Build complete. Run the demo with: ./build/gstreamer_cuda_demo"
