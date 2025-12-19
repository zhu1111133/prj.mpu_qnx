#include <grpcpp/grpcpp.h>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <chrono>
#include <atomic>

#include "absl/flags/flag.h"
#include "absl/flags/parse.h"
#include "absl/strings/str_format.h"

#ifdef BAZEL_BUILD
#include "examples/protos/chery_ads_sr.grpc.pb.h"
#include "examples/protos/chery_ads_control.grpc.pb.h"
#else
#include "chery_ads_sr.grpc.pb.h"
#include "chery_ads_control.grpc.pb.h"
#endif

ABSL_FLAG(std::string, target, "localhost:50051", "Server address");

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;

using chery::ads::sense::relity::Chery_SR_Service;
using chery::ads::sense::relity::chery_request;
using chery::ads::sense::relity::SR_Info;
using chery::ads::control::Chery_Control_service;
using chery::ads::control::Apa_State_Machine;
using chery::ads::control::Control_Info;
using chery::ads::control::chery_response;

// ====================  SR Service 客户端  ====================
class CherySRClient {
 public:
  CherySRClient(std::shared_ptr<Channel> channel)
      : stub_(Chery_SR_Service::NewStub(channel)) {}

  // 订阅一个具体的SR流，传入调用器以选择RPC
  void SubscribeSRStream(const std::string& name,
                         std::function<std::unique_ptr<grpc::ClientReader<SR_Info>>(Chery_SR_Service::Stub*, ClientContext*, const chery_request&)> invoker) {
    chery_request request;
    ClientContext context;
    SR_Info response;
    std::cout << absl::StrFormat("[SR Client] Connecting to %s...", name) << "\n";
    auto reader = invoker(stub_.get(), &context, request);
    while (reader->Read(&response)) {
      std::cout << absl::StrFormat("[SR Client] %s: ", name) << response.ShortDebugString() << "\n";
    }
    Status status = reader->Finish();
    if (!status.ok()) {
      std::cout << absl::StrFormat("[SR Client] %s failed: %d: %s", name, (int)status.error_code(), status.error_message()) << "\n";
    } else {
      std::cout << absl::StrFormat("[SR Client] %s completed", name) << "\n";
    }
  }

