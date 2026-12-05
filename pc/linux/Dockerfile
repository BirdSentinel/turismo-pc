# Build environment for the portable Linux / SteamOS build (tools/build_linux.sh --docker).
# Ubuntu 22.04 = glibc 2.35, older than every SteamOS 3.5+ release, so the
# binary runs on SteamOS natively and inside Steam's pressure-vessel runtimes.
FROM ubuntu:22.04
ENV DEBIAN_FRONTEND=noninteractive
RUN dpkg --add-architecture i386 && apt-get update && apt-get install -y --no-install-recommends ca-certificates && update-ca-certificates && \
    apt-get install -y --no-install-recommends gcc-12 g++-12 gcc-12-multilib g++-12-multilib ninja-build python3 python3-pip curl pkg-config file patchelf \
    libvulkan-dev libx11-dev:i386 libxext-dev:i386 libxrandr-dev:i386 libxcursor-dev:i386 libxi-dev:i386 libxss-dev:i386 libxfixes-dev:i386 libxtst-dev:i386 \
    libxkbcommon-dev:i386 libwayland-dev:i386 wayland-protocols libdecor-0-dev:i386 libpulse-dev:i386 libasound2-dev:i386 libpipewire-0.3-dev:i386 \
    libudev-dev:i386 libdbus-1-dev:i386 libegl-dev:i386 libgl-dev:i386 libdrm-dev:i386 libgbm-dev:i386 libusb-1.0-0-dev:i386 libibus-1.0-dev:i386 && \
    update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-12 100 && update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-12 100 && \
    update-alternatives --install /usr/bin/cc cc /usr/bin/gcc-12 100 && update-alternatives --install /usr/bin/c++ c++ /usr/bin/g++-12 100
# Ubuntu 22.04 ships CMake 3.22; the project needs 3.24+.
RUN pip3 install --no-cache-dir "cmake>=3.28,<4"
