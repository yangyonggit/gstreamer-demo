cmake_minimum_required(VERSION 3.18)

# Define project name and enable C++ and CUDA languages
project(gstreamer_cuda_demo LANGUAGES CXX CUDA)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find PkgConfig
find_package(PkgConfig REQUIRED)

# Find GStreamer and common plugins (like app and video)
pkg_check_modules(GST REQUIRED gstreamer-1.0 gstreamer-app-1.0 gstreamer-video-1.0)

# Find CUDA Toolkit
find_package(CUDAToolkit REQUIRED)

# Add the executable
add_executable(${PROJECT_NAME} src/main.cpp)

# Include directories for GStreamer
target_include_directories(${PROJECT_NAME} PRIVATE
    ${GST_INCLUDE_DIRS}
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${GST_LIBRARIES}
    CUDA::cudart
)
