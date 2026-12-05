#!/usr/bin/env bash
# Builds the native Linux / SteamOS package into pc/dist/turismo-linux.
#
#   pc/tools/build_linux.sh            build with the host toolchain
#   pc/tools/build_linux.sh --docker   build inside pc/linux/Dockerfile (glibc 2.35,
#                                      recommended for a package that runs on any SteamOS)
#   pc/tools/build_linux.sh --test     also run ctest (needs the disc files in data/)
#
# Requirements on the host build: CMake >= 3.24, Ninja, Python 3, GCC >= 12 with
# 32-bit multilib (gcc-multilib g++-multilib), the Vulkan headers and the i386
# development packages SDL3 needs (see pc/linux/Dockerfile for the list).
# The game code keeps the PlayStation's 32-bit pointer ABI, so the build is i686.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
PC="$ROOT/pc"
SDL_VERSION="${SDL_VERSION:-3.4.2}"
BUILD="$PC/build-linux"
DIST="$PC/dist/turismo-linux"
RUN_TESTS=0
USE_DOCKER=0
for arg in "$@"; do
    case "$arg" in
        --docker) USE_DOCKER=1 ;;
        --test) RUN_TESTS=1 ;;
        *) echo "usage: $0 [--docker] [--test]" >&2; exit 2 ;;
    esac
done

if [[ $USE_DOCKER == 1 ]]; then
    docker build --network host -t turismo-build:jammy "$PC/linux"
    args=(); [[ $RUN_TESTS == 1 ]] && args+=(--test)
    exec docker run --rm --network host -u "$(id -u):$(id -g)" -e HOME=/tmp \
        -v "$ROOT:$ROOT" -w "$ROOT" turismo-build:jammy "$PC/tools/build_linux.sh" "${args[@]}"
fi

# 1. SDL3 (bundled; built from the release tarball once).
SDL_PREFIX="$BUILD/sdl3-install"
if [[ ! -f "$SDL_PREFIX/lib/cmake/SDL3/SDL3Config.cmake" ]]; then
    mkdir -p "$BUILD/sdl3-src"
    tarball="$PC/vendor/SDL3-$SDL_VERSION.tar.gz"
    if [[ ! -f "$tarball" ]]; then
        mkdir -p "$PC/vendor"
        curl -fsSL -o "$tarball" "https://github.com/libsdl-org/SDL/releases/download/release-$SDL_VERSION/SDL3-$SDL_VERSION.tar.gz"
    fi
    tar -xzf "$tarball" -C "$BUILD/sdl3-src"
    cmake -S "$BUILD/sdl3-src/SDL3-$SDL_VERSION" -B "$BUILD/sdl3-build" -G Ninja \
        -DCMAKE_TOOLCHAIN_FILE="$PC/cmake/linux-i686.cmake" -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX="$SDL_PREFIX" -DSDL_STATIC=OFF -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF \
        -DSDL_INSTALL_DOCS=OFF
    cmake --build "$BUILD/sdl3-build"
    cmake --install "$BUILD/sdl3-build"
fi

# 2. Generated sources from the user's own executables in data/.
python3 "$PC/tools/prepare_assets.py"
python3 "$PC/tools/prepare_native.py"

# 3. The game.
cmake -S "$PC" -B "$BUILD/game" -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE="$PC/cmake/linux-i686.cmake" -DCMAKE_PREFIX_PATH="$SDL_PREFIX"
if [[ $RUN_TESTS == 1 ]]; then
    cmake --build "$BUILD/game"
    ctest --test-dir "$BUILD/game" -LE fidelity --output-on-failure -j"$(nproc)"
else
    cmake --build "$BUILD/game" --target turismo
fi

# 4. Package.
rm -rf "$DIST"
cmake --install "$BUILD/game" --prefix "$DIST" --strip
strip --strip-unneeded "$DIST"/lib/*.so*
echo "Package: $DIST"
echo "Copy the disc files (SYSTEM.DAT, CAR.DAT, ...) into $DIST/data, then run $DIST/turismo."
