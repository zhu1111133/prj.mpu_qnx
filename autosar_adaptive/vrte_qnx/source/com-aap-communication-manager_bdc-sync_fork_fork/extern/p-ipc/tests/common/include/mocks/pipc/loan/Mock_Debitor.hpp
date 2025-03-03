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

#ifndef PIPC_LOAN_TESTING_MOCK_DEBITOR_HPP
#define PIPC_LOAN_TESTING_MOCK_DEBITOR_HPP

#include "pipc/loan/LoanId.hpp"
#include "pipc/loan/LoanedSamplePtr.hpp"
#include "pipc/utils/StringView.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace loan
{
namespace mock
{
template<typename T>
class Mock_Debitor
{
    using TDeleter = typename LoanedSamplePtr<T>::deleter_type;

public:
    Mock_Debitor(size_t stride = sizeof(T)) : stride_(stride)
    {
    }
    Mock_Debitor(const utils::StringView&, size_t = sizeof(T))
    {
    }

    /** @brief getSamplePtr with optional set for the pointer returned in the LoanedSamplePtr. **/
    LoanedSamplePtr<T> getSamplePtr(const TDeleter& deleter)
    {
        void* ptr_ = nullptr;
        ptr_       = getSamplePtr_();
        return LoanedSamplePtr<T>{reinterpret_cast<T*>(ptr_), deleter};
    }
    MOCK_METHOD0(getSamplePtr_, void*());

    void init(const utils::StringView& path, size_t stride = sizeof(T))
    {
        init_(path, stride);
    }
    MOCK_METHOD2(init_, void(const utils::StringView&, size_t));

    void init(const utils::StringView& path, size_t stride, size_t sampleSlots)
    {
        init_(path, stride, sampleSlots);
    }
    MOCK_METHOD3(init_, void(const utils::StringView&, size_t stride, size_t sampleSlots));

    MOCK_METHOD0(openSampleStorage, bool());

    MOCK_METHOD0(closeSampleStorage, void());

    MOCK_METHOD1(getRawPtr, T*(LoanId));

private:
    size_t stride_;
};

} // namespace mock
} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_TESTING_MOCK_DEBITOR_HPP
