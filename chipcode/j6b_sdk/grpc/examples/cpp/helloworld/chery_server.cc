#include <grpcpp/grpcpp.h>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>
#include <mutex>
#include <atomic>
#include <ctime>
#include <chrono>
#include <random>
// #include <google/protobuf/message.h>

#include "absl/flags/flag.h"
#include "absl/flags/parse.h"
#include "absl/log/check.h"
#include "absl/log/log.h"
#include "absl/log/globals.h"
#include "absl/strings/str_format.h"

#ifdef BAZEL_BUILD
#include "examples/protos/chery_ads_sr.grpc.pb.h"
#include "examples/protos/chery_ads_control.grpc.pb.h"
#else
#include "chery_ads_sr.grpc.pb.h"
#include "chery_ads_control.grpc.pb.h"
#endif

ABSL_FLAG(uint16_t, port, 50051, "Server port for the service");

using grpc::CallbackServerContext;
using grpc::Server;
using grpc::ServerBuilder;
using grpc::Status;

// 模拟数据源实现拆分到 gen 目录
#include "gen/data_source.h"

// ====================  Service 实现拆分为独立文件 ====================
// 将具体实现移动到 gen 目录的独立源文件中，并在此仅包含声明。
#include "gen/chery_sr_service_impl.h"
#include "gen/chery_control_service_impl.h"

// ====================  主函数  ====================
void RunServer() {
  std::string server_address = 
      absl::StrFormat("0.0.0.0:%d", absl::GetFlag(FLAGS_port));
  
  // 共享数据源
  auto data_source = std::make_shared<chery::examples::DataSource>();
  
  // 创建两个 service（实现位于 gen 目录）
  chery::examples::CherySRImpl sr_service(data_source);
  chery::examples::CheryControlImpl control_service(data_source);

  grpc::ServerBuilder builder;
  builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
  
  // 注册两个 service
  builder.RegisterService(&sr_service);
  builder.RegisterService(&control_service);
  
  std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
  std::cout << "Server listening on " << server_address << std::endl;
  std::cout << "  - Chery_SR_Service registered\n";
  std::cout << "  - Chery_Control_service registered\n";
  
  server->Wait();
}

int main(int argc, char** argv) {
  absl::ParseCommandLine(argc, argv);
//   absl::SetStderrThreshold(absl::LogSeverity::kInfo);
//   absl::InitializeLog();
  
  RunServer();
  return 0;
}