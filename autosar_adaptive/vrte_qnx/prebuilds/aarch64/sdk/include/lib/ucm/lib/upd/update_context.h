//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/update_context.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__UPDATE_CONTEXT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__UPDATE_CONTEXT_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/manifest.h"
#include "ucm/lib/pkg/swpackage.h"
#include "ucm/lib/swc/types.h"

#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/upd/object_store.h"

#include "ucm/lib/utl/update_counter.h"
#include "ucm/lib/upd/update_pipeline.h"

#include "ucm/lib/fun/span.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class UpdateContext final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__UpdateContext, Simple);
#endif

public:
    using TransferCounterPair = utl::CounterPair<usize_type>;
    using TransferBlockPair   = std::pair<size_t, size_t>;
    using TransferCounter     = utl::UpdateCounter;
    using ProcessingCounter   = utl::UpdateCounter;
    using StreamingCounter    = utl::UpdateCounter;

    explicit UpdateContext(const fun::string& fsroot);

    UpdateContext(UpdateContext&&)      = delete;
    UpdateContext(UpdateContext const&) = delete;

    UpdateContext& operator=(UpdateContext&&)      = delete;
    UpdateContext& operator=(UpdateContext const&) = delete;

    ~UpdateContext() = default;

    SWPackage* swpackage() noexcept;

    pkg::SwPackage& pkginfo() noexcept;

    const pkg::SwPackage& pkginfo() const noexcept;

    void swpackage(SWPackage* swp) noexcept;

    const pkg::mnf::Manifest& manifest() const noexcept;

    void manifest(pkg::mnf::Manifest&& manifest) noexcept;

    ObjectStore& object_store() noexcept;

    void curritem(const id_type& item) noexcept;
    const id_type& curritem() const noexcept;

    void last_error(const lib::swc::aerror_type& error) noexcept;
    const lib::swc::aerror_type& last_error() const noexcept;

    const ProcessingCounter& processingcounter() const& noexcept;

    ProcessingCounter& processingcounter() & noexcept;

    const TransferCounter& tcounter() const& noexcept;

    TransferCounter& tcounter() & noexcept;

    const StreamingCounter& scounter() const& noexcept;

    StreamingCounter& scounter() & noexcept;

    void update_stream_counter_pair(TransferCounterPair tcpair) noexcept;

    UpdatePipeline& update_pipeline() noexcept;

    fun::ByteSpan& stream_data() noexcept;
    void stream_data(const uint8_t* data, size_t sz) noexcept;

    id_type transaction_group() noexcept;
    id_type transaction_key() noexcept;
    void transaction_group(id_type group) noexcept;
    void transaction_key(id_type key) noexcept;

    fun::vector<size_t>& block_sizes() noexcept;

protected:
    id_type curritem_{0U};
    lib::swc::aerror_type last_error_{};
    SWPackage* swpackage_{nullptr};
    pkg::SwPackage pkginfo_{};
    ObjectStore object_store_;
    ProcessingCounter pcount_;
    TransferCounter tcount_;
    StreamingCounter scount_;

    fun::ByteSpan stream_data_{};

    id_type tgroup_{};
    id_type tkey_{};

    fun::vector<size_t> block_sizes_{};

private:
    UpdatePipeline update_pipeline_{};
};

inline SWPackage* UpdateContext::swpackage() noexcept
{
    return swpackage_;
}

inline pkg::SwPackage& UpdateContext::pkginfo() noexcept
{
    return pkginfo_;
}

inline const pkg::SwPackage& UpdateContext::pkginfo() const noexcept
{
    return pkginfo_;
}

inline void UpdateContext::swpackage(SWPackage* swp) noexcept
{
    swpackage_ = swp;
}

inline ObjectStore& UpdateContext::object_store() noexcept
{
    return object_store_;
}

inline const pkg::mnf::Manifest& UpdateContext::manifest() const noexcept
{
    return pkginfo_.manifest();
}

inline void UpdateContext::manifest(pkg::mnf::Manifest&& manifest) noexcept
{
    pkginfo_.set_manifest(std::move(manifest));
}

inline void UpdateContext::curritem(const id_type& item) noexcept
{
    curritem_ = item;
}

inline const id_type& UpdateContext::curritem() const noexcept
{
    return curritem_;
}

inline void
UpdateContext::last_error(const lib::swc::aerror_type& error) noexcept
{
    last_error_ = error;
}

inline const lib::swc::aerror_type& UpdateContext::last_error() const noexcept
{
    return last_error_;
}

inline UpdateContext::ProcessingCounter&
UpdateContext::processingcounter() & noexcept
{
    return pcount_;
}

inline const UpdateContext::ProcessingCounter&
UpdateContext::processingcounter() const& noexcept
{
    return pcount_;
}

inline UpdateContext::TransferCounter& UpdateContext::tcounter() & noexcept
{
    return tcount_;
}

inline const UpdateContext::TransferCounter&
UpdateContext::tcounter() const& noexcept
{
    return tcount_;
}

inline UpdateContext::StreamingCounter& UpdateContext::scounter() & noexcept
{
    return scount_;
}

inline const UpdateContext::StreamingCounter&
UpdateContext::scounter() const& noexcept
{
    return scount_;
}

inline UpdatePipeline& UpdateContext::update_pipeline() noexcept
{
    return update_pipeline_;
}

inline void UpdateContext::stream_data(const uint8_t* data, size_t sz) noexcept
{
    stream_data_ = fun::ByteSpan{data, sz};
}

inline fun::ByteSpan& UpdateContext::stream_data() noexcept
{
    return stream_data_;
}

inline id_type UpdateContext::transaction_group() noexcept
{
    return tgroup_;
}
inline id_type UpdateContext::transaction_key() noexcept
{
    return tkey_;
}

inline void UpdateContext::transaction_group(id_type group) noexcept
{
    tgroup_ = group;
}

inline void UpdateContext::transaction_key(id_type key) noexcept
{
    tkey_ = key;
}

inline fun::vector<size_t>& UpdateContext::block_sizes() noexcept
{
    return block_sizes_;
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__UPDATE_CONTEXT_H_
