#!/bin/bash

set -e  # 设置脚本遇到错误即停止执行

# 定义变量
TAR_FILE="ubuntu-16.04.tar.xz"
TAR_URL="https://mirrors.tuna.tsinghua.edu.cn/ubuntu-cloud-images/xenial/current/xenial-server-cloudimg-amd64-root.tar.xz"

# 检查 Docker 中是否存在 ubuntu:16.04 镜像
if ! docker images | grep -q "ubuntu\s*16.04"; then
  echo "未找到 ubuntu:16.04 镜像，开始下载 Ubuntu 16.04 tar 文件"
  
  # 下载 Ubuntu 16.04 tar 文件
  wget "$TAR_URL" -O "$TAR_FILE"
  
  # 导入镜像到 Docker
  echo "解压并导入镜像到 Docker"
  docker import "$TAR_FILE" ubuntu:16.04
  
  # 删除下载的 tar 文件
  rm "$TAR_FILE"
else
  echo "已存在 ubuntu:16.04 镜像，跳过下载和导入步骤"
fi

# 创建 Dockerfile
echo '
# 使用 Ubuntu 16.04 作为基础镜像
FROM ubuntu:16.04

# 设置代理
ENV http_proxy=http://sghkvm0003.apac.bosch.com:3128
ENV https_proxy=http://sghkvm0003.apac.bosch.com:3128

ENV DEBIAN_FRONTEND=noninteractive

# 安装 wget 和 Miniconda
RUN apt-get update && apt-get install -y \
    wget \
    bzip2 \
    vim \
    zip \
    build-essential \
    && rm -rf /var/lib/apt/lists/*

# 下载并安装 Miniconda
RUN wget https://repo.anaconda.com/miniconda/Miniconda3-py38_23.5.0-3-Linux-x86_64.sh && \
    /bin/bash Miniconda3-py38_23.5.0-3-Linux-x86_64.sh -b -p /usr/local/miniconda && \
    rm Miniconda3-py38_23.5.0-3-Linux-x86_64.sh

# 添加 conda 到 PATH
ENV PATH="/usr/local/miniconda/bin:${PATH}"

# 配置 Conda 不自动更新
ENV CONDA_AUTO_UPDATE_CONDA=false

# 设置工作目录
WORKDIR /workspace

# 启动 bash
CMD ["/bin/bash"]
' > Dockerfile

# 构建Docker镜像
echo "构建 Docker 镜像"
docker build -t ubuntu-conda-python38 .

# 保存当前工作目录到变量，以便后续恢复
CURRENT_DIR=$(pwd)

# 切换到当前工作目录的父级目录，并将其压入堆栈
pushd "$(dirname "$CURRENT_DIR")" > /dev/null

# 运行Docker容器并挂载当前目录到容器的 /workspace 目录
echo "运行 Docker 容器并挂载当前目录到 /workspace"

docker run -it --name my_ubuntu_conda_python38 -v $(pwd):/workspace ubuntu-conda-python38
# 恢复到之前的工作目录
popd > /dev/null