  // 并行订阅SR服务支持的所有流式RPC
  void SubscribeAllSRStreams(std::atomic<bool>& running) {
    // 列出所有支持的RPC名称与调用器
    struct Entry {
      const char* name;
      std::function<std::unique_ptr<grpc::ClientReader<SR_Info>>(Chery_SR_Service::Stub*, ClientContext*, const chery_request&)> invoker;
    };
    std::vector<Entry> entries = {
      {"NtfEgoFusionPose_Drvg", [](auto* s, auto* c, auto const& r){ return s->NtfEgoFusionPose_Drvg(c, r); }},
      {"NtfLaneLineListt_Drvg", [](auto* s, auto* c, auto const& r){ return s->NtfLaneLineListt_Drvg(c, r); }},
      {"NtfEgoPose", [](auto* s, auto* c, auto const& r){ return s->NtfEgoPose(c, r); }},
      {"NtfFusionMapData", [](auto* s, auto* c, auto const& r){ return s->NtfFusionMapData(c, r); }},
      {"NtfTrafficLightList_Drvg", [](auto* s, auto* c, auto const& r){ return s->NtfTrafficLightList_Drvg(c, r); }},
      {"NtfFreeSpaceList_Drvg", [](auto* s, auto* c, auto const& r){ return s->NtfFreeSpaceList_Drvg(c, r); }},
      {"Ntf3DTrafficSignList_Drvg", [](auto* s, auto* c, auto const& r){ return s->Ntf3DTrafficSignList_Drvg(c, r); }},
      {"NtfDynamicObjectList_Drvg", [](auto* s, auto* c, auto const& r){ return s->NtfDynamicObjectList_Drvg(c, r); }},
      {"NtfStaticObjectList_Drvg", [](auto* s, auto* c, auto const& r){ return s->NtfStaticObjectList_Drvg(c, r); }},
      {"NtfRoadMarkerList", [](auto* s, auto* c, auto const& r){ return s->NtfRoadMarkerList(c, r); }},
      {"NtfRoadSurfaceMes", [](auto* s, auto* c, auto const& r){ return s->NtfRoadSurfaceMes(c, r); }},
      {"NtfVPASelfBuildMapDate", [](auto* s, auto* c, auto const& r){ return s->NtfVPASelfBuildMapDate(c, r); }},
      {"NtfHPAPathDetail", [](auto* s, auto* c, auto const& r){ return s->NtfHPAPathDetail(c, r); }},
      {"NtfHPATrainigPathInfo", [](auto* s, auto* c, auto const& r){ return s->NtfHPATrainigPathInfo(c, r); }},
      {"NtfHPARepalyPathInfo", [](auto* s, auto* c, auto const& r){ return s->NtfHPARepalyPathInfo(c, r); }},
      {"NtfParkingHMIInfo", [](auto* s, auto* c, auto const& r){ return s->NtfParkingHMIInfo(c, r); }},
      {"NtfParkingSlot_Prkg", [](auto* s, auto* c, auto const& r){ return s->NtfParkingSlot_Prkg(c, r); }},
      {"NtfHPAStaticObjectList_Prkg", [](auto* s, auto* c, auto const& r){ return s->NtfHPAStaticObjectList_Prkg(c, r); }},
      {"NtfHPAParkingSlot_Prkg", [](auto* s, auto* c, auto const& r){ return s->NtfHPAParkingSlot_Prkg(c, r); }},
      {"NtfDynamicObjectList_Prkg", [](auto* s, auto* c, auto const& r){ return s->NtfDynamicObjectList_Prkg(c, r); }},
      {"NtfStaticObjectList_Prkg", [](auto* s, auto* c, auto const& r){ return s->NtfStaticObjectList_Prkg(c, r); }},
      {"NtfTrajectoryPointInfo", [](auto* s, auto* c, auto const& r){ return s->NtfTrajectoryPointInfo(c, r); }},
      {"NotifyGeneralObjectList_Drvg", [](auto* s, auto* c, auto const& r){ return s->NotifyGeneralObjectList_Drvg(c, r); }},
      {"NtfParkingRenderingInfo", [](auto* s, auto* c, auto const& r){ return s->NtfParkingRenderingInfo(c, r); }},
      {"NtfDrivingRenderingInfo", [](auto* s, auto* c, auto const& r){ return s->NtfDrivingRenderingInfo(c, r); }},
    };

    // 为每个RPC启动独立线程进行订阅
    threads_.clear();
    for (const auto& e : entries) {
      threads_.emplace_back([this, &running, name = std::string(e.name), inv = e.invoker]() {
        while (running) {
          try {
            SubscribeSRStream(name, inv);
          } catch (const std::exception& ex) {
            std::cerr << absl::StrFormat("[SR Client] %s exception: %s", name, ex.what()) << "\n";
          }
          if (running) {
            std::this_thread::sleep_for(std::chrono::seconds(2));
          }
        }
      });
    }
  }

  void JoinAll() {
    for (auto& t : threads_) {
      if (t.joinable()) t.join();
    }
  }

 private:
  std::unique_ptr<Chery_SR_Service::Stub> stub_;
  std::vector<std::thread> threads_;
};

// ====================  Control Service 客户端  ====================
class CheryControlClient {
 public:
  CheryControlClient(std::shared_ptr<Channel> channel)
      : stub_(Chery_Control_service::NewStub(channel)) {}

  // 流式接收状态机数据
  void SubscribeStateMachine() {
    chery::ads::control::chery_request request;
    // 设置请求参数
    // request.set_xxx(...);

    ClientContext context;
    Apa_State_Machine response;
    
    std::cout << "[Control Client] Connecting to state machine stream...\n";
    
    std::unique_ptr<grpc::ClientReader<Apa_State_Machine>> reader(
        stub_->NtfParkingStateMachineStr(&context, request));
    
    // 持续读取服务端推送的状态机数据
    while (reader->Read(&response)) {
      std::cout << "[Control Client] Received state machine update: " 
                << response.DebugString() << "\n";
      
      // 处理状态机更新
      // ProcessStateMachine(response);
    }
    
    Status status = reader->Finish();
    if (status.ok()) {
      std::cout << "[Control Client] Stream completed successfully\n";
    } else {
      std::cout << "[Control Client] Stream failed: " 
                << status.error_code() << ": " 
                << status.error_message() << "\n";
    }
  }

