FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    gcc \
    g++ \
    make \
    nasm \
    gdb \
    binutils \
    vim \
    nano \
    python3 \
    python3-pip \
    curl \
    wget \
    less \
&& rm -rf /var/lib/apt/lists/*

WORKDIR /tmp

CMD ["tail", "-f", "/dev/null"]