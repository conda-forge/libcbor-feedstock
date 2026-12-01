#!/bin/bash
set -euxo pipefail

# Upstream ships a Bazel BUILD file, which a "build" directory collides with
# on case-insensitive filesystems (macOS, Windows).
cmake -G Ninja -S . -B _build ${CMAKE_ARGS} \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_SHARED_LIBS=ON \
    -DWITH_EXAMPLES=OFF \
    -DWITH_TESTS=OFF
cmake --build _build
cmake --install _build