  // 一元 RPC：发送泊车功能请求
  bool SendParkingFuncRequest(uint32_t func_mode) {
    Control_Info request;
    chery_response response;
    ClientContext context;
    
    // 设置请求参数
    // request.set_parking_func_mode(func_mode);
    std::cout << "[Control Client] Sending parking function request: " 
              << func_mode << "\n";
    
    Status status = stub_->NtfParkingFuncModReq(&context, request, &response);
    
    if (status.ok()) {
      std::cout << "[Control Client] Request successful, response status: " 
                << response.chery_response_status() << "\n";
      return response.chery_response_status() == 0;
    } else {
      std::cout << "[Control Client] Request failed: " 
                << status.error_code() << ": " 
                << status.error_message() << "\n";
      return false;
    }
  }

 private:
  std::unique_ptr<Chery_Control_service::Stub> stub_;
};

// ====================  组合客户端  ====================
class CheryClient {
 public:
  CheryClient(const std::string& server_address) {
    // 创建 channel
    channel_ = grpc::CreateChannel(
        server_address, 
        grpc::InsecureChannelCredentials());
    
    sr_client_ = std::make_unique<CherySRClient>(channel_);
    control_client_ = std::make_unique<CheryControlClient>(channel_);
  }

  // 启动所有订阅（每个在独立线程中）
  void Start() {
    std::cout << "Starting Chery Client...\n";
    
    // 启动 SR 服务的全部流订阅（每个流独立线程）
    sr_client_->SubscribeAllSRStreams(running_);

    // 启动 Control 状态机订阅线程
    control_thread_ = std::thread([this]() {
      while (running_) {
        try {
          control_client_->SubscribeStateMachine();
        } catch (const std::exception& e) {
          std::cerr << "[Control Client] Exception: " << e.what() << "\n";
        }
        
        if (running_) {
          std::cout << "[Control Client] Reconnecting in 3 seconds...\n";
          std::this_thread::sleep_for(std::chrono::seconds(3));
        }
      }
    });

    // 模拟发送一元请求
    std::thread([this]() {
      std::this_thread::sleep_for(std::chrono::seconds(2));
      control_client_->SendParkingFuncRequest(1);
    }).detach();
  }

  void Stop() {
    running_ = false;
    
    sr_client_->JoinAll();
    if (control_thread_.joinable()) {
      control_thread_.join();
    }
    
    std::cout << "Chery Client stopped\n";
  }

  void WaitForCompletion() {
    sr_client_->JoinAll();
    if (control_thread_.joinable()) {
      control_thread_.join();
    }
  }

 private:
  std::shared_ptr<Channel> channel_;
  std::unique_ptr<CherySRClient> sr_client_;
  std::unique_ptr<CheryControlClient> control_client_;
  // 多路SR订阅线程由 CherySRClient 管理
  std::thread control_thread_;
  std::atomic<bool> running_{true};
};

// ====================  主函数  ====================
int main(int argc, char** argv) {
  absl::ParseCommandLine(argc, argv);
  
  std::string target = absl::GetFlag(FLAGS_target);
  std::cout << "Connecting to server: " << target << "\n";
  
  CheryClient client(target);
  
  // 启动客户端
  client.Start();
  
  // 运行一段时间后停止（或者等待信号）
  std::cout << "Client running... Press Ctrl+C to stop\n";
  
  // 方式1：运行指定时间
  // std::this_thread::sleep_for(std::chrono::seconds(30));
  // client.Stop();
  
  // 方式2：等待线程完成（需要外部信号停止）
  client.WaitForCompletion();
  
  return 0;
}