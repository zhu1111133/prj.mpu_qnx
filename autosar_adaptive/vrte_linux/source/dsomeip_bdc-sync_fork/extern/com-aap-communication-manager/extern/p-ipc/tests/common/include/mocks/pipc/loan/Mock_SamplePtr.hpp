/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
