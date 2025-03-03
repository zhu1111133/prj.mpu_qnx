//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      MappedPtr.hpp
/// @brief     Mock helper for MappedPtr class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip
//====================================================================================

#ifndef PIPC_SA_SHMEM_MAPPED_PTR_HPP
#define PIPC_SA_SHMEM_MAPPED_PTR_HPP

#include <memory>
#include "Mock_MappedPtr.hpp"

namespace pipc_sa
{
namespace shmem
{

template <typename T>
std::unique_ptr<mock::internal::Mock_MappedPtr<T>> g_mockMappedPtr{nullptr};

namespace mock
{
namespace internal
{
template <typename T>
class HelperMock_MappedPtr
{
public:
    template <typename... TArgs>
    HelperMock_MappedPtr(const TArgs...)
    {
    }

    void init(const utils::StringView& name)
    {
        pipc_sa::shmem::g_mockMappedPtr<T>->init(name);
        return;
    }

    ReturnCode create(mode_t mode)
    {
        return pipc_sa::shmem::g_mockMappedPtr<T>->create(mode);
    }

    ReturnCode open()
    {
        return pipc_sa::shmem::g_mockMappedPtr<T>->open();
    }

    int getFd() const
    {
        return pipc_sa::shmem::g_mockMappedPtr<T>->getFd();
    }

    inline T& operator*() const
    {
        return pipc_sa::shmem::g_mockMappedPtr<T>->operatorStar_();
    }

    inline T* operator->() const noexcept
    {
        return pipc_sa::shmem::g_mockMappedPtr<T>->operatorArrow_();
    }
};
} // namespace internal
} // namespace mock

inline namespace mocking
{

template <typename T>
using MappedPtr = mock::internal::HelperMock_MappedPtr<T>;

} // namespace mocking
} // namespace shmem
} // namespace pipc_sa

#endif // PIPC_SA_SHMEM_MAPPED_PTR_HPP
