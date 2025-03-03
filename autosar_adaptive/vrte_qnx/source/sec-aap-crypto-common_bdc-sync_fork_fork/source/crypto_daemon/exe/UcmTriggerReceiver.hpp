/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef UCMTRIGGERREVEIVER_HPP_INCLUDED
#define UCMTRIGGERREVEIVER_HPP_INCLUDED
#ifdef USE_UCM 

#include "sec/ucm/ipc/sec_server.h"


namespace ara
{
namespace crypto
{
namespace daemon
{
/// @brief helper class to facilitate the ucm trigger reception and callback.
class UcmTriggerReceiver
{
public:
    void operator()() const;
    static void Terminate();

private:
    ///@brief Reparse the ecucfg configuration.
    ///@param[in] act action received from ucm
    ///@param[in] msg msg received from ucm
    ///@return return true if reparse success else false.
    static bool secReparse(const bosch::vrte::sec::ucm::ipc::SEC_Message::Action act,
                           const std::string& msg);
};

} // namespace daemon
} // namespace crypto
} // namespace ara

#endif // UCMTRIGGERREVEIVER_HPP_INCLUDED
#endif
