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

/// @file         tests/VRTE_UT/stdmocs/ucm/lib/upd/update_context/ucm/lib/upd/update_context.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__UPDATE_CONTEXT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__UPDATE_CONTEXT_H_

#include "ucm/lib/upd/update_pipeline.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"
#include "ucm/lib/pkg/swpackage.h"
#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/upd/object_store.h"
#include "ucm/lib/swc/types.h"
#include "ucm/lib/utl/update_counter.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

#ifndef UCMS_GMOCK_TESTING
class UpdateContext final : virtual protected ucm::mock::Sequence
{
public:
    using TransferCounterPair = utl::CounterPair<usize_type>;
    using TransferBlockPair   = std::pair<size_t, size_t>;
    using TransferCounter     = utl::UpdateCounter;
    using ProcessingCounter   = utl::UpdateCounter;
    using StreamingCounter    = utl::UpdateCounter;

    UpdateContext() = default;
    explicit UpdateContext(const fun::string&) {}

    UpdateContext(UpdateContext&&)      = delete;
    UpdateContext(UpdateContext const&) = delete;

    UpdateContext& operator=(UpdateContext&&)      = delete;
    UpdateContext& operator=(UpdateContext const&) = delete;

    ~UpdateContext() = default;

    SWPackage* swpackage() noexcept { return pop<SWPackage*>(); }

    pkg::SwPackage& pkginfo() noexcept { return pop<pkg::SwPackage&>(); }

    const pkg::SwPackage& pkginfo() const noexcept
    {
        return pop<const pkg::SwPackage&>();
    }

    const pkg::mnf::Manifest& manifest() const noexcept
    {
        return pop<pkg::mnf::Manifest&>();
    }

    void swpackage(SWPackage*) noexcept {}

    void manifest(pkg::mnf::Manifest&&) noexcept {}

    UpdatePipeline& update_pipeline() noexcept
    {
        return pop<UpdatePipeline&>();
    }

    ObjectStore& object_store() noexcept { return pop<ObjectStore&>(); }

    void curritem(const id_type&) noexcept {}

    const id_type& curritem() const noexcept { return pop<id_type&>(); }

    void last_error(const lib::swc::aerror_type&) noexcept {}
    const lib::swc::aerror_type& last_error() const noexcept
    {
        return pop<lib::swc::aerror_type&>();
    }

    const ProcessingCounter& processingcounter() const& noexcept
    {
        return pcount_;
    }

    ProcessingCounter& processingcounter() & noexcept { return pcount_; }

    const TransferCounter& tcounter() const& noexcept
    {
        return pop<const TransferCounter&>();
    }

    TransferCounter& tcounter() & noexcept { return pop<TransferCounter&>(); }

    const StreamingCounter& scounter() const& noexcept
    {
        return pop<const StreamingCounter&>();
    }

    StreamingCounter& scounter() & noexcept { return pop<StreamingCounter&>(); }

    void update_stream_counter_pair(TransferCounterPair) noexcept {}

    fun::ByteSpan& stream_data() noexcept { return pop<fun::ByteSpan&>(); };
    void stream_data(const uint8_t*, size_t) noexcept {};

    id_type transaction_group() noexcept { return pop<id_type>(); };
    id_type transaction_key() noexcept { return pop<id_type>(); };
    void transaction_group(id_type) noexcept {};
    void transaction_key(id_type) noexcept {};

    fun::vector<size_t>& block_sizes() noexcept
    {
        return pop<fun::vector<size_t>&>();
    }

protected:
    id_type curritem_{0};
    lib::swc::aerror_type last_error_{};
    SWPackage* swpackage_{nullptr};
    ObjectStore object_store_{""};
    pkg::mnf::Manifest manifest_{};
    utl::UpdateCounter pcount_{0, 0, 0};
};

#else

