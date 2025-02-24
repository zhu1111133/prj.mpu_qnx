# Copyright (c) 2018, ARM Limited.
# SPDX-License-Identifier: Apache-2.0

FROM debian:bookworm


# timezone
ENV TZ=Asia/Shanghai \
    DEBIAN_FRONTEND=noninteractive

# 20.04: focal; 22.04: jammy;
RUN sed -i 's|deb.debian.org|mirrors.aliyun.com|g' /etc/apt/sources.list.d/debian.sources

RUN apt update && apt install -y --no-install-recommends locales \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

RUN locale-gen en_US en_US.UTF-8
RUN export LANG=en_US.UTF-8

# update software package
RUN apt update && \
    apt install -y --no-install-recommends gawk \
    vim checkpolicy mtools debootstrap \
    gcc-aarch64-linux-gnu g++-aarch64-linux-gnu \
    tzdata kmod git file wget cpio unzip p7zip-full jq \
    openssh-client openssh-server tree bc hashdeep \
    curl build-essential make cmake bison flex zlib1g-dev libssl-dev ccache \
    mtd-utils dosfstools pkg-config cryptsetup-bin \
    libncurses-dev libgmp-dev qemu-user-static \
    python3-dev python3 python3-venv python3-pip python-is-python3 \
    rsync lz4 u-boot-tools device-tree-compiler libpcre3 fakeroot libfdt-dev \
    libmpc-dev docker.io \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# set timezone
RUN ln -fs /usr/share/zoneinfo/${TZ} /etc/localtime \
    && echo ${TZ} > /etc/timezone \
    && dpkg-reconfigure --frontend noninteractive tzdata

# config pip source
RUN pip install --upgrade pip -i https://pypi.tuna.tsinghua.edu.cn/simple --break-system-packages
RUN pip config set global.index-url https://pypi.tuna.tsinghua.edu.cn/simple

# pip install package
RUN python3 -m venv ${HOME}/.local/build-python3-env
RUN . ${HOME}/.local/build-python3-env/bin/activate && \
    python3 -m pip install --upgrade pip && \
    pip3 install cffi cryptography progressbar pycparser pyelftools fastecdsa \
    meson==0.63.0 ninja==1.11.1 \
    GitPython==3.1.41 sel4-deps==0.3.1 pyopenssl -i https://pypi.tuna.tsinghua.edu.cn/simple

# external port
EXPOSE 22

RUN echo "#!/bin/bash" > /etc/init.d/hobot_init.sh
RUN echo '[ -z "$USER_NAME" -o -z "$GROUP_ID" -o -z "$USER_ID" ] && exec su - root' >> /etc/init.d/hobot_init.sh
RUN echo 'groupadd -g $GROUP_ID $USER_NAME' >> /etc/init.d/hobot_init.sh
RUN echo 'useradd -u $USER_ID -g $GROUP_ID -s /bin/bash $USER_NAME' >> /etc/init.d/hobot_init.sh
RUN echo 'exec su - $USER_NAME' >> /etc/init.d/hobot_init.sh

RUN chmod +rx -R /root

RUN chmod +x /etc/init.d/hobot_init.sh

ENTRYPOINT ["/etc/init.d/hobot_init.sh"]

# start an application
CMD ["/bin/bash"]
