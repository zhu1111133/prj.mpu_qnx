// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include "grantCOMPIPC.hpp"

namespace ara
{
    namespace iam
    {
        namespace grant
        {

            GrantPIPC::GrantPIPC(const uint64_t subject, uint64_t ServiceId,
                                 uint64_t InstanceId, uint64_t OperationId,
                                 Operations operation)
                : m_grantPIPC(subject, GrantReqCOMObject<uint64_t, uint64_t, uint64_t>(
                                           ServiceId, InstanceId, OperationId, operation))
            {
            }
            GrantPIPC::GrantPIPC(const GrantPIPC &rhs) : m_grantPIPC(rhs.m_grantPIPC)
            {
            }
            const Grant<uint64_t, GrantReqCOMObject<uint64_t, uint64_t, uint64_t>> &
            GrantPIPC::getGrant(void) const
            {
                return m_grantPIPC;
            }

            bool GrantPIPC::operator==(const GrantPIPC &rhs)
            {
                if (m_grantPIPC == rhs.m_grantPIPC)
                {
                    return true;
                }
                return false;
            };

        } // namespace grant
    }     // namespace iam
} // namespace ara
