cmake_minimum_required(VERSION 3.13)
project( barcode )
find_package( OpenCV REQUIRED )

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include_directories( ${OpenCV_INCLUDE_DIRS} )
add_executable( barcode src/main.cpp src/reader.hpp)
target_link_libraries( barcode ${OpenCV_LIBS} )
