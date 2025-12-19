#include "data_source.h"
#include <iostream>
#include <random>
#include <algorithm>

namespace {
inline std::mt19937& rng_local() {
  static std::mt19937 gen(
      static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count()));
  return gen;
}
inline std::string rand_str_local(int len = 8) {
  static const char alpha[] = "abcdefghijklmnopqrstuvwxyz";
  std::uniform_int_distribution<> d(0, static_cast<int>(sizeof(alpha) - 2));
  std::string s;
  s.reserve(len);
  for (int i = 0; i < len; ++i) s.push_back(alpha[d(rng_local())]);
  return s;
}
inline void fill_random_local(google::protobuf::Message* msg) {
  using namespace google::protobuf;
  const Reflection* refl = msg->GetReflection();
  const Descriptor*  desc = msg->GetDescriptor();
  for (int i = 0; i < desc->field_count(); ++i) {
    const FieldDescriptor* f = desc->field(i);
    if (f->is_map()) {
      for (int j = 0; j < 2; ++j) fill_random_local(refl->AddMessage(msg, f));
      continue;
    }
    if (f->is_repeated()) {
      for (int j = 0; j < 3; ++j) {
        switch (f->cpp_type()) {
          case FieldDescriptor::CPPTYPE_INT32:  refl->AddInt32 (msg, f, (int32_t)rng_local()()); break;
          case FieldDescriptor::CPPTYPE_INT64:  refl->AddInt64 (msg, f, (int64_t)rng_local()()); break;
          case FieldDescriptor::CPPTYPE_UINT32: refl->AddUInt32(msg, f, (uint32_t)rng_local()()); break;
          case FieldDescriptor::CPPTYPE_UINT64: refl->AddUInt64(msg, f, (uint64_t)rng_local()()); break;
          case FieldDescriptor::CPPTYPE_FLOAT:  refl->AddFloat (msg, f, std::uniform_real_distribution<float>(0.f,1.f)(rng_local())); break;
          case FieldDescriptor::CPPTYPE_DOUBLE: refl->AddDouble(msg, f, std::uniform_real_distribution<double>(0.0,1.0)(rng_local())); break;
          case FieldDescriptor::CPPTYPE_STRING: refl->AddString(msg, f, rand_str_local()); break;
          case FieldDescriptor::CPPTYPE_BOOL:   refl->AddBool  (msg, f, (rng_local()() & 1)==0); break;
          case FieldDescriptor::CPPTYPE_ENUM:   refl->AddEnum  (msg, f, f->enum_type()->value(0)); break;
          case FieldDescriptor::CPPTYPE_MESSAGE:
            fill_random_local(refl->AddMessage(msg, f)); break;
        }
      }
    } else {
      switch (f->cpp_type()) {
        case FieldDescriptor::CPPTYPE_INT32:  refl->SetInt32 (msg, f, (int32_t)rng_local()()); break;
        case FieldDescriptor::CPPTYPE_INT64:  refl->SetInt64 (msg, f, (int64_t)rng_local()()); break;
        case FieldDescriptor::CPPTYPE_UINT32: refl->SetUInt32(msg, f, (uint32_t)rng_local()()); break;
        case FieldDescriptor::CPPTYPE_UINT64: refl->SetUInt64(msg, f, (uint64_t)rng_local()()); break;
        case FieldDescriptor::CPPTYPE_FLOAT:  refl->SetFloat (msg, f, std::uniform_real_distribution<float>(0.f,1.f)(rng_local())); break;
        case FieldDescriptor::CPPTYPE_DOUBLE: refl->SetDouble(msg, f, std::uniform_real_distribution<double>(0.0,1.0)(rng_local())); break;
        case FieldDescriptor::CPPTYPE_STRING: refl->SetString(msg, f, rand_str_local()); break;
        case FieldDescriptor::CPPTYPE_BOOL:   refl->SetBool  (msg, f, (rng_local()() & 1)==0); break;
        case FieldDescriptor::CPPTYPE_ENUM: {
          const EnumDescriptor* e = f->enum_type();
          int idx = e->value_count() ? (rng_local()() % e->value_count()) : 0;
          refl->SetEnum(msg, f, e->value(idx));
          break;
        }
        case FieldDescriptor::CPPTYPE_MESSAGE:
          fill_random_local(refl->MutableMessage(msg, f)); break;
      }
    }
  }
}
}  // anonymous

