//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#include "can_hal_impl.h"
#pragma GCC diagnostic pop
#include <memory>
#include <mutex>
#include <unordered_set>
#if defined __linux__
#include <linux/can.h>
#endif
#include "basic_comp/comps_mgr.h"
#include "utils/file_utils.h"
#include "utils/json_util.h"
#include "utils/log_utils.h"
#include "canhal/msg_type.h"
#include "canhal/hobot_can_hal.h"

namespace hobot {
namespace canhal {
//coverity[autosar_cpp14_a3_3_2_violation:SUPPRESS]
static const std::string node_profile = "./config/nodes.json";
//coverity[autosar_cpp14_a3_3_2_violation:SUPPRESS]
static const std::string channel_profile = "./config/channels.json";

std::shared_ptr<CanHal> CanHal::Instance() {
//coverity[autosar_cpp14_a3_3_2_violation:SUPPRESS]
  static std::shared_ptr<CanHal> instance(new CanHalImpl);
  return instance;
}

ErrorCode CanHalImpl::Init() {
  CAN_LOG_T("Enter CanHalImpl::Init");
  if (inited_.load()) {
    CAN_LOG_I("canhal has inited");
    return ErrorCode::ERROR_CODE_SUCCESS;
  }
  // init channels
  if (!FileUtils::IsFileExist(channel_profile)) {
    CAN_LOG_E("%s is not exist.", channel_profile.c_str());
    return ErrorCode::ERROR_CODE_CONFIG_FILE_NOT_EXIST;
  }

  // init node
  if (!FileUtils::IsFileExist(node_profile)) {
    CAN_LOG_E("%s is not exist.", node_profile.c_str());
    return ErrorCode::ERROR_CODE_CONFIG_FILE_NOT_EXIST;
  }
  auto node_root = JSONUtil::ParseJson(node_profile);
  if (!NodeTargetValid(node_root)) {
    return ErrorCode::ERROR_CODE_CONFIG_FILE_INVALID;
  }

  auto channel_root = JSONUtil::ParseJson(channel_profile);
  auto ret = CompsMgr::Instance().Init(channel_root);
  if (ret != ErrorCode::ERROR_CODE_SUCCESS) {
    CAN_LOG_E("CompsMgr Init failed");
    return ret;
  }

  if (node_root.contains("nodes") && node_root["nodes"].is_array()) {
    nlohmann::json nodes = node_root["nodes"];
    for (const auto &node : nodes) {
      auto create_ret = CreateAndInitNode(node);
      if (ErrorCode::ERROR_CODE_SUCCESS != create_ret) {
        return create_ret;
      }
    }
    if (!read_nodes.empty() || !write_nodes.empty()) {
      inited_.store(true);
      return ErrorCode::ERROR_CODE_SUCCESS;
    }
  }
  return ErrorCode::ERROR_CODE_CONFIG_FILE_INVALID;
}

int32_t CanHalImpl::SendMsg(const std::string target, RawPack &data) {
  CAN_LOG_D("Enter CanHalImpl::SendMsg, target is %s", target.c_str());
  if (0U != write_nodes.count(target)) {
    return write_nodes[target]->SendMsg(data);
  }
  CAN_LOG_E("Enter CanHalImpl::SendMsg failed, target is %s", target.c_str());
  return static_cast<int32_t>(ErrorCode::ERROR_CODE_TARGET_NOT_EXIST);
}

ErrorCode CanHalImpl::RecvMsg(const std::string target, RawPack &data) {
  CAN_LOG_D("Enter CanHalImpl::RecvMsg, target is %s", target.c_str());
  if (0U != read_nodes.count(target)) {
    return read_nodes[target]->RecvMsg(data);
  }
  return ErrorCode::ERROR_CODE_TARGET_NOT_EXIST;
}

int32_t CanHalImpl::SendMsg(const std::string target, CanFramePack &data) {
  CAN_LOG_D("Enter CanHalImpl::SendMsg, target is %s", target.c_str());
  if (0U != write_nodes.count(target)) {
    return write_nodes[target]->SendMsg(data);
  }
  CAN_LOG_E("Enter CanHalImpl::SendMsg failed, target is %s", target.c_str());
  return static_cast<int32_t>(ErrorCode::ERROR_CODE_TARGET_NOT_EXIST);
}

ErrorCode CanHalImpl::RecvMsg(const std::string target, CanFramePack &data) {
  CAN_LOG_D("Enter CanHalImpl::RecvMsg, target is %s", target.c_str());
  if (0U != read_nodes.count(target)) {
    return read_nodes[target]->RecvMsg(data);
  }
  CAN_LOG_E("target [%s] is not exist", target.c_str());
  return ErrorCode::ERROR_CODE_TARGET_NOT_EXIST;
}

int32_t CanHalImpl::SendMsg(const std::string target, CanConfigPack &data) {
  CAN_LOG_D("Enter CanHalImpl::SendMsg, target is %s", target.c_str());
  if (0U != write_nodes.count(target)) {
    return write_nodes[target]->SendMsg(data);
  }
  CAN_LOG_E("Enter CanHalImpl::SendMsg failed, target is %s", target.c_str());
  return static_cast<int32_t>(ErrorCode::ERROR_CODE_TARGET_NOT_EXIST);
}

ErrorCode CanHalImpl::Deinit() {
  CAN_LOG_T("Enter CanHalImpl::Deinit");
  for (const auto &pair : read_nodes) {
    CAN_LOG_I("Deinit node: %s", pair.first.c_str());
    auto sessio_ptr = pair.second;
    if (nullptr != pair.second) {
      sessio_ptr->Deinit();
    }
  }

  for (const auto &pair : write_nodes) {
    CAN_LOG_I("Deinit node: %s", pair.first.c_str());
    auto sessio_ptr = pair.second;
    if (nullptr != pair.second) {
      sessio_ptr->Deinit();
    }
  }
  inited_.store(false);
  return CompsMgr::Instance().Deinit();
}

ErrorCode CanHalImpl::CreateAndInitNode(const nlohmann::json &node) {
  CAN_LOG_T("Enter CanHalImpl::CreateAndInitNode");

  if (node.empty()) {
    return ErrorCode::ERROR_CODE_CONFIG_FILE_INVALID;
  }
  bool enable = false;
  if (node.contains("enable") && node["enable"].is_boolean()) {
    enable = node["enable"];
  }
  if (!enable) {
    CAN_LOG_D("node [%d] is not enable", node.value<int>("id", 0));
    return ErrorCode::ERROR_CODE_SUCCESS;
  }

  CAN_LOG_D("node [%d] is enable", node.value<int>("id", 0));
  auto node_ptr = std::make_shared<Node>();
  if (ErrorCode::ERROR_CODE_SUCCESS == node_ptr->Init(node)) {
    auto target_dev = node_ptr->GetTarget();
    const NodeMode &mode = node_ptr->GetNodeMode();
    if (NodeMode::NODE_MODE_R == mode || NodeMode::NODE_MODE_RW == mode) {
      read_nodes[target_dev] = node_ptr;
      CAN_LOG_D("insert read node for target: %s", target_dev.c_str());
    }
    if (NodeMode::NODE_MODE_W == mode || NodeMode::NODE_MODE_RW == mode) {
      write_nodes[target_dev] = node_ptr;
      CAN_LOG_D("insert write node for target: %s", target_dev.c_str());
    }
    return ErrorCode::ERROR_CODE_SUCCESS;
  } else {
    CAN_LOG_E("Init Node failed.");
  }
  CAN_LOG_E("Create Or Init node failed.");
  return ErrorCode::ERROR_CODE_UNKNOWN;
}

bool CanHalImpl::NodeTargetValid(const nlohmann::json &nodes) {
  std::unordered_set<std::string> targets_tmp;
  if (nodes.is_null() || !nodes.contains("nodes")) {
    CAN_LOG_E("invalid nodes.json");
    return false;
  }
  for (auto node : nodes["nodes"]) {
    bool enable = node.value("enable", false);
    if (enable && node.contains("target") && node["target"].is_string()) {
      std::string target_name = node.at("target");
      if (target_name.empty()) {
        CAN_LOG_W("target: [%s] is empty", target_name.c_str());
        return false;
      }
      CAN_LOG_D("target: %s", target_name.c_str());
      if (targets_tmp.find(target_name) != targets_tmp.end()) {
        CAN_LOG_E("nodes.json is not valid: target [%s] is not unique",
                  target_name.c_str());
        return false;
      }
      targets_tmp.emplace(target_name);
    }
  }
  return true;
}
}  // namespace canhal
}  // namespace hobot


