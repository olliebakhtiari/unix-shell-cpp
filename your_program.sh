#!/bin/sh
set -e 

(
  cd "$(dirname "$0")"
  
  rm -rf build
  mkdir -p build

  if [ -d "$VCPKG_ROOT" ]; then
    cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE="${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
  else
    echo "Starting clean local build..."
    cmake -B build -S . \
      -DCMAKE_C_COMPILER=gcc \
      -DCMAKE_CXX_COMPILER=g++
  fi

  cmake --build ./build
)

exec "$(dirname "$0")/build/shell" "$@"
