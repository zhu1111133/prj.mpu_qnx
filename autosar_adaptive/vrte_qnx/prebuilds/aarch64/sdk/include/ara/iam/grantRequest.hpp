// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANTREQUEST_HPP
#define GRANTREQUEST_HPP

#include "grantCOMObject.hpp"
#include <memory>

namespace ara {
namespace iam {
namespace grantrequest {

/// @class GrantRequest
/// @brief Handles the request and  Grant permission

/*  Grant Requested by PEP */
template <typename T> class IGrantRequest {

public:
  IGrantRequest() = default;

  virtual ~IGrantRequest() = default;

  /// @brief Checks for the permission for OfferService request based on grant
  /// @param[in] subject The subject of the grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] instanceId The instance ID of the PIPC grant.
  /// @retval  true if permission granted
  /// @retval false if permission denied
  virtual bool IsGrantedOfferService(const T subject, const uint16_t ServiceId,
                                     const uint32_t InstanceId) const = 0;

  /// @brief Checks for the permission for FindService request based on grant
  /// @param[in] subject The subject of the grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] operation The operation type of the PIPC grant.
  /// @retval  true if permission granted
  /// @retval false if permission denied
  virtual bool IsGrantedFindService(const T subject, const uint16_t ServiceId,
                                    const uint32_t InstanceId) const = 0;

  /// @brief Checks for the permission for method, event, field request based on
  /// grant
  /// @param[in] subject The subject of the grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] instanceId The instance ID of the PIPC grant.
  /// @param[in] operationId The operation ID of the PIPC grant.
  /// @retval  true if permission granted
  /// @retval false if permission denied
  virtual bool IsGrantedRequiredComponent(const T subject,
                                          const uint16_t ServiceId,
                                          const uint32_t InstanceId,
                                          const uint16_t ComponentID) const = 0;

protected:
  IGrantRequest(IGrantRequest const &) = default;
  IGrantRequest &operator=(IGrantRequest const &) = default;
  IGrantRequest(IGrantRequest &&) = default;
  IGrantRequest &operator=(IGrantRequest &&) = default;

  /// @brief Checks for the permission for request based on grant
  /// @param[in] subject The subject of the grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] instanceId The instance ID of the PIPC grant.
  /// @param[in] operationId The operation ID of the PIPC grant.
  /// @param[in] operation The operation type of the PIPC grant.
  /// @retval  true if permission granted
  /// @retval false if permission denied
  virtual bool IsGrantExists(const T subject, const uint64_t ServiceId,
                             const uint64_t InstanceId,
                             const uint64_t OperationId,
                             const grant::Operations Operation) const = 0;
};

} // namespace grantrequest
} // namespace iam
} // namespace ara

#endif
