#include "chery_control_service_impl.h"
#include <chrono>

namespace chery {
namespace examples {

CheryControlImpl::CheryControlImpl(std::shared_ptr<DataSource> data_source)
    : data_source_(std::move(data_source)) {}

CheryControlImpl::ControlDataPushReactor::ControlDataPushReactor(std::shared_ptr<DataSource> data_source)
    : data_source_(std::move(data_source)), active_(true), pending_write_(false), queued_(false) {
  if (data_source_) data_source_->RegisterControlObserver(this);
}

void CheryControlImpl::ControlDataPushReactor::OnUpdated(int /*version*/, const chery::ads::control::Apa_State_Machine& state) {
  if (!active_) return;
  std::lock_guard<std::mutex> lock(write_mu_);
  if (pending_write_) {
    // Coalesce: keep only the latest state while a write is pending
    queued_reply_ = state;
    queued_ = true;
    return;
  }
  next_reply_ = state;
  pending_write_ = true;
  std::cout << "[Control] Periodic push to client\n";
  StartWrite(&next_reply_);
}

void CheryControlImpl::ControlDataPushReactor::OnWriteDone(bool ok) {
  std::lock_guard<std::mutex> lock(write_mu_);
  if (!ok) {
    std::cout << "[Control] Write failed, stopping\n";
    active_ = false;
    Finish(grpc::Status::OK);
    return;
  }
  if (queued_) {
    // Send the latest queued update next
    next_reply_ = queued_reply_;
    queued_ = false;
    pending_write_ = true;
    StartWrite(&next_reply_);
  } else {
    pending_write_ = false;
    std::cout << "[Control] State machine pushed successfully\n";
  }
}

void CheryControlImpl::ControlDataPushReactor::OnCancel() {
  std::cout << "[Control] Client cancelled\n";
  active_ = false;
  if (data_source_) data_source_->UnregisterControlObserver(this);
}

void CheryControlImpl::ControlDataPushReactor::OnDone() {
  active_ = false;
  if (data_source_) data_source_->UnregisterControlObserver(this);
  delete this;
}

grpc::ServerWriteReactor<chery::ads::control::Apa_State_Machine>* CheryControlImpl::NtfParkingStateMachineStr(
    grpc::CallbackServerContext* /*context*/,
    const chery::ads::control::chery_request* /*request*/) {
  std::cout << "[Control] Client connected to NtfParkingStateMachineStr\n";
  return new ControlDataPushReactor(data_source_);
}

grpc::ServerUnaryReactor* CheryControlImpl::NtfParkingFuncModReq(
    grpc::CallbackServerContext* context,
    const chery::ads::control::Control_Info* /*request*/,
    chery::ads::control::chery_response* response) {
  std::cout << "[Control] Received NtfParkingFuncModReq\n";
  response->set_chery_response_status(0U); 
  auto* reactor = context->DefaultReactor();
  reactor->Finish(grpc::Status::OK);
  return reactor;
}

}  // namespace examples
}  // namespace chery