namespace chery {
namespace examples {

DataSource::DataSource() : version_(0), running_(true) {
  update_thread_ = std::thread([this]() {
    using clock = std::chrono::steady_clock;
    auto next = clock::now();
    const auto period = std::chrono::milliseconds(100);
    while (running_) {
      next += period;
      std::this_thread::sleep_until(next);
      if (!running_) break;
      int ver;
      {
        std::lock_guard<std::mutex> lock(mu_);
        ver = ++version_;
        GenerateRandomSRInfo();
        GenerateRandomControlState();
      }
      // Notify observers outside of data lock, every 100ms for both
      NotifySRObservers(ver);
      NotifyControlObservers(ver);
    }
  });
}

DataSource::~DataSource() {
  running_ = false;
  if (update_thread_.joinable()) {
    update_thread_.join();
  }
}

std::string DataSource::GetLatestData() {
  std::lock_guard<std::mutex> lock(mu_);
  return std::string("Data version: ") + std::to_string(version_);
}

chery::ads::sense::relity::SR_Info DataSource::getSR_Info() {
  std::lock_guard<std::mutex> lock(mu_);
  return sr_info_;
}

int DataSource::getVersion() { return version_.load(); }

chery::ads::control::Apa_State_Machine DataSource::getControlState() {
  std::lock_guard<std::mutex> lock(mu_);
  return ctrl_state_;
}

void DataSource::GenerateRandomSRInfo() {
  sr_info_.Clear();
  fill_random_local(&sr_info_);
}

void DataSource::GenerateRandomControlState() {
  ctrl_state_.Clear();
  // 简单随机填充，真实项目可替换为实际状态数据源
  fill_random_local(&ctrl_state_);
}

void DataSource::RegisterSRObserver(SRStreamObserver* obs) {
  std::lock_guard<std::mutex> lk(obs_mu_);
  sr_observers_.push_back(obs);
}

void DataSource::UnregisterSRObserver(SRStreamObserver* obs) {
  std::lock_guard<std::mutex> lk(obs_mu_);
  sr_observers_.erase(std::remove(sr_observers_.begin(), sr_observers_.end(), obs), sr_observers_.end());
}

void DataSource::RegisterControlObserver(ControlStreamObserver* obs) {
  std::lock_guard<std::mutex> lk(obs_mu_);
  ctrl_observers_.push_back(obs);
}

void DataSource::UnregisterControlObserver(ControlStreamObserver* obs) {
  std::lock_guard<std::mutex> lk(obs_mu_);
  ctrl_observers_.erase(std::remove(ctrl_observers_.begin(), ctrl_observers_.end(), obs), ctrl_observers_.end());
}

void DataSource::NotifySRObservers(int version) {
  chery::ads::sense::relity::SR_Info info;
  {
    std::lock_guard<std::mutex> lock(mu_);
    info = sr_info_;
  }
  std::vector<SRStreamObserver*> observers;
  {
    std::lock_guard<std::mutex> lk(obs_mu_);
    observers = sr_observers_;
  }
  for (auto* o : observers) {
    if (!o) continue;
    o->OnUpdated(version, info);
  }
}

void DataSource::NotifyControlObservers(int version) {
  std::vector<ControlStreamObserver*> observers;
  {
    std::lock_guard<std::mutex> lk(obs_mu_);
    observers = ctrl_observers_;
  }
  chery::ads::control::Apa_State_Machine state;
  {
    std::lock_guard<std::mutex> lock(mu_);
    state = ctrl_state_;
  }
  for (auto* o : observers) {
    if (!o) continue;
    o->OnUpdated(version, state);
  }
}

}  // namespace examples
}  // namespace chery
