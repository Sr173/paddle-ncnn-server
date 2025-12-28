cmake_minimum_required(VERSION 3.20)
project(paddle-ncnn-server)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Static linking for MSVC
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    # Disable min/max macros to avoid conflict with std::min/std::max
    add_compile_definitions(NOMINMAX WIN32_LEAN_AND_MEAN)
    add_compile_options(/W3 /openmp)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MT")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MTd")
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
    find_package(OpenMP REQUIRED)
endif()

# Paths
set(OPENCV_SRC_DIR "C:/github/opencv")
set(OPENCV_BUILD_DIR "C:/github/opencv/vs2022_x64")
set(NCNN_DIR "C:/github/ncnn/build64/install")

# Library paths
set(OPENCV_LIB_DIR "${OPENCV_BUILD_DIR}/lib/Release")
set(OPENCV_3RDPARTY_LIB_DIR "${OPENCV_BUILD_DIR}/3rdparty/lib/Release")
set(OPENCV_IPP_LIB_DIR "${OPENCV_BUILD_DIR}/3rdparty/ippicv/ippicv_win/icv/lib/intel64")
set(NCNN_LIB_DIR "${NCNN_DIR}/lib")

# Common source files shared by both executables
set(COMMON_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/db_net.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/angle_net.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/crnn_net.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ocr_engine.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utils.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/clipper2/clipper.engine.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/clipper2/clipper.offset.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/clipper2/clipper.rectclip.cpp
)

# CLI executable sources
set(CLI_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
)

# HTTP server executable sources
set(SERVER_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/main_server.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/http_server.cpp
)

# Build CLI executable
add_executable(${PROJECT_NAME} ${COMMON_SOURCES} ${CLI_SOURCES})

# Build HTTP server executable
add_executable(${PROJECT_NAME}-server ${COMMON_SOURCES} ${SERVER_SOURCES})

# Include directories for CLI
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty
    # OpenCV build generated headers
    ${OPENCV_BUILD_DIR}
    # OpenCV source includes
    ${OPENCV_SRC_DIR}/include
    ${OPENCV_SRC_DIR}/modules/core/include
    ${OPENCV_SRC_DIR}/modules/imgproc/include
    ${OPENCV_SRC_DIR}/modules/imgcodecs/include
    ${OPENCV_SRC_DIR}/modules/highgui/include
    ${OPENCV_SRC_DIR}/modules/calib3d/include
    ${OPENCV_SRC_DIR}/modules/features2d/include
    ${OPENCV_SRC_DIR}/modules/flann/include
    ${OPENCV_SRC_DIR}/modules/videoio/include
    ${OPENCV_SRC_DIR}/modules/dnn/include
    ${OPENCV_SRC_DIR}/modules/ml/include
    ${OPENCV_SRC_DIR}/modules/objdetect/include
    ${OPENCV_SRC_DIR}/modules/photo/include
    ${OPENCV_SRC_DIR}/modules/stitching/include
    ${OPENCV_SRC_DIR}/modules/video/include
    ${OPENCV_SRC_DIR}/modules/gapi/include
    # ncnn
    ${NCNN_DIR}/include/ncnn
)

# Include directories for HTTP server
target_include_directories(${PROJECT_NAME}-server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty
    # OpenCV build generated headers
    ${OPENCV_BUILD_DIR}
    # OpenCV source includes
    ${OPENCV_SRC_DIR}/include
    ${OPENCV_SRC_DIR}/modules/core/include
    ${OPENCV_SRC_DIR}/modules/imgproc/include
    ${OPENCV_SRC_DIR}/modules/imgcodecs/include
    ${OPENCV_SRC_DIR}/modules/highgui/include
    ${OPENCV_SRC_DIR}/modules/calib3d/include
    ${OPENCV_SRC_DIR}/modules/features2d/include
    ${OPENCV_SRC_DIR}/modules/flann/include
    ${OPENCV_SRC_DIR}/modules/videoio/include
    ${OPENCV_SRC_DIR}/modules/dnn/include
    ${OPENCV_SRC_DIR}/modules/ml/include
    ${OPENCV_SRC_DIR}/modules/objdetect/include
    ${OPENCV_SRC_DIR}/modules/photo/include
    ${OPENCV_SRC_DIR}/modules/stitching/include
    ${OPENCV_SRC_DIR}/modules/video/include
    ${OPENCV_SRC_DIR}/modules/gapi/include
    # ncnn
    ${NCNN_DIR}/include/ncnn
)

# OpenCV static libraries
set(OPENCV_LIBS
    ${OPENCV_LIB_DIR}/opencv_highgui4100.lib
    ${OPENCV_LIB_DIR}/opencv_imgcodecs4100.lib
    ${OPENCV_LIB_DIR}/opencv_imgproc4100.lib
    ${OPENCV_LIB_DIR}/opencv_core4100.lib
)

# OpenCV 3rdparty libraries
set(OPENCV_3RDPARTY_LIBS
    ${OPENCV_3RDPARTY_LIB_DIR}/libjpeg-turbo.lib
    ${OPENCV_3RDPARTY_LIB_DIR}/libpng.lib
    ${OPENCV_3RDPARTY_LIB_DIR}/libtiff.lib
    ${OPENCV_3RDPARTY_LIB_DIR}/libwebp.lib
    ${OPENCV_3RDPARTY_LIB_DIR}/libopenjp2.lib
    ${OPENCV_3RDPARTY_LIB_DIR}/IlmImf.lib
    ${OPENCV_3RDPARTY_LIB_DIR}/zlib.lib
    ${OPENCV_3RDPARTY_LIB_DIR}/ade.lib
    ${OPENCV_3RDPARTY_LIB_DIR}/ittnotify.lib
    ${OPENCV_3RDPARTY_LIB_DIR}/ippiw.lib
    ${OPENCV_IPP_LIB_DIR}/ippicvmt.lib
)

# ncnn libraries
set(NCNN_LIBS
    ${NCNN_LIB_DIR}/ncnn.lib
    ${NCNN_LIB_DIR}/glslang.lib
    ${NCNN_LIB_DIR}/SPIRV.lib
    ${NCNN_LIB_DIR}/MachineIndependent.lib
    ${NCNN_LIB_DIR}/GenericCodeGen.lib
    ${NCNN_LIB_DIR}/OGLCompiler.lib
    ${NCNN_LIB_DIR}/OSDependent.lib
    ${NCNN_LIB_DIR}/glslang-default-resource-limits.lib
)

# Windows system libraries
set(SYSTEM_LIBS
    ws2_32
    wsock32
    comctl32
    gdi32
    ole32
    setupapi
    comdlg32
    advapi32
    user32
    vfw32
    shlwapi
)

# Link libraries for CLI
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${OPENCV_LIBS}
    ${OPENCV_3RDPARTY_LIBS}
    ${NCNN_LIBS}
    ${SYSTEM_LIBS}
)

# Link libraries for HTTP server
target_link_libraries(${PROJECT_NAME}-server PRIVATE
    ${OPENCV_LIBS}
    ${OPENCV_3RDPARTY_LIBS}
    ${NCNN_LIBS}
    ${SYSTEM_LIBS}
)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /openmp)
    target_compile_options(${PROJECT_NAME}-server PRIVATE /openmp)
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE OpenMP::OpenMP_CXX)
    target_link_libraries(${PROJECT_NAME}-server PRIVATE OpenMP::OpenMP_CXX)
endif()
