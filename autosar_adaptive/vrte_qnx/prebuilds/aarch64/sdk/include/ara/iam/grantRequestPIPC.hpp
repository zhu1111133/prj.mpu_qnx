// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANTREQUESTPIPC_HPP
#define GRANTREQUESTPIPC_HPP

#include "grantCOMPIPC.hpp"
#include "grantRequest.hpp"
#include "grantstore.hpp"

namespace ara {
namespace iam {
namespace grantrequest {
/// @class GrantRequestPIPC
/// @brief Handles the PIPC request and  Grant permission
class GrantRequestPIPC
    : public ara::iam::grantrequest::IGrantRequest<uint64_t> {
public:
  /// @brief Constructor for GrantRequestPIPC.
  /// @param[in] store The shared pointer to the GrantStore object for PIPC
  /// @param[in] isAccessEnabled A boolean value to indicate if the Local
  /// Access Control is enabled or not
  GrantRequestPIPC(
      std::shared_ptr<
          ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC>>
          store,
      const bool isAccessEnabled);

  ~GrantRequestPIPC() = default;

  /// @brief Default copy constructor.
  ///
  /// @param[in] rhs The GrantRequestPIPC object to copy from.
  GrantRequestPIPC(GrantRequestPIPC const &);

  /// @brief Default copy assignment operator.
  ///
  /// @param[in] rhs The GrantRequestPIPC object to assign from.
  ///
  /// @returns A reference to the assigned GrantRequestPIPC object.

  /* RULECHECKER_comment(1, 3, check_inherited_member_function_hidden,"AZB-
     58869 -The function signature is different from the base class, so
     it's not hiding.", false); */
  GrantRequestPIPC &operator=(GrantRequestPIPC const &);

  /// @brief Default move constructor.
  ///
  /// @param[in] rhs The GrantRequestPIPC object to move from.
  GrantRequestPIPC(GrantRequestPIPC &&);

  /// @brief Default move assignment operator.
  ///
  /// @param[in] rhs The GrantRequestPIPC object to assign from.
  ///
  /// @returns A reference to the assigned GrantRequestPIPC object.
  
  /* RULECHECKER_comment(1, 3, check_inherited_member_function_hidden,"AZB-
     58869 -The function signature is different from the base class, so
     it's not hiding.", false); */
  GrantRequestPIPC &operator=(GrantRequestPIPC &&);

  /// @brief Checks for the permission for OfferService request based on grant
  /// @param[in] subject The subject of the grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] instanceId The instance ID of the PIPC grant.
  /// @retval  true if permission granted
  /// @retval false if permission denied
  bool IsGrantedOfferService(const uint64_t subject, const uint16_t ServiceId,
                             const uint32_t InstanceId) const override;

  /// @brief Checks for the permission for FindService request based on grant
  /// @param[in] subject The subject of the grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] operation The operation type of the PIPC grant.
  /// @retval  true if permission granted
  /// @retval false if permission denied
  bool IsGrantedFindService(const uint64_t subject, const uint16_t ServiceId,
                            const uint32_t InstanceId) const override;

  /// @brief Checks for the permission for method, event, field request based on
  /// grant
  /// @param[in] subject The subject of the grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] instanceId The instance ID of the PIPC grant.
  /// @param[in] operationId The operation ID of the PIPC grant.
  /// @retval  true if permission granted
  /// @retval false if permission denied
  bool IsGrantedRequiredComponent(const uint64_t subject,
                                  const uint16_t ServiceId,
                                  const uint32_t InstanceId,
                                  const uint16_t ComponentID) const override;

private:
  std::shared_ptr<ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC>>
      m_store = nullptr;

  /// Variable to hold status of Access Control.
  bool m_isAccessEnabled;

protected:
  /// @brief Check if the grant exists for the grant request.
  /// @param[in] subject The subject of the PIPC grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] instanceId The instance ID of the PIPC grant.
  /// @param[in] operationId The operation ID of the PIPC grant.
  /// @param[in] operation The operation type of the PIPC grant.
  /// @returns true if the grant exists, otherwise false.
  bool
  IsGrantExists(const uint64_t subject, const uint64_t ServiceId,
                const uint64_t InstanceId, const uint64_t OperationId,
                const ara::iam::grant::Operations Operation) const override;
};

} // namespace grantrequest
} // namespace iam
} // namespace ara
#endif // GRANTREQUESTPIPC_HPP
