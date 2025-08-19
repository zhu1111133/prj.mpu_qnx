//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/pipeline/ucm/lib/cfg/model/pipeline.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__PIPELINEFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__PIPELINEFBS_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

#ifndef UCMS_GMOCK_TESTING

class Pipeline final : protected virtual mock::Sequence
{
public:
    explicit Pipeline(const UCMSFlatBuffer::Pipeline&) noexcept {}

    Pipeline(Pipeline&&)      = default;
    Pipeline(const Pipeline&) = delete;

    Pipeline& operator=(Pipeline&&)      = delete;
    Pipeline& operator=(const Pipeline&) = delete;

    virtual ~Pipeline() = default;

    lib::err::Error parse() noexcept { return pop<lib::err::Error>(); }

    int thread_count() const noexcept { return pop<int>(); }

    int thread_prio() const noexcept { return pop<int>(); }

    int element_count() const noexcept { return pop<int>(); }

    int element_size() const noexcept { return pop<int>(); }

    int number() const noexcept { return pop<int>(); }
};


#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class Pipeline_Mock
{
public:
    MOCK_METHOD(lib::err::Error, parse, (), (const, noexcept));
    MOCK_METHOD(int, generic_timeout, (), (const, noexcept));
    MOCK_METHOD(int, service_timeout, (), (const, noexcept));

    Pipeline_Mock()
    {
        using ::testing::Return;
        ON_CALL(*this, parse()).WillByDefault(Return(lib::err::Error{lib::err::no_ara_error()}));
        ON_CALL(*this, generic_timeout()).WillByDefault(Return(0));
        ON_CALL(*this, service_timeout()).WillByDefault(Return(0));
    }
};

#pragma GCC diagnostic pop

using Pipeline_NiceMock = ::testing::NiceMock<Pipeline_Mock>;
using Pipeline_MockPtr  = std::unique_ptr<Pipeline_NiceMock>;
extern Pipeline_MockPtr Pipeline_mock;

class Pipeline final
{
public:
    static Pipeline_MockPtr make_mock()
    {
        return std::make_unique<Pipeline_NiceMock>();
    }

    static Pipeline_Mock& mock() { return *Pipeline_mock; }

public:
    explicit Pipeline(const UCMSFlatBuffer::Pipeline& pipeline) noexcept
        : pipeline_(pipeline)
    {
        // Mocked constructor implementation
    }

    Pipeline(Pipeline&&)      = default;
    Pipeline(const Pipeline&) = delete;

    Pipeline& operator=(Pipeline&&)      = delete;
    Pipeline& operator=(const Pipeline&) = delete;

    ~Pipeline() = default;

    lib::err::Error parse() const noexcept
    {
        return mock().parse();
    }

    int generic_timeout() const noexcept
    {
        return mock().generic_timeout();
    }

    int service_timeout() const noexcept
    {
        return mock().service_timeout();
    }

private:
    const UCMSFlatBuffer::Pipeline& pipeline_;
};

#endif
}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__PIPELINEFBS_H_
