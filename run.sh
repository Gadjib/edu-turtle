#!/usr/bin/env bash
set -euo pipefail

if [ $# -lt 1 ]; then
    echo "Usage: ./run.sh <student_file.cpp> [output_name]"
    exit 1
fi

SRC="$1"

if [ ! -f "$SRC" ]; then
    echo "Error: file not found: $SRC"
    exit 1
fi

case "$SRC" in
    *.cpp) ;;
    *)
        echo "Error: source file must have .cpp extension"
        exit 1
        ;;
esac

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$SCRIPT_DIR"
SRC_ABS="$(cd "$(dirname "$SRC")" && pwd)/$(basename "$SRC")"

if [ $# -ge 2 ]; then
    TARGET_NAME="$2"
else
    TARGET_NAME="$(basename "$SRC" .cpp)"
fi

BUILD_DIR="$PROJECT_DIR/.student_build"
STUDENT_CMAKE="$BUILD_DIR/CMakeLists.txt"

mkdir -p "$BUILD_DIR"

cat > "$STUDENT_CMAKE" <<EOF
cmake_minimum_required(VERSION 3.20)
project(student_runner LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory("$PROJECT_DIR/raylib" raylib_build)

add_library(edu_turtle_lib
    "$PROJECT_DIR/src/edu_turtle.cpp"
)

target_include_directories(edu_turtle_lib
    PUBLIC "$PROJECT_DIR/include"
)

target_link_libraries(edu_turtle_lib
    PUBLIC raylib
)

add_executable($TARGET_NAME
    "$SRC_ABS"
)

target_include_directories($TARGET_NAME
    PRIVATE "$PROJECT_DIR/include"
)

target_link_libraries($TARGET_NAME
    PRIVATE edu_turtle_lib
)
EOF

cmake -S "$BUILD_DIR" -B "$BUILD_DIR/build"
cmake --build "$BUILD_DIR/build" -j

echo "Running $TARGET_NAME..."
"$BUILD_DIR/build/$TARGET_NAME"