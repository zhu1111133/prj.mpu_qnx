# Copyright 2018 gRPC authors.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#
# cmake build file for C++ helloworld example.
# Assumes protobuf and gRPC have been installed using cmake.
# See cmake_externalproject/CMakeLists.txt for all-in-one cmake build
# that automatically builds all the dependencies before building helloworld.

cmake_minimum_required(VERSION 3.16)

project(HelloWorld C CXX)

set(protobuf_BUILD_PROTOC_BINARIES OFF CACHE BOOL "")
set(protobuf_INSTALL OFF CACHE BOOL "")

include(../cmake/common.cmake)

# Proto file
get_filename_component(hw_proto "../../protos/helloworld.proto" ABSOLUTE)
get_filename_component(hw_proto_path "${hw_proto}" PATH)

# Generated sources
set(hw_proto_srcs "${CMAKE_CURRENT_BINARY_DIR}/helloworld.pb.cc")
set(hw_proto_hdrs "${CMAKE_CURRENT_BINARY_DIR}/helloworld.pb.h")
set(hw_grpc_srcs "${CMAKE_CURRENT_BINARY_DIR}/helloworld.grpc.pb.cc")
set(hw_grpc_hdrs "${CMAKE_CURRENT_BINARY_DIR}/helloworld.grpc.pb.h")
if(NOT CMAKE_CROSSCOMPILING)
add_custom_command(
      OUTPUT "${hw_proto_srcs}" "${hw_proto_hdrs}" "${hw_grpc_srcs}" "${hw_grpc_hdrs}"
      COMMAND ${_PROTOBUF_PROTOC}
      ARGS --grpc_out "${CMAKE_CURRENT_BINARY_DIR}"
        --cpp_out "${CMAKE_CURRENT_BINARY_DIR}"
        -I "${hw_proto_path}"
        --plugin=protoc-gen-grpc="${_GRPC_CPP_PLUGIN_EXECUTABLE}"
        "${hw_proto}"
      DEPENDS "${hw_proto}")
endif()

# Include generated *.pb.h files
include_directories("${CMAKE_CURRENT_BINARY_DIR}")
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/gen")

# hw_grpc_proto
# Collect all source files from gen folder
file(GLOB_RECURSE gen_sources "${CMAKE_CURRENT_SOURCE_DIR}/gen/*.cc" "${CMAKE_CURRENT_SOURCE_DIR}/gen/*.cpp")
file(GLOB_RECURSE gen_headers "${CMAKE_CURRENT_SOURCE_DIR}/gen/*.h" "${CMAKE_CURRENT_SOURCE_DIR}/gen/*.hpp")

add_library(hw_grpc_proto
  # ${hw_grpc_srcs}
  # ${hw_grpc_hdrs}
  # ${hw_proto_srcs}
  # ${hw_proto_hdrs}
  ${gen_sources}
  ${gen_headers})
target_link_libraries(hw_grpc_proto
  absl::check
  # ${_REFLECTION}
  ${_GRPC_GRPCPP}
  ${_PROTOBUF_LIBPROTOBUF})

# Targets greeter_[async_](client|server)
foreach(_target
  chery_server chery_client
  # greeter_client greeter_server
  # greeter_callback_client greeter_callback_server
  # greeter_async_client greeter_async_client2 greeter_async_server
  )
  add_executable(${_target} "${_target}.cc")

  link_directories(${MY_INSTALL_DIR}/lib)

  target_link_libraries(${_target}
    ${MY_INSTALL_DIR}/lib/libgrpc++_unsecure.a
    ${MY_INSTALL_DIR}/lib/libgrpc_unsecure.a
    hw_grpc_proto
    absl::check
    absl::flags
    absl::flags_parse
    absl::log
    absl::log_initialize
    # ${_REFLECTION}
    ${_GRPC_GRPCPP}
    ${_PROTOBUF_LIBPROTOBUF})
endforeach()
