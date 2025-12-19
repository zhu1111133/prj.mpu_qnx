#pragma once

#include <grpcpp/grpcpp.h>
#include <memory>
#include <thread>
#include <mutex>
#include <atomic>
#include <iostream>

#include "chery_ads_control.grpc.pb.h"
#include "data_source.h"

namespace chery {
namespace examples {

class CheryControlImpl final : public chery::ads::control::Chery_Control_service::CallbackService {
 public:
  explicit CheryControlImpl(std::shared_ptr<DataSource> data_source);

 private:
  class ControlDataPushReactor : public grpc::ServerWriteReactor<chery::ads::control::Apa_State_Machine>, public ControlStreamObserver {
   public:
    explicit ControlDataPushReactor(std::shared_ptr<DataSource> data_source);
    void OnWriteDone(bool ok) override;
    void OnCancel() override;
    void OnDone() override;
    void OnUpdated(int version, const chery::ads::control::Apa_State_Machine& state) override;

   private:
    std::shared_ptr<DataSource> data_source_;
    std::atomic<bool> active_{false};
    std::atomic<bool> pending_write_{false};
    std::mutex write_mu_;
    chery::ads::control::Apa_State_Machine next_reply_;
      // Coalescing support: store latest update while a write is pending
      bool queued_{false};
      chery::ads::control::Apa_State_Machine queued_reply_;
  };

  // Streaming RPC
  grpc::ServerWriteReactor<chery::ads::control::Apa_State_Machine>* NtfParkingStateMachineStr(
      grpc::CallbackServerContext* context,
      const chery::ads::control::chery_request* request) override;

  // Unary RPC
  grpc::ServerUnaryReactor* NtfParkingFuncModReq(
      grpc::CallbackServerContext* context,
      const chery::ads::control::Control_Info* request,
      chery::ads::control::chery_response* response) override;

 private:
  std::shared_ptr<DataSource> data_source_;
};

}  // namespace examples
}  // namespace chery
