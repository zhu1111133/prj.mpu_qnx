#include "chery_sr_service_impl.h"
#include <chrono>
#include <string>
// #include "gen/data_source.h"

// Bring in DataSource from the server TU
// We only need the interface used here.
namespace chery {
namespace examples {


CherySRImpl::CherySRImpl(std::shared_ptr<DataSource> data_source)
    : data_source_(std::move(data_source)) {}

CherySRImpl::SRDataPushReactor::SRDataPushReactor(std::shared_ptr<DataSource> data_source)
    : data_source_(std::move(data_source)), active_(true), pending_write_(false), queued_(false),
      last_version_(data_source_ ? data_source_->getVersion() : 0) {
  if (data_source_) data_source_->RegisterSRObserver(this);
}

void CherySRImpl::SRDataPushReactor::OnUpdated(int version, const chery::ads::sense::relity::SR_Info& info) {
  if (!active_) return;
  std::lock_guard<std::mutex> lock(write_mu_);
  if (version == last_version_) {
    // Duplicate version, ignore
    return;
  }
  if (pending_write_) {
    // Coalesce: keep only the latest update while a write is pending
    queued_reply_ = info;
    queued_version_ = version;
    queued_ = true;
    return;
  }
  last_version_ = version;
  next_reply_ = info;
  pending_write_ = true;
  std::cout << "[SR] Data updated (version " << version << "), pushing to client\n";
  StartWrite(&next_reply_);
}

void CherySRImpl::SRDataPushReactor::OnWriteDone(bool ok) {
  std::lock_guard<std::mutex> lock(write_mu_);
  if (!ok) {
    std::cout << "[SR] Write failed, stopping\n";
    active_ = false;
    Finish(grpc::Status::OK);
    return;
  }
  if (queued_) {
    // Send the latest queued update next
    next_reply_ = queued_reply_;
    last_version_ = queued_version_;
    queued_ = false;
    pending_write_ = true;
    StartWrite(&next_reply_);
  } else {
    pending_write_ = false;
    std::cout << "[SR] Data pushed successfully\n";
  }
}

void CherySRImpl::SRDataPushReactor::OnCancel() {
  std::cout << "[SR] Client cancelled\n";
  active_ = false;
  if (data_source_) data_source_->UnregisterSRObserver(this);
}

void CherySRImpl::SRDataPushReactor::OnDone() {
  active_ = false;
  if (data_source_) data_source_->UnregisterSRObserver(this);
  delete this;
}

#define SR_RPC_REACTOR_OR_IMPL(x) \
  grpc::ServerWriteReactor<chery::ads::sense::relity::SR_Info>* CherySRImpl::x( \
      grpc::CallbackServerContext* /*context*/, \
      const chery::ads::sense::relity::chery_request* /*request*/) { \
    std::cout << "[SR] Client connected to " #x "\n"; \
    return new SRDataPushReactor(data_source_); \
  }

SR_RPC_REACTOR_OR_IMPL(NtfEgoFusionPose_Drvg)
SR_RPC_REACTOR_OR_IMPL(NtfLaneLineListt_Drvg)
SR_RPC_REACTOR_OR_IMPL(NtfEgoPose)
SR_RPC_REACTOR_OR_IMPL(NtfFusionMapData)
SR_RPC_REACTOR_OR_IMPL(NtfTrafficLightList_Drvg)
SR_RPC_REACTOR_OR_IMPL(NtfFreeSpaceList_Drvg)
SR_RPC_REACTOR_OR_IMPL(Ntf3DTrafficSignList_Drvg)
SR_RPC_REACTOR_OR_IMPL(NtfDynamicObjectList_Drvg)
SR_RPC_REACTOR_OR_IMPL(NtfStaticObjectList_Drvg)
SR_RPC_REACTOR_OR_IMPL(NtfRoadMarkerList)
SR_RPC_REACTOR_OR_IMPL(NtfRoadSurfaceMes)
SR_RPC_REACTOR_OR_IMPL(NtfVPASelfBuildMapDate)
SR_RPC_REACTOR_OR_IMPL(NtfHPAPathDetail)
SR_RPC_REACTOR_OR_IMPL(NtfHPATrainigPathInfo)
SR_RPC_REACTOR_OR_IMPL(NtfHPARepalyPathInfo)
SR_RPC_REACTOR_OR_IMPL(NtfParkingHMIInfo)
SR_RPC_REACTOR_OR_IMPL(NtfParkingSlot_Prkg)
SR_RPC_REACTOR_OR_IMPL(NtfHPAStaticObjectList_Prkg)
SR_RPC_REACTOR_OR_IMPL(NtfHPAParkingSlot_Prkg)
SR_RPC_REACTOR_OR_IMPL(NtfDynamicObjectList_Prkg)
SR_RPC_REACTOR_OR_IMPL(NtfStaticObjectList_Prkg)
SR_RPC_REACTOR_OR_IMPL(NtfTrajectoryPointInfo)
SR_RPC_REACTOR_OR_IMPL(NotifyGeneralObjectList_Drvg)
SR_RPC_REACTOR_OR_IMPL(NtfParkingRenderingInfo)
SR_RPC_REACTOR_OR_IMPL(NtfDrivingRenderingInfo)

#undef SR_RPC_REACTOR_OR_IMPL

grpc::ServerUnaryReactor* CherySRImpl::NtfVPASelfBuildMapInfo(
    grpc::CallbackServerContext* context,
    const chery::ads::sense::relity::chery_request* /*request*/,
    chery::ads::sense::relity::SR_Info* /*response*/) {
  std::cout << "[SR] Received NtfVPASelfBuildMapInfo\n";
  auto* reactor = context->DefaultReactor();
  reactor->Finish(grpc::Status::OK);
  return reactor;
}

grpc::ServerUnaryReactor* CherySRImpl::NtfVPAParkingLotInfo(
    grpc::CallbackServerContext* context,
    const chery::ads::sense::relity::chery_request* /*request*/,
    chery::ads::sense::relity::SR_Info* /*response*/) {
  std::cout << "[SR] Received NtfVPAParkingLotInfo\n";
  auto* reactor = context->DefaultReactor();
  reactor->Finish(grpc::Status::OK);
  return reactor;
}

}  // namespace examples
}  // namespace chery
