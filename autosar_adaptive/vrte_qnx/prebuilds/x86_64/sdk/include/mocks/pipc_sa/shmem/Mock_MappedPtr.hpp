//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_SHMEM_MOCK_MAPPED_PTR_HPP
#define PIPC_SA_SHMEM_MOCK_MAPPED_PTR_HPP

#include "pipc_sa/ReturnCode.hpp"
#include "pipc_sa/utils/StringView.hpp"

#include <gmock/gmock.h>

namespace pipc_sa
{
namespace shmem
{
namespace mock
{
namespace internal
{
template<typename T>
class Mock_MappedPtr
{
public:
    // typename std::aligned_storage<sizeof(T), alignof(T)>::type msg;
    template<typename... TArgs>
    Mock_MappedPtr(const TArgs&&...)
    {
    }

    MOCK_METHOD(void, init, (const utils::StringView&));

    template<typename... Args>
    ReturnCode create(mode_t mode, Args&&... args)
    {
        T msg{std::forward<Args>(args)...};
        return create_(mode, &msg);
    }
    MOCK_METHOD(ReturnCode, create_, (mode_t, const void*));

    MOCK_METHOD(ReturnCode, open, ());

    MOCK_METHOD(T*, get, (), (const));

    inline T& operator*() const noexcept
    {
        return operatorStar_();
    }
    MOCK_METHOD(T&, operatorStar_, (), (const));

    inline T* operator->() const noexcept
    {
        return operatorArrow_();
    }
    MOCK_METHOD(T*, operatorArrow_, (), (const));

    MOCK_METHOD(int, getFd, (), (const));
};
} // namespace internal
} // namespace mock
} // namespace shmem
} // namespace pipc_sa

#endif // PIPC_SA_SHMEM_MOCK_MAPPED_PTR_HPP
