#!/bin/bash

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$PROJECT_ROOT/build"

BUILD_TESTS="OFF"
RUN_CLEAN=false
RUN_TESTS=false

while getopts "tcr" opt; do
  case $opt in
    t) BUILD_TESTS="ON" ;;
    c) RUN_CLEAN=true ;;
    r) RUN_TESTS=true ;;
    *) exit 1 ;;
  esac
done

if [ ! -d "$BUILD_DIR" ]; then
  mkdir -p "$BUILD_DIR"
fi

if [ "$RUN_CLEAN" = true ]; then
  find "$BUILD_DIR" -mindepth 1 -delete
fi

cd "$BUILD_DIR"

cmake .. -DBUILD_TESTING=$BUILD_TESTS
cmake --build . --target format
cmake --build . -- -j$(nproc)

if [ "$RUN_TESTS" = true ]; then
  if [ "$BUILD_TESTS" = "ON" ]; then
    ctest --output-on-failure
  else
    exit 1
  fi
fi