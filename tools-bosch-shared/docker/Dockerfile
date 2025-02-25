# syntax=docker/dockerfile:1
# check=error=true
FROM bcr-de01.inside.bosch.cloud/osd/osd7:latest
SHELL ["/bin/bash", "-euxc"]

ENV no_proxy=localhost,127.0.0.1,127.*,::1,172.16.*,172.17.*,172.18.*,172.19.*,172.20.*,172.21.*,172.22.*,172.23.*,172.24.*,172.25.*,172.26.*,172.27.*,172.28.*,172.29.*,172.30.*,172.31.*,192.168.*,10.*,de.bosch.com,apac.bosch.com,emea.bosch.com,us.bosch.com,rb-artifactory.bosch.com,sourcecode01.de.bosch.com,sourcecode.socialcoding.bosch.com,sourcecode06.dev.bosch.com,osd.bosch.com
ENV NO_PROXY=${no_proxy}

RUN rm -f /etc/apt/apt.conf.d/docker-clean; echo 'Binary::apt::APT::Keep-Downloaded-Packages "true";' > /etc/apt/apt.conf.d/keep-debs
RUN --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt,sharing=locked \
    --mount=type=bind,target=/resource,id=resource_deb,source=resource \
    echo "deb [trusted=yes] https://rb-artifactory.bosch.com/artifactory/tcc-deb-local $(cat /etc/lsb-release | sed -n -E 's|DISTRIB_CODENAME=(.*)|\1|;T;p') main" > /etc/apt/sources.list.d/tcc.list \
    && apt-get -q update \
    && DEBIAN_FRONTEND=noninteractive apt-get -yqf --no-install-recommends install \
    /resource/escrypt-client-library-sdk_3.7.2.ubuntu22_amd64.deb \
    acl \
    android-sdk-libsparse-utils \
    bash-completion \
    bc \
    bison \
    bsdmainutils \
    build-essential \
    ccache \
    checkpolicy \
    cmake \
    coco-7.2.0 \
    coverity-2024.06 \
    cpio \
    cryptsetup \
    cryptsetup-bin \
    curl \
    debootstrap \
    device-tree-compiler \
    dosfstools \
    expect \
    fakeroot \
    file \
    flex \
    g++-aarch64-linux-gnu \
    gawk \
    gcc-11-aarch64-linux-gnu \
    git \
    git-lfs \
    gosu \
    hashdeep \
    helix-qac-2023.2 \
    jq \
    kmod \
    libengine-pkcs11-openssl \
    libfdt-dev \
    libgit2-dev \
    libgmp-dev \
    liblz4-tool \
    libmpc-dev \
    libncurses-dev \
    libp11-3 \
    libpcre3 \
    libssl-dev \
    libterm-readkey-perl \
    locales \
    lz4 \
    make \
    mtd-utils \
    mtools \
    opensc \
    opensc-pkcs11 \
    openssh-client \
    openssh-server \
    osd-pip-conda-cfg-package \
    p7zip-full \
    parallel \
    pigz \
    pkg-config \
    python2 \
    python3 \
    python3-dev \
    python3-openpyxl \
    python3-pip \
    python3-venv \
    python-is-python3 \
    qemu \
    qemu-kvm \
    qemu-user-static \
    repo \
    rsync \
    sudo \
    tree \
    tzdata \
    u-boot-tools \
    unzip \
    vim \
    wget \
    xsltproc \
    zip \
    zlib1g-dev \
    && apt-get -yq autoremove \
    && chmod u+s /usr/sbin/useradd /usr/sbin/groupadd /usr/bin/chown

# set timezone
ENV TZ="Asia/Shanghai"
RUN ln -snf /usr/share/zoneinfo/$TZ /etc/localtime && echo $TZ > /etc/timezone
# set locale
RUN localedef -i en_US -f UTF-8 en_US.UTF-8
ENV LANG="en_US.UTF-8"

RUN echo 'ALL ALL=(ALL) NOPASSWD:NOPASSWD:ALL' >> /etc/sudoers

# setup coco env https://inside-docupedia.bosch.com/confluence/display/CCD/Coco
ENV PATH=$PATH:/opt/coco-7.2.0/bin/
ENV QT_QPA_PLATFORM=offscreen

# kms config
COPY client_library_sdk/. /etc/client_library_sdk/
RUN chmod 666 /etc/client_library_sdk/*

# install python package
COPY requirements.bosch.txt  /tmp/requirements.bosch.txt
RUN pip3 install --no-cache-dir -r /tmp/requirements.bosch.txt
RUN python3 -m venv /build-python3-env \
    && . /build-python3-env/bin/activate \
    && python3 -m pip install --upgrade pip \
    && python3 -m pip install --no-cache-dir -r /tmp/requirements.bosch.txt \
    && rm -f /tmp/requirements.bosch.txt
ENV PATH=/build-python3-env/bin:$PATH

COPY docker-entrypoint.sh /docker-entrypoint.sh
RUN chmod 755 /docker-entrypoint.sh

ENTRYPOINT ["/docker-entrypoint.sh"]
CMD ["/bin/bash", "-l"]
