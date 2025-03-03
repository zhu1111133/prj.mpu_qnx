/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ListenerFactory.hpp"
#include "uds_shm/AclImpl.hpp"

#ifdef QNX
    #include "uds_shm/qnx/ListenerImpl.hpp"
    #include "uds_shm/qnx/SyscallerImpl.hpp"
#else
    #include "uds_shm/linux/ListenerImpl.hpp"
    #include "uds_shm/linux/SyscallerImpl.hpp"
#endif

#ifdef USE_ARACOM_SERVER
    #include "ara_com/ListenerAraCom.hpp"
#endif

namespace ara
{
namespace crypto
{
namespace ipc
{
Listener::Uptr Listen(ListenerType type)
{
    Listener::Uptr ptr{};

    switch (type)
    {
    case ListenerType::E_ARA_COM:
    {
#ifdef USE_ARACOM_SERVER
        auto l = std::make_unique<ListenerAraCom>();
        if (!l->Init())
            return nullptr;
        ptr = Listener::Uptr{std::move(l)};
#else
        ptr = nullptr;
        break;
#endif
    }
    case ListenerType::E_UDS_SHM:
    {
        // clang-format off
        // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
        // clang-format on
        static udsshm::SyscallerImpl sys{};

        // clang-format off
        // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
        // clang-format on
        static udsshm::AclImpl acl{};    
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto l = std::make_unique<udsshm::ListenerImpl>(sys, acl);
        if (!l->Init())
        {
            return nullptr;
        }
        ptr = Listener::Uptr{std::move(l)};
        break;
    }
    default:
        ptr = nullptr;
        break;
    }
    return ptr;
}

} // namespace ipc
} // namespace crypto
} // namespace ara