// C 接口函数的实现
extern "C" {

//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canInit_()
{
  auto canHalObj = hobot::canhal::CanHal::Instance();
  auto ret = canHalObj->Init();
  return static_cast<int>(ret);
}

//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
void canDeInit_()
{
  auto canHalObj = hobot::canhal::CanHal::Instance();
  canHalObj->Deinit();
}

//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canRecvMsgRaw_(const char *target, uint8_t *rx_buf, hobot::canhal::Pack_Info *pack)
{
  if (nullptr == target || nullptr == rx_buf || nullptr == pack || (pack->length == 0U)) {
    CAN_LOG_E("Parameter pointer was null target:%p rx_buf:%p pack:%p or frame number was 0\n",
              target, rx_buf, pack);
    return static_cast<int>(hobot::canhal::ErrorCode::ERROR_CODE_SEND_INVALID_PTR);
  }
  auto canHalObj = hobot::canhal::CanHal::Instance();
  hobot::canhal::RawPack data_pack(static_cast<int32_t>(pack->length));
  auto ret = canHalObj->RecvMsg(target, data_pack);
  //coverity[autosar_cpp14_m5_0_4_violation:SUPPRESS]
  pack->soc_ts = data_pack.GetTimestamp();
  pack->data_num =  static_cast<uint32_t>(data_pack.GetDataLen());

  if (pack->length < pack->data_num) {
    memcpy(rx_buf, data_pack.GetUserBufPtr(), static_cast<std::uint64_t>(pack->length));
  }
  else {
    memcpy(rx_buf, data_pack.GetUserBufPtr(), static_cast<std::uint64_t>(pack->data_num));
  }
  return static_cast<int>(ret);
}

//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canSendMsgRaw_(const char *target, uint8_t *tx_buf, hobot::canhal::Pack_Info *pack)
{
  if (nullptr == target || nullptr == tx_buf || nullptr == pack || (pack->data_num == 0U)) {
    CAN_LOG_E("Parameter pointer was null target:%p tx_buf:%p pack:%p or frame number was 0\n",
              target, tx_buf, pack);
    return static_cast<int>(hobot::canhal::ErrorCode::ERROR_CODE_SEND_INVALID_PTR);
  }
  auto canHalObj = hobot::canhal::CanHal::Instance();
  hobot::canhal::RawPack data_pack(static_cast<int32_t>(pack->data_num));
  //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
  memcpy(data_pack.GetUserBufPtr(), reinterpret_cast<uint8_t *>(tx_buf),
          static_cast<std::uint64_t>( pack->data_num));
  data_pack.SetDataLen(static_cast<int32_t>(pack->data_num));
  auto ret = canHalObj->SendMsg(target, data_pack);

  return static_cast<int>(ret);
}

//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canRecvMsgFrame_(const char *target, hobot::canhal::CanFrame *frame, hobot::canhal::Pack_Info *pack)
{
  if (nullptr == target || nullptr == frame || nullptr == pack || (pack->length == 0U)) {
    CAN_LOG_E("Parameter pointer was null target:%p frame:%p pack:%p or frame number was 0\n",
              target, frame, pack);
    return static_cast<int>(hobot::canhal::ErrorCode::ERROR_CODE_SEND_INVALID_PTR);
  }
  auto canHalObj = hobot::canhal::CanHal::Instance();
  hobot::canhal::CanFramePack data_pack(static_cast<int32_t>(pack->length));
  auto ret = canHalObj->RecvMsg(target, data_pack);

  pack->soc_ts = static_cast<uint64_t>(data_pack.GetTimestamp());
  pack->data_num = static_cast<uint32_t>(data_pack.GetDataLen());
  pack->mcu_ts = static_cast<uint64_t>(data_pack.GetMcuTimestamp());

  if (pack->length < pack->data_num) {
    memcpy(frame, data_pack.GetUserBufPtr(), static_cast<std::uint64_t>(sizeof(hobot::canhal::CanFrame)) * static_cast<std::uint64_t>(pack->length));
  }
  else {
    memcpy(frame, data_pack.GetUserBufPtr(), static_cast<std::uint64_t>(sizeof(hobot::canhal::CanFrame)) * static_cast<std::uint64_t>(pack->data_num));
  }
  return static_cast<int>(ret);
}

//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canSendMsgFrame_(const char *target, hobot::canhal::CanFrame *frame, hobot::canhal::Pack_Info *pack)
{
  if (nullptr == target || nullptr == frame || nullptr == pack || (pack->data_num == 0U)) {
    CAN_LOG_E("Parameter pointer was null target:%p frame:%p pack:%p or frame number was 0\n",
              target, frame, pack);
    return static_cast<int32_t>(hobot::canhal::ErrorCode::ERROR_CODE_SEND_INVALID_PTR);
  }
  auto canHalObj = hobot::canhal::CanHal::Instance();
  hobot::canhal::CanFramePack data_pack(static_cast<int32_t>(pack->data_num));
  //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
  memcpy(data_pack.GetUserBufPtr(), reinterpret_cast<uint8_t *>(frame),
           static_cast<std::uint64_t>(pack->data_num) * static_cast<std::uint64_t>(sizeof(hobot::canhal::CanFrame)));
  data_pack.SetDataLen(static_cast<int32_t>(pack->data_num));
  auto ret = canHalObj->SendMsg(target, data_pack);
  return static_cast<int>(ret);
}

//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canSendMsgConfig_(const char *target, hobot::canhal::Can_Config_Filter_Type *filter, hobot::canhal::Pack_Info *pack)
{
  if (nullptr == target || nullptr == filter || nullptr == pack || (pack->data_num == 0U)) {
    CAN_LOG_E("Parameter pointer was null target:%p filter:%p pack:%p or filter number was 0\n",
              target, filter, pack);
    return static_cast<int>(hobot::canhal::ErrorCode::ERROR_CODE_SEND_INVALID_PTR);
  }
  auto canHalObj = hobot::canhal::CanHal::Instance();
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  uint8_t filter_space = static_cast<uint8_t>(pack->data_num / sizeof(hobot::canhal::Can_Config_Filter_Type));
  //CAN_LOG_I("data_num:%d sizeof Filter:%d filter_space:%d ",pack->data_num, sizeof(hobot::canhal::Can_Config_Filter_Type), filter_space);
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  hobot::canhal::CanConfigPack data_pack(static_cast<int32_t>(filter_space + 1U));
  //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
  memcpy(data_pack.GetUserBufPtr(), reinterpret_cast<uint8_t *>(filter), static_cast<std::uint64_t>(pack->data_num));
  data_pack.SetDataLen(static_cast<int32_t>(pack->data_num));
  auto ret = canHalObj->SendMsg(target, data_pack);
  return static_cast<int>(ret);
}

}
