// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include "grantRequestPIPC.hpp"

namespace ara
{
  namespace iam
  {
    namespace grantrequest
    {

      GrantRequestPIPC::GrantRequestPIPC(std::shared_ptr<ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC>> store,
                                         const bool isAccessEnabled)
          : IGrantRequest(), m_store(store),
            m_isAccessEnabled(isAccessEnabled) {}

      bool GrantRequestPIPC::IsGrantExists(const uint64_t subject,
                                           const uint64_t ServiceId,
                                           const uint64_t InstanceId,
                                           const uint64_t OperationId,
                                           const ara::iam::grant::Operations Operation) const
      {
      }

      bool GrantRequestPIPC::IsGrantedOfferService(const uint64_t subject, const uint16_t ServiceId, const uint32_t InstanceId) const
      {
        uint64_t OperationId = 0x00;
        return this->IsGrantExists(subject, ServiceId, InstanceId, OperationId, ara::iam::grant::Operations::offerService);
      }

      bool GrantRequestPIPC::IsGrantedFindService(const uint64_t subject, const uint16_t ServiceId, const uint32_t InstanceId) const
      {
        uint64_t OperationId = 0x20;
        return this->IsGrantExists(subject, ServiceId, InstanceId, OperationId, ara::iam::grant::Operations::findService);
      }

      bool GrantRequestPIPC::IsGrantedRequiredComponent(const uint64_t subject, const uint16_t ServiceId, const uint32_t InstanceId, const uint16_t ComponentID) const
      {
        return this->IsGrantExists(subject, ServiceId, InstanceId, ComponentID, ara::iam::grant::Operations::MethodEventField);
      }

    } // namespace grantrequest
  }   // namespace iam
} // namespace ara
