// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/general/ucm/lib/cfg/model/general.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__GENERALFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__GENERALFBS_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string_view.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

#ifndef UCMS_GMOCK_TESTING
class General final : protected virtual mock::Sequence
{
public:
    explicit General(const UCMSFlatBuffer::General&) noexcept {}

    explicit General() noexcept {}

    General(General&&)      = default;
    General(const General&) = delete;

    General& operator=(General&&)      = delete;
    General& operator=(const General&) = delete;

    virtual ~General() = default;

    lib::err::Error parse() noexcept { return pop<lib::err::Error>(); }

    lib::fun::string_view scratch_folder() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    lib::fun::string_view swc_db_folder() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    bool fc_crypto_enable() const noexcept { return pop<bool>(); }

    bool ipc_device_enable() const noexcept { return pop<bool>(); }

    lib::fun::string_view initial_update_manifest_folder() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    uint32_t transfer_block_size() const noexcept { return pop<uint32_t>(); }

    uint64_t transfer_persist_frequency() const noexcept
    {
        return pop<uint64_t>();
    }

    uint32_t mem_maximum_number_of_transactions() const noexcept
    {
        return pop<uint32_t>();
    }

    UCMSFlatBuffer::WriteVerificationEnum write_verification() const noexcept
    {
        return pop<UCMSFlatBuffer::WriteVerificationEnum>();
    }

    uint32_t mem_maximum_number_of_artefacts() const noexcept
    {
        return pop<uint32_t>();
    }

    uint32_t mem_maximum_size_of_update_manifest() const noexcept
    {
        return pop<uint32_t>();
    }

    uint32_t tmo_prepare_update_maximum_number_of_retries() const noexcept
    {
        return pop<uint32_t>();
    }

    uint32_t tmo_prepare_update_retry_interval_time() const noexcept
    {
        return pop<uint32_t>();
    }

    uint32_t tmo_verify_update_maximum_number_of_retries() const noexcept
    {
        return pop<uint32_t>();
    }

    uint32_t tmo_verify_update_retry_interval_time() const noexcept
    {
        return pop<uint32_t>();
    }

    uint32_t tmo_prepare_rollback_maximum_number_of_retries() const noexcept
    {
        return pop<uint32_t>();
    }

    uint32_t tmo_prepare_rollback_retry_interval_time() const noexcept
    {
        return pop<uint32_t>();
    }

    lib::fun::string_view dep_update_management() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    lib::fun::string_view dep_update_request() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    UCMSFlatBuffer::APIProcessingModeEnum api_processing_mode() const noexcept
    {
        return pop<UCMSFlatBuffer::APIProcessingModeEnum>();
    }
};

#else

class General final
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class General_Mock
    {
    public:
        MOCK_METHOD(lib::err::Error, parse, (), (const, noexcept));
        MOCK_METHOD(lib::fun::string_view, scratch_folder, (),
                    (const, noexcept));
        MOCK_METHOD(lib::fun::string_view, swc_db_folder, (),
                    (const, noexcept));
        MOCK_METHOD(bool, ipc_device_enable, (), (const, noexcept));
        MOCK_METHOD(bool, fc_crypto_enable, (), (const, noexcept));
        MOCK_METHOD(lib::fun::string_view, initial_update_manifest_folder, (),
                    (const, noexcept));
        MOCK_METHOD(uint32_t, transfer_block_size, (), (const, noexcept));
        MOCK_METHOD(uint64_t, transfer_persist_frequency, (),
                    (const, noexcept));
        MOCK_METHOD(uint32_t, mem_maximum_number_of_transactions, (),
                    (const, noexcept));
        MOCK_METHOD(UCMSFlatBuffer::WriteVerificationEnum, write_verification,
                    (), (const, noexcept));
        MOCK_METHOD(uint32_t, mem_maximum_number_of_artefacts, (),
                    (const, noexcept));
        MOCK_METHOD(uint32_t, mem_maximum_size_of_update_manifest, (),
                    (const, noexcept));
        MOCK_METHOD(uint32_t, tmo_prepare_update_maximum_number_of_retries, (),
                    (const, noexcept));
        MOCK_METHOD(uint32_t, tmo_prepare_update_retry_interval_time, (),
                    (const, noexcept));
        MOCK_METHOD(uint32_t, tmo_verify_update_maximum_number_of_retries, (),
                    (const, noexcept));
        MOCK_METHOD(uint32_t, tmo_verify_update_retry_interval_time, (),
                    (const, noexcept));
        MOCK_METHOD(uint32_t, tmo_prepare_rollback_maximum_number_of_retries,
                    (), (const, noexcept));
        MOCK_METHOD(uint32_t, tmo_prepare_rollback_retry_interval_time, (),
                    (const, noexcept));
        MOCK_METHOD(lib::fun::string_view, dep_update_management, (),
                    (const, noexcept));
        MOCK_METHOD(lib::fun::string_view, dep_update_request, (),
                    (const, noexcept));
        MOCK_METHOD(UCMSFlatBuffer::APIProcessingModeEnum, api_processing_mode,
                    (), (const, noexcept));

        General_Mock()
        {
            using ::testing::Return;
            ON_CALL(*this, parse())
                .WillByDefault(
                    Return(lib::err::Error{lib::err::no_ara_error()}));
            ON_CALL(*this, scratch_folder())
                .WillByDefault(Return(lib::fun::string_view{}));
            ON_CALL(*this, swc_db_folder())
                .WillByDefault(Return(lib::fun::string_view{}));
            ON_CALL(*this, ipc_device_enable()).WillByDefault(Return(false));
            ON_CALL(*this, fc_crypto_enable()).WillByDefault(Return(false));
            ON_CALL(*this, initial_update_manifest_folder())
                .WillByDefault(Return(lib::fun::string_view{}));
            ON_CALL(*this, transfer_block_size()).WillByDefault(Return(0));
            ON_CALL(*this, transfer_persist_frequency())
                .WillByDefault(Return(0));
            ON_CALL(*this, mem_maximum_number_of_transactions())
                .WillByDefault(Return(0));
            ON_CALL(*this, write_verification())
                .WillByDefault(Return(UCMSFlatBuffer::WriteVerificationEnum{}));
            ON_CALL(*this, mem_maximum_number_of_artefacts())
                .WillByDefault(Return(0));
            ON_CALL(*this, mem_maximum_size_of_update_manifest())
                .WillByDefault(Return(0));
            ON_CALL(*this, tmo_prepare_update_maximum_number_of_retries())
                .WillByDefault(Return(0));
            ON_CALL(*this, tmo_prepare_update_retry_interval_time())
                .WillByDefault(Return(0));
            ON_CALL(*this, tmo_verify_update_maximum_number_of_retries())
                .WillByDefault(Return(0));
            ON_CALL(*this, tmo_verify_update_retry_interval_time())
                .WillByDefault(Return(0));
            ON_CALL(*this, tmo_prepare_rollback_maximum_number_of_retries())
                .WillByDefault(Return(0));
            ON_CALL(*this, tmo_prepare_rollback_retry_interval_time())
                .WillByDefault(Return(0));
            ON_CALL(*this, dep_update_management())
                .WillByDefault(Return(lib::fun::string_view{}));
            ON_CALL(*this, dep_update_request())
                .WillByDefault(Return(lib::fun::string_view{}));
            ON_CALL(*this, api_processing_mode())
                .WillByDefault(Return(UCMSFlatBuffer::APIProcessingModeEnum{}));
        }
    };

