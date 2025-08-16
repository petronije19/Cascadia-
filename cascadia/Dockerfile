FROM ubuntu:22.04

ARG DEBIAN_FRONTEND=noninteractive

RUN apt-get update && \
    apt-get install -y \
        build-essential \
        cmake \
        qt6-base-dev \
        qt6-multimedia-dev \
        qt6-wayland \
        libgl1-mesa-dev \
        libglu1-mesa-dev \
        libpulse0 \
        libxcb-xinerama0 \
        libx11-xcb1 \
        libxkbcommon-x11-0 \
        libxcb-icccm4-dev \
        libxcb-image0-dev \
        libxcb-keysyms1-dev \
        libxcb-render-util0-dev \
        libxcb-xfixes0-dev \
        libxrandr-dev \
        libxi-dev \
        wget \
        git \
        && rm -rf /var/lib/apt/lists/*

WORKDIR /cascadia

# Kopiramo ceo projekat u kontejner
COPY . .

RUN mkdir -p build && cd build && cmake -G "Unix Makefiles" .. && make

CMD ["./build/cascadia"]
