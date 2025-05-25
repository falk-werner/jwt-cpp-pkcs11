FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive
RUN apt update && apt install -y --no-install-recommends \
    ca-certificates \
    curl \
    git \
    build-essential \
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

ARG JWT_CPP_VERSION=0.7.1
ARG JWT_CPP_SHA256=d45894f57437ce45233cfe0e07383c4e1f32f969edfd8df8347e177b13bf74e5
RUN \
    mkdir -p /src/jwt-cpp && \
    cd /src/jwt-cpp && \
    curl -sL "https://github.com/Thalhammer/jwt-cpp/releases/download/v${JWT_CPP_VERSION}/jwt-cpp-v${JWT_CPP_VERSION}.tar.gz" -o jwt-cpp.tar.gz && \
    echo "${JWT_CPP_SHA256}  jwt-cpp.tar.gz" | sha256sum -c && \
    tar -xf jwt-cpp.tar.gz && \
    cmake -B build && \
    cmake --build build && \
    cmake --install build


FROM builder AS devcontainer

RUN userdel -r ubuntu

ARG USER_NAME=user
ARG USER_UID=1000
ARG USER_GID=$USER_UID

RUN groupadd --gid $USER_GID $USER_NAME
RUN useradd --uid $USER_UID --gid $USER_GID -m $USER_NAME

RUN cat > /etc/sudoers.d/user <<EOF
user ALL=(ALL:ALL) NOPASSWD: ALL
EOF

USER user

RUN mkdir -p /home/user/softhsm/tokens
RUN cat > /home/user/softhsm/softhsm.conf <<EOF
directories.tokendir = /home/user/softhsm/tokens
EOF

ENV SOFTHSM2_CONF=/home/user/softhsm/softhsm.conf