class UpdateContext final
{

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class UpdateContext_Mock
    {
    public:
        MOCK_METHOD(ObjectStore&, object_store, (), (noexcept));
        MOCK_METHOD(SWPackage*, swpackage, (), (noexcept));
        MOCK_METHOD(UpdatePipeline&, update_pipeline, (), (noexcept));
        MOCK_METHOD(const id_type&, curritem, (), (const, noexcept));
        MOCK_METHOD(const pkg::SwPackage&, pkginfo, (), (const, noexcept));
        MOCK_METHOD(const pkg::mnf::Manifest&, manifest, (), (const, noexcept));
        MOCK_METHOD(const swc::aerror_type&, last_error, (), (const, noexcept));
        MOCK_METHOD(fun::ByteSpan&, stream_data, (), (noexcept));
        MOCK_METHOD(id_type, transaction_group, (), (noexcept));
        MOCK_METHOD(id_type, transaction_key, (), (noexcept));
        MOCK_METHOD(pkg::SwPackage&, pkginfo, (), (noexcept));
        MOCK_METHOD(utl::UpdateCounter&, processingcounter, (),
                    (ref(&), noexcept));
        MOCK_METHOD(const utl::UpdateCounter&, processingcounter, (),
                    (const, ref(&), noexcept));
        MOCK_METHOD(utl::UpdateCounter&, tcounter, (), (ref(&), noexcept));
        MOCK_METHOD(const utl::UpdateCounter&, tcounter, (),
                    (const, ref(&), noexcept));
        MOCK_METHOD(utl::UpdateCounter&, scounter, (), (ref(&), noexcept));
        MOCK_METHOD(const utl::UpdateCounter&, scounter, (),
                    (const, ref(&), noexcept));
        MOCK_METHOD((fun::vector<size_t>&), block_sizes, (), (noexcept));

        ObjectStore obj_store_{""};
        UpdatePipeline upd_ppl_{};
        id_type id_{0};
        pkg::SwPackage pkg_info_{};
        pkg::mnf::Manifest mnf_{};
        swc::aerror_type last_err_{};
        fun::vector<uint8_t> dummy_byte_vec_{};
        fun::vector<size_t> dummy_size_vec_{};
        fun::ByteSpan byte_span_{dummy_byte_vec_.data(),
                                 dummy_byte_vec_.size()};
        utl::UpdateCounter proc_cnt_{0, 0, 0};
        utl::UpdateCounter transfer_cnt_{0, 0, 0};
        utl::UpdateCounter stream_cnt_{0, 0, 0};

        UpdateContext_Mock()
        {
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, object_store()).WillByDefault(ReturnRef(obj_store_));
            ON_CALL(*this, update_pipeline())
                .WillByDefault(ReturnRef(upd_ppl_));
            ON_CALL(*this, curritem()).WillByDefault(ReturnRef(id_));
            ON_CALL(*this, pkginfo()).WillByDefault(ReturnRef(pkg_info_));
            ON_CALL(*this, manifest()).WillByDefault(ReturnRef(mnf_));
            ON_CALL(*this, last_error()).WillByDefault(ReturnRef(last_err_));
            ON_CALL(*this, stream_data()).WillByDefault(ReturnRef(byte_span_));
            ON_CALL(*this, transaction_group()).WillByDefault(Return(id_));
            ON_CALL(*this, transaction_key()).WillByDefault(Return(id_));
            ON_CALL(*this, processingcounter())
                .WillByDefault(ReturnRef(proc_cnt_));
            ON_CALL(*this, tcounter()).WillByDefault(ReturnRef(transfer_cnt_));
            ON_CALL(*this, scounter()).WillByDefault(ReturnRef(stream_cnt_));
            ON_CALL(*this, block_sizes())
                .WillByDefault(ReturnRef(dummy_size_vec_));

            //ON_CALL(*this, swpackage()).WillByDefault(); //Abstract class
        }
    };

#pragma GCC diagnostic pop

    using UpdateContext_NiceMock = ::testing::NiceMock<UpdateContext_Mock>;
    using UpdateContext_MockPtr  = std::unique_ptr<UpdateContext_NiceMock>;
    static UpdateContext_MockPtr UpdateContext_mock;

public:
    static void make_mock()
    {
        if (not UpdateContext_mock) {
            UpdateContext_mock = std::make_unique<UpdateContext_NiceMock>();
        }
    }

    static UpdateContext_Mock& mock() { return *UpdateContext_mock; }

public:
    using TransferCounterPair = utl::CounterPair<usize_type>;
    using TransferBlockPair   = std::pair<size_t, size_t>;
    using TransferCounter     = utl::UpdateCounter;
    using ProcessingCounter   = utl::UpdateCounter;
    using StreamingCounter    = utl::UpdateCounter;

    UpdateContext() {};
    explicit UpdateContext(const fun::string&) {};

    UpdateContext(UpdateContext&&)      = delete;
    UpdateContext(UpdateContext const&) = delete;

    UpdateContext& operator=(UpdateContext&&)      = delete;
    UpdateContext& operator=(UpdateContext const&) = delete;

    ~UpdateContext() {};

    SWPackage* swpackage() noexcept { return mock().swpackage(); }

    pkg::SwPackage& pkginfo() noexcept { return mock().pkginfo(); }

    const pkg::SwPackage& pkginfo() const noexcept { return mock().pkginfo(); }

    const pkg::mnf::Manifest& manifest() const noexcept
    {
        return mock().manifest();
    }

    void swpackage(SWPackage*) noexcept {}

    void manifest(pkg::mnf::Manifest&&) noexcept {}

    UpdatePipeline& update_pipeline() noexcept
    {
        return mock().update_pipeline();
    }

    ObjectStore& object_store() noexcept { return mock().object_store(); }

    void curritem(const id_type&) noexcept {}

    const id_type& curritem() const noexcept { return mock().curritem(); }

    void last_error(const lib::swc::aerror_type&) noexcept {}

    const lib::swc::aerror_type& last_error() const noexcept
    {
        return mock().last_error();
    }

    const utl::UpdateCounter& processingcounter() const& noexcept
    {
        return mock().processingcounter();
    }

    utl::UpdateCounter& processingcounter() & noexcept
    {
        return mock().processingcounter();
    }

    const utl::UpdateCounter& tcounter() const& noexcept
    {
        return mock().tcounter();
    }

    utl::UpdateCounter& tcounter() & noexcept { return mock().tcounter(); }

    const utl::UpdateCounter& scounter() const& noexcept
    {
        return mock().scounter();
    }

    utl::UpdateCounter& scounter() & noexcept { return mock().scounter(); }

    void update_stream_counter_pair(TransferCounterPair) noexcept {}

    fun::ByteSpan& stream_data() noexcept { return mock().stream_data(); };
    void stream_data(const uint8_t*, size_t) noexcept {};

    id_type transaction_group() noexcept { return mock().transaction_group(); };
    id_type transaction_key() noexcept { return mock().transaction_key(); };
    void transaction_group(id_type) noexcept {};
    void transaction_key(id_type) noexcept {};

    fun::vector<size_t>& block_sizes() noexcept { return mock().block_sizes(); }

protected:
    id_type curritem_{0};
    lib::swc::aerror_type last_error_{};
    SWPackage* swpackage_{nullptr};
    ObjectStore object_store_{""};
    pkg::mnf::Manifest manifest_{};
    utl::UpdateCounter pcount_{0, 0, 0};
};

#endif
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__UPDATE_CONTEXT_H_
