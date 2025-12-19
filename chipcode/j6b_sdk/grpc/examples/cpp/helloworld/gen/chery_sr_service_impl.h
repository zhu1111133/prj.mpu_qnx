#pragma once

#include <grpcpp/grpcpp.h>
#include <memory>
#include <thread>
#include <mutex>
#include <atomic>
#include <iostream>

#include "chery_ads_sr.grpc.pb.h"
#include "data_source.h"

namespace chery {
namespace examples {

class CherySRImpl final : public chery::ads::sense::relity::Chery_SR_Service::CallbackService {
 public:
  explicit CherySRImpl(std::shared_ptr<DataSource> data_source);

 private:
  // Reactor for streaming SR_Info updates
  class SRDataPushReactor : public grpc::ServerWriteReactor<chery::ads::sense::relity::SR_Info>, public SRStreamObserver {
   public:
    explicit SRDataPushReactor(std::shared_ptr<DataSource> data_source);
    void OnWriteDone(bool ok) override;
    void OnCancel() override;
    void OnDone() override;
    // DataSource notification
    void OnUpdated(int version, const chery::ads::sense::relity::SR_Info& info) override;

   private:
    std::shared_ptr<DataSource> data_source_;
    std::atomic<bool> active_{false};
    std::atomic<bool> pending_write_{false};
    std::mutex write_mu_;
    chery::ads::sense::relity::SR_Info next_reply_;
    int last_version_{0};
    // Coalescing support: store latest update and version while a write is pending
    bool queued_{false};
    chery::ads::sense::relity::SR_Info queued_reply_;
    int queued_version_{0};
  };

  // Helpers macro to declare multiple streaming RPC handlers
#define SR_RPC_REACTOR_OR(x)  grpc::ServerWriteReactor<chery::ads::sense::relity::SR_Info>* x(\
      grpc::CallbackServerContext* context, \
      const chery::ads::sense::relity::chery_request* request) override;

  SR_RPC_REACTOR_OR(NtfEgoFusionPose_Drvg)
  SR_RPC_REACTOR_OR(NtfLaneLineListt_Drvg)
  SR_RPC_REACTOR_OR(NtfEgoPose)
  SR_RPC_REACTOR_OR(NtfFusionMapData)
  SR_RPC_REACTOR_OR(NtfTrafficLightList_Drvg)
  SR_RPC_REACTOR_OR(NtfFreeSpaceList_Drvg)
  SR_RPC_REACTOR_OR(Ntf3DTrafficSignList_Drvg)
  SR_RPC_REACTOR_OR(NtfDynamicObjectList_Drvg)
  SR_RPC_REACTOR_OR(NtfStaticObjectList_Drvg)
  SR_RPC_REACTOR_OR(NtfRoadMarkerList)
  SR_RPC_REACTOR_OR(NtfRoadSurfaceMes)
  SR_RPC_REACTOR_OR(NtfVPASelfBuildMapDate)
  SR_RPC_REACTOR_OR(NtfHPAPathDetail)
  SR_RPC_REACTOR_OR(NtfHPATrainigPathInfo)
  SR_RPC_REACTOR_OR(NtfHPARepalyPathInfo)
  SR_RPC_REACTOR_OR(NtfParkingHMIInfo)
  SR_RPC_REACTOR_OR(NtfParkingSlot_Prkg)
  SR_RPC_REACTOR_OR(NtfHPAStaticObjectList_Prkg)
  SR_RPC_REACTOR_OR(NtfHPAParkingSlot_Prkg)
  SR_RPC_REACTOR_OR(NtfDynamicObjectList_Prkg)
  SR_RPC_REACTOR_OR(NtfStaticObjectList_Prkg)
  SR_RPC_REACTOR_OR(NtfTrajectoryPointInfo)
  SR_RPC_REACTOR_OR(NotifyGeneralObjectList_Drvg)
  SR_RPC_REACTOR_OR(NtfParkingRenderingInfo)
  SR_RPC_REACTOR_OR(NtfDrivingRenderingInfo)

#undef SR_RPC_REACTOR_OR

  // Unary RPCs
  grpc::ServerUnaryReactor* NtfVPASelfBuildMapInfo(
      grpc::CallbackServerContext* context,
      const chery::ads::sense::relity::chery_request* request,
      chery::ads::sense::relity::SR_Info* response) override;

  grpc::ServerUnaryReactor* NtfVPAParkingLotInfo(
      grpc::CallbackServerContext* context,
      const chery::ads::sense::relity::chery_request* request,
      chery::ads::sense::relity::SR_Info* response) override;

 private:
  std::shared_ptr<DataSource> data_source_;
};

}  // namespace examples
}  // namespace chery
