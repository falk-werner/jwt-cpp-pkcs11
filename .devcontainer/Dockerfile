FROM ubuntu:26.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive
RUN apt update && apt install -y --no-install-recommends \
    ca-certificates \
    curl \
    git \
    build-essential \
    openssh-client \
    gnupg2 \
    pkg-config \
    openssl \
    libssl-dev \
    cmake \
    libgtest-dev \
    libgmock-dev \
    valgrind \
    sudo \
    softhsm2 \
    opensc \
    gnutls-bin \
    libengine-pkcs11-openssl \
    p11-kit \
    libp11-kit-dev

ARG LIBP11_VERSION=0.4.14
ARG LIBP11_SHA256=652ae2ac0732ec1eb998e8a99409eec6a00d5b47717f973b6bfb6c50f7a0ac60
RUN \
    mkdir -p /src/libp11 && \
    cd /src/libp11 && \
    curl -sL "https://github.com/OpenSC/libp11/releases/download/libp11-${LIBP11_VERSION}/libp11-${LIBP11_VERSION}.tar.gz" -o libp11.tar.gz && \
    echo "${LIBP11_SHA256}  libp11.tar.gz" | sha256sum -c && \
    tar -xf libp11.tar.gz && \
    cd "libp11-${LIBP11_VERSION}" && \
    ./configure && \
    make && \
    make install

ARG JWT_CPP_VERSION=0.7.3
ARG JWT_CPP_SHA256=a1a42bdb432b5a8bb1e3a0bca4c67d3f5c2296effb9cae55df3c248d2674637a
RUN \
    mkdir -p /src/jwt-cpp && \
    cd /src/jwt-cpp && \
    curl -sL "https://github.com/Thalhammer/jwt-cpp/releases/download/v${JWT_CPP_VERSION}/jwt-cpp-v${JWT_CPP_VERSION}.tar.gz" -o jwt-cpp.tar.gz && \
    echo "${JWT_CPP_SHA256}  jwt-cpp.tar.gz" | sha256sum -c && \
    tar -xf jwt-cpp.tar.gz && \
    cmake -B build && \
    cmake --build build && \
    cmake --install build

RUN cat > /etc/sudoers.d/user <<EOF
user ALL=(ALL:ALL) NOPASSWD: ALL
EOF

RUN mkdir -p /home/ubuntu/softhsm/tokens
RUN cat > /home/ubuntu/softhsm/softhsm.conf <<EOF
directories.tokendir = /home/ubuntu/softhsm/tokens
EOF
RUN chown ubuntu:ubuntu -R /home/ubuntu/softhsm

ENV SOFTHSM2_CONF=/home/ubuntu/softhsm/softhsm.conf
