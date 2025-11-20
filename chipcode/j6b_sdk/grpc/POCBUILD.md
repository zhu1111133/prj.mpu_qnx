# Prerequsite: 基础环境
cd chipcode/j6b_sdk/
source build_tools/Compiler/qnx800/qnxsdp-env.sh
export MY_INSTALL_DIR=$HOME/mnt/ws/chipcode/j6b_sdk/grpc/cmake/install/

# Step 1：Linux host 构建 pb 依赖
<!-- 正式部署请考虑直接pb repo编译 -->
cd grpc
mkdir -p cmake/build_host
pushd cmake/build_host

cmake ../.. \
  -DgRPC_INSTALL=ON \
  -DgRPC_BUILD_CODEGEN=ON \
  -DgRPC_SSL_PROVIDER=none \
  -Dprotobuf_BUILD_PROTOC_BINARIES=ON \
  -DCMAKE_INSTALL_PREFIX=$MY_INSTALL_DIR/host

make -j 24
make install
popd

cd examples/cpp/helloworld/
mkdir -p cmake/build_host
pushd cmake/build_host

cmake ../.. \
-DMY_INSTALL_DIR=$MY_INSTALL_DIR/host \
-DgRPC_BUILD_CODEGEN=ON \
-DgRPC_BUILD_REFLECTION=OFF \
-DCMAKE_INSTALL_PREFIX=$MY_INSTALL_DIR/helloworld_host

popd

# Step 2：构建 QNX Target grpc
popd
mkdir -p cmake/build_qnx
pushd cmake/build_qnx

cmake ../.. \
-DCMAKE_TOOLCHAIN_FILE=$MY_INSTALL_DIR/../../qnx-arm-toolchain.cmake \
-DgRPC_INSTALL=ON \
-DCMAKE_INSTALL_PREFIX=$MY_INSTALL_DIR/target

make -j 24
make install
popd

cd examples/cpp/helloworld/cmake
mkdir -p build_qnx_helloworld

<!-- pb依赖 -->
cp build_host/helloworld.pb.* build_qnx_helloworld/
cp build_host/helloworld.grpc.pb.* build_qnx_helloworld/
  
cd build_qnx_helloworld

cmake ../.. \
-DCMAKE_TOOLCHAIN_FILE=/home/yea4sgh/mnt/ws/chipcode/j6b_sdk/grpc/qnx-arm-toolchain.cmake \
-DCMAKE_PREFIX_PATH="$MY_INSTALL_DIR/target" \
-DMY_INSTALL_DIR="$MY_INSTALL_DIR"/target

make -j 24