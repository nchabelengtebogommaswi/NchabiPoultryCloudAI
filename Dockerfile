
FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

# --------------------------------------------------
# Update Ubuntu package repositories
# --------------------------------------------------
RUN apt-get update

# --------------------------------------------------
# Install C++ development tools and libraries
# --------------------------------------------------
RUN apt-get install -y --no-install-recommends \
    # C++ compiler and build tools \
    build-essential \
    gcc \
    g++ \
    cmake \
    ninja-build \
    pkg-config \
    git \
    \
    # JSON and HTTP \
    nlohmann-json3-dev \
    libcpp-httplib-dev \
    \
    # Google test library \
    libgtest-dev \
    \
    # Database libraries \
    sqlite3 \
    libsqlite3-dev \
    libpq-dev \
    \
    # Networking and security \
    curl \
    wget \
    ca-certificates \
    libssl-dev \
    zlib1g-dev \
    \
    # Archive and scripting tools \
    tar \
    unzip \
    python3 \
    python3-venv \
    \
    # SDL2 and LVGL graphics dependencies \
    libsdl2-dev \
    libpng-dev \
    libjpeg-turbo8-dev \
    libwebp-dev \
    libfreetype-dev \
    libthorvg-dev \
    \
    # GStreamer development libraries \
    libgstreamer1.0-dev \
    libgstreamer-plugins-base1.0-dev \
    \
    # Clean package cache \
    && rm -rf /var/lib/apt/lists/*

# --------------------------------------------------
# Project working directory
# --------------------------------------------------
WORKDIR /workspace

CMD ["/bin/bash"]