#pragma GCC diagnostic pop

    using General_NiceMock = ::testing::NiceMock<General_Mock>;
    using General_MockPtr  = std::unique_ptr<General_NiceMock>;
    static General_MockPtr General_mock;

    static void make_mock()
    {
        if (not General_mock) {
            General_mock = std::make_unique<General_NiceMock>();
        }
    }

    static General_Mock& mock() { return *General_mock; }

public:
    explicit General(const UCMSFlatBuffer::General& general) noexcept
        : general_(general)
    {
        make_mock();
        // Mocked constructor implementation
    }

    General(General&&)      = default;
    General(const General&) = delete;

    General& operator=(General&&)      = delete;
    General& operator=(const General&) = delete;

    ~General() = default;

    lib::err::Error parse() const noexcept { return mock().parse(); }

    lib::fun::string_view scratch_folder() const noexcept
    {
        return mock().scratch_folder();
    }

    lib::fun::string_view swc_db_folder() const noexcept
    {
        return mock().swc_db_folder();
    }

    bool ipc_device_enable() const noexcept
    {
        return mock().ipc_device_enable();
    }

    bool fc_crypto_enable() const noexcept { return mock().fc_crypto_enable(); }

    lib::fun::string_view initial_update_manifest_folder() const noexcept
    {
        return mock().initial_update_manifest_folder();
    }

    uint32_t transfer_block_size() const noexcept
    {
        return mock().transfer_block_size();
    }

    uint64_t transfer_persist_frequency() const noexcept
    {
        return mock().transfer_persist_frequency();
    }

    uint32_t mem_maximum_number_of_transactions() const noexcept
    {
        return mock().mem_maximum_number_of_transactions();
    }

    UCMSFlatBuffer::WriteVerificationEnum write_verification() const noexcept
    {
        return mock().write_verification();
    }

    uint32_t mem_maximum_number_of_artefacts() const noexcept
    {
        return mock().mem_maximum_number_of_artefacts();
    }

    uint32_t mem_maximum_size_of_update_manifest() const noexcept
    {
        return mock().mem_maximum_size_of_update_manifest();
    }

    uint32_t tmo_prepare_update_maximum_number_of_retries() const noexcept
    {
        return mock().tmo_prepare_update_maximum_number_of_retries();
    }

    uint32_t tmo_prepare_update_retry_interval_time() const noexcept
    {
        return mock().tmo_prepare_update_retry_interval_time();
    }

    uint32_t tmo_verify_update_maximum_number_of_retries() const noexcept
    {
        return mock().tmo_verify_update_maximum_number_of_retries();
    }

    uint32_t tmo_verify_update_retry_interval_time() const noexcept
    {
        return mock().tmo_verify_update_retry_interval_time();
    }

    uint32_t tmo_prepare_rollback_maximum_number_of_retries() const noexcept
    {
        return mock().tmo_prepare_rollback_maximum_number_of_retries();
    }

    uint32_t tmo_prepare_rollback_retry_interval_time() const noexcept
    {
        return mock().tmo_prepare_rollback_retry_interval_time();
    }

    lib::fun::string_view dep_update_management() const noexcept
    {
        return mock().dep_update_management();
    }

    lib::fun::string_view dep_update_request() const noexcept
    {
        return mock().dep_update_request();
    }

    UCMSFlatBuffer::APIProcessingModeEnum api_processing_mode() const noexcept
    {
        return mock().api_processing_mode();
    }

private:
    const UCMSFlatBuffer::General& general_;
};

#endif
}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__GENERALFBS_H_
