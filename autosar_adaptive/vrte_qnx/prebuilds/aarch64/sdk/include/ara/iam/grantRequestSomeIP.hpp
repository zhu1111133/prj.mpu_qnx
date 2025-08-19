// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANTREQUESTSOMEIP_HPP
#define GRANTREQUESTSOMEIP_HPP

#include "grantCOMPSomeIP.hpp"
#include "grantRequest.hpp"
#include "grantstore.hpp"

namespace ara {
namespace iam {
namespace grantrequest {

class GrantRequestSomeIP
    : public ara::iam::grantrequest::IGrantRequest<std::string> {
public:
  GrantRequestSomeIP(
      std::shared_ptr<
          ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>>
          store,
      bool isAccessEnabled);
  ~GrantRequestSomeIP() = default;

  GrantRequestSomeIP(const GrantRequestSomeIP &);

  /* RULECHECKER_comment(1, 3, check_inherited_member_function_hidden, "AZB
     58869 -The function signature is different from the base class, so it's not
     hiding.", false); */
  GrantRequestSomeIP &operator=(const GrantRequestSomeIP &);

  GrantRequestSomeIP(GrantRequestSomeIP &&) ;
  /* RULECHECKER_comment(1, 3, check_inherited_member_function_hidden,"AZB
     58869 -The function signature is different from the base class, so
     it's not hiding.", false); */
  GrantRequestSomeIP &operator=(GrantRequestSomeIP &&);

  /// @brief Checks for the permission for OfferService request based on grant
  /// @param[in] subject The subject of the grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] instanceId The instance ID of the PIPC grant.
  /// @retval  true if permission granted
  /// @retval false if permission denied
  bool IsGrantedOfferService(const std::string subject,
                             const uint16_t ServiceId,
                             const uint32_t InstanceId) const override;

  /// @brief Checks for the permission for FindService request based on grant
  /// @param[in] subject The subject of the grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] operation The operation type of the PIPC grant.
  /// @retval  true if permission granted
  /// @retval false if permission denied
  bool IsGrantedFindService(const std::string subject, const uint16_t ServiceId,
                            const uint32_t InstanceId) const override;

  /// @brief Checks for the permission for method, event, field request based on
  /// grant
  /// @param[in] subject The subject of the grant.
  /// @param[in] serviceId The service ID of the PIPC grant.
  /// @param[in] instanceId The instance ID of the PIPC grant.
  /// @param[in] operationId The operation ID of the PIPC grant.
  /// @retval  true if permission granted
  /// @retval false if permission denied
  bool IsGrantedRequiredComponent(const std::string subject,
                                  const uint16_t ServiceId,
                                  const uint32_t InstanceId,
                                  const uint16_t ComponentID) const override;

private:
  std::shared_ptr<
      ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>>
      m_store;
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
  IsGrantExists(const std::string subject, const uint64_t ServiceId,
                const uint64_t InstanceId, const uint64_t OperationId,
                const ara::iam::grant::Operations Operation) const override;
};

} // namespace grantrequest
} // namespace iam
} // namespace ara

#endif // GRANTREQUESTSOMEIP_HPP
