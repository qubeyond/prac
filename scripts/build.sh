#!/bin/bash

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$PROJECT_ROOT/build"

BUILD_TESTS="OFF"
RUN_CLEAN=false
RUN_TESTS=false
GEN_REPORT=false

while getopts "tcrg" opt; do
  case $opt in
    t) BUILD_TESTS="ON" ;;
    c) RUN_CLEAN=true ;;
    r) RUN_TESTS=true ;;
    g) 
      GEN_REPORT=true
      BUILD_TESTS="ON"
      RUN_TESTS=true
      ;;
    *) exit 1 ;;
  esac
done

if [ "$RUN_CLEAN" = true ] && [ -d "$BUILD_DIR" ]; then
  rm -rf "$BUILD_DIR"
fi

if [ ! -d "$BUILD_DIR" ]; then
  mkdir -p "$BUILD_DIR"
fi

cd "$BUILD_DIR"

cmake .. -DBUILD_TESTING=$BUILD_TESTS -DENABLE_COVERAGE=$( [ "$GEN_REPORT" = true ] && echo "ON" || echo "OFF" )
cmake --build . --target format
cmake --build . -- -j$(nproc)

if [ "$GEN_REPORT" = true ]; then
  lcov --directory . --zerocounters
fi

if [ "$RUN_TESTS" = true ]; then
  ctest --output-on-failure
fi

if [ "$GEN_REPORT" = true ]; then
  lcov --capture --directory . --output-file coverage.info \
       --ignore-errors mismatch,unused,negative

  lcov --remove coverage.info '/usr/*' '*/tests/*' '*/_deps/*' '*/build/*' \
       --output-file coverage.filtered.info \
       --ignore-errors mismatch,unused,negative,source

  genhtml coverage.filtered.info --output-directory coverage_report \
          --ignore-errors mismatch,source

  echo "Report: $BUILD_DIR/coverage_report/index.html"
fi