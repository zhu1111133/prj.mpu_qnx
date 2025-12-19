#pragma once

#include <atomic>
#include <chrono>
#include <mutex>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <google/protobuf/message.h>
#include "chery_ads_sr.grpc.pb.h"
#include "chery_ads_control.grpc.pb.h"

namespace chery {
namespace examples {

// Observer for SR stream updates
class SRStreamObserver {
 public:
  virtual void OnUpdated(int version, const chery::ads::sense::relity::SR_Info& info) = 0;
  virtual ~SRStreamObserver() = default;
};

// Observer for Control periodic ticks
class ControlStreamObserver {
 public:
  // 统一接口形态：传递版本号与控制数据
  virtual void OnUpdated(int version, const chery::ads::control::Apa_State_Machine& state) = 0;
  virtual ~ControlStreamObserver() = default;
};

class DataSource {
 public:
  DataSource();
  ~DataSource();

  std::string GetLatestData();
  chery::ads::sense::relity::SR_Info getSR_Info();
  int getVersion();
  chery::ads::control::Apa_State_Machine getControlState();

  // Observer management
  void RegisterSRObserver(SRStreamObserver* obs);
  void UnregisterSRObserver(SRStreamObserver* obs);
  void RegisterControlObserver(ControlStreamObserver* obs);
  void UnregisterControlObserver(ControlStreamObserver* obs);

 private:
  void GenerateRandomSRInfo();
  void GenerateRandomControlState();
  void NotifySRObservers(int version);
  void NotifyControlObservers(int version);

  std::atomic<int> version_{0};
  std::atomic<bool> running_{false};
  std::mutex mu_;
  std::thread update_thread_;
  chery::ads::sense::relity::SR_Info sr_info_;
  chery::ads::control::Apa_State_Machine ctrl_state_;

  // Observers
  std::mutex obs_mu_;
  std::vector<SRStreamObserver*> sr_observers_;
  std::vector<ControlStreamObserver*> ctrl_observers_;
};

}  // namespace examples
}  // namespace chery
