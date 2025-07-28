// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include "grantRequestSomeIP.hpp"

namespace ara
{
    namespace iam
    {
        namespace grantrequest
        {

            GrantRequestSomeIP::GrantRequestSomeIP(

                std::shared_ptr<ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>> store, bool isAccessEnabled)
                : IGrantRequest(), m_store(store),
                  m_isAccessEnabled(isAccessEnabled)
            {
            }

            bool GrantRequestSomeIP::IsGrantExists(const std::string subject,
                                                   const uint64_t ServiceId,
                                                   const uint64_t InstanceId,
                                                   const uint64_t OperationId,
                                                   const ara::iam::grant::Operations Operation) const
            {
            }
            bool GrantRequestSomeIP::IsGrantedOfferService(const std::string subject, const uint16_t ServiceId, const uint32_t InstanceId) const
            {
                uint64_t OperationId = 0x10;
                return this->IsGrantExists(subject, ServiceId, InstanceId, OperationId, ara::iam::grant::Operations::offerService);
            }

            bool GrantRequestSomeIP::IsGrantedFindService(const std::string subject, const uint16_t ServiceId, const uint32_t InstanceId) const
            {
                uint64_t OperationId = 0x20;
                return this->IsGrantExists(subject, ServiceId, InstanceId, OperationId, ara::iam::grant::Operations::findService);
            }

            bool GrantRequestSomeIP::IsGrantedRequiredComponent(const std::string subject, const uint16_t ServiceId, const uint32_t InstanceId, const uint16_t ComponentID) const
            {
                return this->IsGrantExists(subject, ServiceId, InstanceId, ComponentID, ara::iam::grant::Operations::MethodEventField);
            }

        } // namespace grantrequest
    }     // namespace iam
} // namespace ara
