// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANTCOMPIPCOBJECT_HPP
#define GRANTCOMPIPCOBJECT_HPP

#include <cstdint>
#include <iostream>

namespace ara {
namespace iam {
namespace grant {

/* Different Operations provided by COM*/
enum class Operations : std::uint8_t {
  offerService = 0,
  findService,
  MethodEventField,
  NoOperation
};

/// @class GrantReqCOMPIPCObject
/// @brief Handles the attributes to check the grant permission

/* T1, T2, T3 depends on the MW techology, SomeIP, DDS etc*/
template <typename T1, typename T2, typename T3> class GrantReqCOMObject final {
private:
  T1 ServiceId;
  T2 InstanceId;
  T3 OperationId;
  Operations Operation;

public:
  /* RULECHECKER_comment(1, 2, check_max_parameters,"Cannot reduce the
   * parameters number any further", true) */
  GrantReqCOMObject(const T1 ServiceId, const T2 InstanceId,
                    const T3 OperationId, const Operations Operation)
      : ServiceId(ServiceId), InstanceId(InstanceId), OperationId(OperationId),
        Operation(Operation){};

  /// @brief Checks if service Id and operation Id are equal
  /// @retval  true if service Id and operation Id are equal
  /// @retval false if service Id and operation Id are different

  bool operator==(const GrantReqCOMObject &lhs) const {
    if ((lhs.ServiceId == ServiceId) && (lhs.InstanceId == InstanceId) &&
        (lhs.OperationId == OperationId) && (lhs.Operation == Operation)) {
      return true;
    }
    return false;
  }
  ~GrantReqCOMObject() = default;
  GrantReqCOMObject(const GrantReqCOMObject &rhs) = default;
  GrantReqCOMObject &operator=(const GrantReqCOMObject &) = default;
  GrantReqCOMObject(GrantReqCOMObject &&rhs) = default;
  GrantReqCOMObject &operator=(GrantReqCOMObject &&) = default;

  /// @brief Returns service Id
  /// @retval service Id
  T1 getServiceId() const { return this->ServiceId; }

  /// @brief Returns Instance Id
  /// @retval Instance Id
  T1 getInstanceId() const { return this->InstanceId; }

  /// @brief Returns Operation Id
  /// @retval Operation Id
  T1 getOperationId() const { return this->OperationId; }
};

/// @brief method overide for LogStream of grant ServiceId and grant OperationId
/// @param[in] grantReq
/// @retval  LogStream
template <typename T1, typename T2, typename T3>
ara::log::LogStream &operator<<(ara::log::LogStream &logStream,
                                const GrantReqCOMObject<T1, T2, T3> &grantReq) {
  logStream << " ServiceId-> " << grantReq.getServiceId() << " InstanceId-> "
            << grantReq.getInstanceId() << " OperationId-> "
            << grantReq.getOperationId();
  return logStream;
}

} // namespace grant
} // namespace iam
} // namespace ara

#endif // GRANTCOMPIPCOBJECT_HPP
