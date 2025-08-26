//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/loan/SamplePool.hpp"
#include "mockins/pipc/pub_sub/LoanPublisherPtmpLayer.hpp"

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanPublisher.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"
#include <gmock/gmock.h>

using namespace pipc;
using namespace pub_sub;
using namespace ::testing;
using namespace loan;

static session::ProviderId providerId{1, 2, 3};
using Deleter = loan::SamplePtr<uint32_t>::deleter_type;

namespace test
{
namespace pub_sub_ut
{
/// @defgroup LoanPublisher_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanPublisher_UT
///     :id: TS_UT_LoanPublisher
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the LoanPublisher object. It tests a series of operations, namely:
///
///         - allocating the loan pool
///         - initialisation of the publisher in standalone mode
///         - initialisation of the publisher in sd mode
///         - send the loan data under different scenarios
///             - data is being owned by the user
///             - data is being owned by the middleware
///             - data is not being sent due to loan allocation failure
///             - data is sent while publisher is not offering
///
///         - different public methods of the LoanPublisher class, namely:
///             - the segment size getter
///             - the free samples checker
///             - the constructor with strides and number of providers, following cases:
///                 - strides set to 4 and an allowed value is used for the number of providers
///                 - strides set to 4 and a bigger value than supported is used for the number of providers
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the LoanPublisher class. See extended rationale for more details.
///         - **boundary testing**: applicable. There are involved values that are bigger than maximum supported. See extended rationale.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the LoanPublisher class are asserted.
///
///     *Extended test techniques rationale*
///
///     - pipc::loan::SamplePtr<...> pipc::pub_sub::LoanPublisher<...>::allocate()
///         - equi class testing: applicable. Following equi classes are identified:
///             - sample{valid}
///             - sample{invalid}
///             - sample{nullptr}
///
///
///
///           In this UT, only the first equi class is applicable.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: not applicable. The result of the function is not checked. The method is used only to demonstrate the behaviour of sample allocating mechanism.
///
///     - void pipc::pub_sub::LoanPublisher<...>::init(bool standalone)
///         - equi class testing: applicable. Following equi classes are identified:
///             - standalone{true} in this case, the sample pool is being created
///             - standalone{false} in this case, the sample pool is being opened, assuming that it already exists
///
///           In this UT, both equi classes are being tested. The first one is for initialising the sample in standalone mode, while the second one, in sd mode.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: not applicable. The result of the function is not checked. The method is used only to demonstrate the behaviour of initialisation of the publisher in both cases (sd or standalone).
///
///     - pipc::ReturnCode pipc::pub_sub::LoanPublisher<...>::send(const T \&value)
///         - equi class testing: applicable. Following equi classes are identified:
///             - sending if (all cases containing the sub cases when value is valid or value is nullptr)
///                 - data is being owned by the user
///                 - data is being owned by the middleware
///                 - loan allocation fails
///                 - publisher is not offering
///
///
///
///           In this UT, the second and the third equi class are tested.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The internal value that is being set by this method is asserted.
///
///     - size_t pipc::pub_sub::LoanPublisher<...>::getSegmentSize()
///         - equi class testing: not applicable. The method only returns the publisher's loan sample pool capacity.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The result of the getter method is being asserted in different cases. 
///
///     - bool pipc::pub_sub::LoanPublisher<...>::hasFreeSamples()
///         - equi class testing: applicable. Following equi classes are identified:
///             - hasFreeSamples():false meaning that the size of the sample pool of the publisher is 0
///             - hasFreeSamples():true meaning that the size of the sample pool of the publisher is not 0
///
///
///
///           In this UT, both equi classes are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The internal check (mentioned above, regarding the size of the sample pool) that is performed by this method is asserted.
///
///     - pipc::pub_sub::LoanPublisher<...>::LoanPublisher(pipc::session::ProviderId providerId, pipc::rte::IRuntime \&runtime, pipc::loan::ServerConfiguration serverConfiguration)
///         - equi class testing: applicable. Following equi classes are identified:
///             - provide for the server configuration a value that is supported for sample slots
///             - provide for the server configuration a value that is bigger than supported for sample slots
///             - provide for the server configuration a value that is smaller than supported for sample slots
///
///
///
///           In this UT, only first 2 equi classes are being tested.
///         - boundary testing: Having the rational above stated, boundary testing also applies (in the case of second equi class).
///         - interface testing: not applicable. It is the constructor of the class, does not return anything.
///
///
///     .. doxygengroup:: LoanPublisher_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanPublisher_UT : public ::testing::Test
{
public:
    static ReturnCode SampleDeleter(LoanPublisher_UT&, loan::SampleId)
    {
        return ReturnCode::kOk;
    }

    /**
     * @brief Unit under test.
     */
    pub_sub::LoanPublisher<uint32_t, 1, 12> loanPublisher{providerId};
};

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Allocate a sample in the loan pool.**
///
/// **Test Steps**
///     #. Declare the sample.
///     #. State that the sample must be put into the pool and the allocate function will return the destroyed sample object.
///     #. Call allocate method to allocate the sample.
///
/// **Expected Result:**
///     #. Expectation is that sample is allocated successfully.
///
/// @endverbatim
TEST_F(LoanPublisher_UT, allocate)
{
    SamplePtr<uint32_t> sample;
    EXPECT_CALL(loanPublisher.samplePool_, allocate).WillOnce([&]() { return std::move(sample); });
    loanPublisher.allocate();
}

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Initialize the publisher in standalone mode.**
///
/// **Test Steps**
///     #. Expect that upon receiving notification, the app layer of the publisher calls the callback successfully.
///     #. Expect that the sample pool of the loan publisher is created.
///     #. Call the init method. This will involve the pool creation since it is called in standalone mode.
///
/// **Expected Result:**
///     #. Expectation is that the sample pool is created successfully.
///
/// @endverbatim
TEST_F(LoanPublisher_UT, init_standalone)
{
    EXPECT_CALL(loanPublisher.getAppLayer(), onNotification_).Times(1);

    EXPECT_CALL(loanPublisher.samplePool_, create).Times(1);
    loanPublisher.init(true);
}

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Initialize the publisher in sd mode.**
///
/// **Test Steps**
///     #. Expect that upon receiving notification, the app layer of the publisher calls the callback successfully.
///     #. Expect that the sample pool of the loan publisher is opened.
///     #. Call the init method. This will involve the opening of the pool since it is called in sd mode (the pool is already created).
///
/// **Expected Result:**
///     #. Expectation is that the sample pool is opened successfully.
///
/// @endverbatim
TEST_F(LoanPublisher_UT, init_sd)
{
    EXPECT_CALL(loanPublisher.getAppLayer(), onNotification_).Times(1);

    EXPECT_CALL(loanPublisher.samplePool_, open).Times(1);
    loanPublisher.init(false);
}

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send loan data owned by the user.**
///
/// **Test Steps**
///     #. Set the value and the sample ID to 0.
///     #. Create a deleter for the loan samples from the current publisher with the sample ID from previous step.
///     #. Create a sample ptr with the initialised value at first step and with the previous deleter that was created.
///     #. Set, at the session layer level of the loan publisher, its state to kValid.
///     #. State that sendData and allocate methods will be called once.
///     #. Send the data, set to 12, through the loan publisher.
///     #. Expect that the internal underlying value of the sample ptr is set to 12, after this step.
///
/// **Expected Result:**
///     #. Expectation is that, after creating a sample ptr with some initial values, and then sending the data through the
///        loan publisher, the internal value of the sample ptr is modified accordingly.
///
/// @endverbatim
TEST_F(LoanPublisher_UT, send_payload)
{
    uint32_t value    = 0;
    SampleId sampleId = 0;
    Deleter deleter{Deleter::Command::create<decltype(&LoanPublisher_UT::SampleDeleter),
                                             &LoanPublisher_UT::SampleDeleter>(static_cast<LoanPublisher_UT&>(*this)),
                    sampleId};

    SamplePtr<uint32_t> samplePtr{&value, deleter};

    loanPublisher.getSessionLayer().state_ = protocol::LayerState::kValid;
    EXPECT_CALL(loanPublisher.getAppLayer(), sendData_);
    EXPECT_CALL(loanPublisher.samplePool_, allocate).Times(1).WillOnce([&]() { return std::move(samplePtr); });
    loanPublisher.send(12);
    EXPECT_EQ(value, 12);
}

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send loan data owned by the middleware.**
///
/// **Test Steps**
///     #. Set, at the session layer level of the loan publisher, its state to kValid.
///     #. State that sendData method will be called once.
///     #. Send the data (namely, an empty sample ptr).
///
/// **Expected Result:**
///     #. Expectation is that sending the loan data owned by the middleware works fine.
///
/// @endverbatim
TEST_F(LoanPublisher_UT, send_sampleptr)
{
    loanPublisher.getSessionLayer().state_ = protocol::LayerState::kValid;
    EXPECT_CALL(loanPublisher.getAppLayer(), sendData_);
    loanPublisher.send(SamplePtr<uint32_t>());
}

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send loan data fails due to failed loan sample allocation.**
///
/// **Test Steps**
///     #. Set, at the session layer level of the loan publisher, its state to kValid.
///     #. State that sendData method will not be called.
///     #. State that the allocation of a new sample will fail.
///     #. Send the loan data in this case.
///
/// **Expected Result:**
///     #. Expectation is that sending the loan data does not work in the case when
///        the loan sample allocation in the sample pool fails.
///
/// @endverbatim
TEST_F(LoanPublisher_UT, send_allocateNok)
{
    loanPublisher.getSessionLayer().state_ = protocol::LayerState::kValid;
    EXPECT_CALL(loanPublisher.getAppLayer(), sendData_).Times(0);
    EXPECT_CALL(loanPublisher.samplePool_, allocate).Times(1).WillOnce(nullptr);
    loanPublisher.send(12);
}

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send loan data while not offering.**
///
/// **Test Steps**
///     #. State that sendData method will be called once. No state is set, therefore publisher is not offering.
///     #. Send the loan sample ptr (empty) in this case.
///
/// **Expected Result:**
///     #. Expectation is that sending the loan data works also in this case. Due to the field update AppLayer's sendData 
///        is called even if not offering. This is checked by the App Layer now.
///
/// @endverbatim
TEST_F(LoanPublisher_UT, send_not_offering)
{
    // Due to the field update AppLayer's sendData is called even if not offering. This is checked by the App Layer now.
    EXPECT_CALL(loanPublisher.getAppLayer(), sendData_).Times(1);
    loanPublisher.send(SamplePtr<uint32_t>());
}

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the segment size getter.**
///
/// **Test Steps**
///     #. State that:
///         #. In the first case, the publisher's sample pool's capacity is set to 64.
///         #. In the second case, the publisher's sample pool's capacity is set to 0x1FFFFFFFFUL (greater than maximum supported value by uint32_t)
///
///     #. Assert the values in both cases by invoking the getter of the segment size.
///
/// **Expected Result:**
///     #. Expectation is that the segment size is set accordingly.
///
/// @endverbatim
TEST_F(LoanPublisher_UT, getSegmentSize)
{
    EXPECT_CALL(loanPublisher.samplePool_, capacity).WillOnce(Return(64));
    EXPECT_EQ(loanPublisher.getSegmentSize(), 64);

    // Value larger than uint32_t
    EXPECT_CALL(loanPublisher.samplePool_, capacity).WillOnce(Return(0x1FFFFFFFFUL));
    EXPECT_EQ(loanPublisher.getSegmentSize(), 0x1FFFFFFFFUL);
}

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Testing if the current loan publisher has free samples or not (in different cases).**
///
/// **Test Steps**
///     #. State that, in the first case, the size of the sample pool is 12.
///     #. Expect that in this case, the publisher has free samples.
///     #. State that, in the second case, the size of the sample pool is 0.
///     #. Expect that in this case, the publisher has not got any free samples left.
///
/// **Expected Result:**
///     #. Expectation is:
///         #. If the sample pool size is greater than 0, then there are free samples left for the loan publisher
///         #. If the sample pool size is 0, then there are no more free samples left.
///
///
/// @endverbatim
TEST_F(LoanPublisher_UT, hasFreeSamples)
{
    // The SamplePool has space
    EXPECT_CALL(loanPublisher.samplePool_, size).WillOnce(Return(12));
    EXPECT_EQ(loanPublisher.hasFreeSamples(), true);

    // The SamplePool has no space
    EXPECT_CALL(loanPublisher.samplePool_, size).WillOnce(Return(0));
    EXPECT_EQ(loanPublisher.hasFreeSamples(), false);
}

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Testing the constructor with strides and number of providers.**
///
/// **Test Steps**
///     #. In the first case, construct the publisher configuration with size set to 4 and sample slots set to 10. These are valid values.
///     #. In the second case, construct the publisher configuration with size set to 4 and sample slots set to bigger than supported (max supported being *PIPC\_MAX\_CONCURRENT\_PUBLISHER\_MSGS*)
///
/// **Expected Result:**
///     #. Expectation is:
///         #. If both values for configuration are valid, object is being constructed.
///         #. If one of the values or both values are invalid, object is not constructed (error is reported)
///
///
/// @endverbatim
TEST_F(LoanPublisher_UT, Constructor_CustomSampleConfig)
{
    loan::ServerConfiguration publisherConfig{4U, 10U};
    pub_sub::LoanPublisher<uint32_t, 1, 12> tmp{providerId, rte::StandaloneRuntime::GetInstance(), publisherConfig};

    // check a configuration with no. of slots bigger than max supported
    loan::ServerConfiguration publisherConfig2{4U, PIPC_MAX_CONCURRENT_PUBLISHER_MSGS + 1};
    pub_sub::LoanPublisher<uint32_t, 1, 12> tmp2{providerId, rte::StandaloneRuntime::GetInstance(), publisherConfig2};
}

} // namespace pub_sub_ut
} // namespace test
