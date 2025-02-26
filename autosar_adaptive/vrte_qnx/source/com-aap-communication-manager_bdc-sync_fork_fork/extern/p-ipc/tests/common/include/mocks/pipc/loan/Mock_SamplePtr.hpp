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

#ifndef PIPC_LOAN_MOCK_SAMPLE_PTR_HPP
#define PIPC_LOAN_MOCK_SAMPLE_PTR_HPP

#include <cstddef>

namespace pipc
{
namespace loan
{
namespace mock
{
/**
 * @note Because on how we use the SamplePtr, we cannot actually use GMock(we cannot copy/assign/move gmock classes)
 */
template<typename T>
class Mock_SamplePtr
{
public:
    Mock_SamplePtr() : sample_(nullptr)
    {
    }

    Mock_SamplePtr(T* sample) : sample_(sample)
    {
    }

    T& operator*() const
    {
        return *sample_;
    }
    T* operator->() const
    {
        return sample_;
    }

    explicit operator bool() const
    {
        return sample_ != nullptr;
    }

    void reset(std::nullptr_t) noexcept
    {
        sample_ = nullptr;
    }

    T* get() const
    {
        return sample_;
    }

    T* sample_;
};
} // namespace mock
} // namespace loan
} // namespace pipc

#endif
