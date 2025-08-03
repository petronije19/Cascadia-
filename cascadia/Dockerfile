FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    qt6-base-dev \
    qt6-multimedia-dev \
    qt6-tools-dev \
    qt6-tools-dev-tools \
    qt6-base-dev-tools \
    libxcb-cursor0 \
    libx11-xcb1 \
    x11-apps \
    && apt-get clean

WORKDIR /cascadia

COPY . .

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --parallel

CMD ["./build/cascadia"]
