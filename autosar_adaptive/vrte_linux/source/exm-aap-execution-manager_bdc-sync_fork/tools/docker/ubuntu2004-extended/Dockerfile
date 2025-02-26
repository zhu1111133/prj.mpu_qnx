# syntax=docker/dockerfile:1
#********************************************************************************************************************
#*                                                                                                                  *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
#* All rights reserved in the event of the grant of a patent, utility model or design.                              *
#*                                                                                                                  *
#********************************************************************************************************************

# AMD64 build of Ubuntu Focal:
# https://hub.docker.com/layers/ubuntu/library/ubuntu/focal/images/sha256-9d42d0e3e57bc067d10a75ee33bdd1a5298e95e5fc3c5d1fce98b455cb879249?context=explore
FROM ubuntu:focal@sha256:9d42d0e3e57bc067d10a75ee33bdd1a5298e95e5fc3c5d1fce98b455cb879249

ENV DEBIAN_FRONTEND=noninteractive

# Install system requirements
RUN apt update && \
    apt install --no-install-recommends --yes \
	ca-certificates \
	python3-git \
	python3-setuptools \
	python3-pip \
	python3-venv \
	qemu-utils \
	build-essential \
	ccache \
	jq \
	lsb \
    gdb \
	libgraphviz-dev \
	python3-dev \
	graphviz \
	pkg-config \
	device-tree-compiler \
	curl \
	iputils-ping \
	openssh-client \
	netcat-openbsd \
	sshpass \
	iperf3 \
	git \
	fastboot \
	fakeroot \
	qemu-utils \
	qemu-system-x86 \
	qemu-system-arm \
	qemu-kvm \
	cpu-checker \
	libglx0 \
	libxkbcommon0 \
	libopengl0 \
    && \
    apt clean && \
    rm -rf /var/lib/apt/lists/* && \
    dpkg -r --force-depends libdb5.3 && \
    dpkg -r --force-depends ubuntu-mono && \
    dpkg -r --force-depends libjbig2dec0 && \
    dpkg -r --force-depends libijs-0.35 && \
    dpkg -r --force-depends fonts-urw-base35

# Set root ssh config option to not interactively(!) confirm for host keys
RUN mkdir /root/.ssh && \
    echo "Host *\n    StrictHostKeyChecking no" > /root/.ssh/config && \
    chmod 700 /root/.ssh && chmod 600 /root/.ssh/*

# Install Pip packages
RUN python3 -m pip install --no-cache-dir --upgrade pip==22.0.4 && \
 	python3 -m pip install --no-cache-dir \
	certifi==2020.12.5 \
	binaryornot==0.4.4 \
	mock==4.0.3 \
	coverage==5.4 \
	pylint==2.6.0 \
	pexpect==4.8.0 \
	pytest==7.1.1 \
	pytest-html==3.1.1 \
	openpyxl==3.0.6 \
	xmltodict==0.12.0 \
	conan==1.47.0 \
	pygraphviz==1.7 \
	networkx==2.6.3 \
	pyyaml==5.4.1 \
	pydantic==1.9.0 \
	typer==0.4.0 \
	markupsafe==2.0.1 \
	bs4==0.0.1 \
	prettytable==3.2.0 \
	lxml==4.8.0

# Required for BCN agents
WORKDIR /home/systemd-network

# Cleanup
ENV REQUESTS_CA_BUNDLE=
ENV DEBIAN_FRONTEND=
