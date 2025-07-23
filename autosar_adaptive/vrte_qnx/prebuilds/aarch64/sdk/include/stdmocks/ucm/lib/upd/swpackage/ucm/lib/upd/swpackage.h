//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/swpackage.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       dsh8cob
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_SWPACKAGE_H_
#define UCM_AAP_LIBRARY_LIB_UPD_SWPACKAGE_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/pkg/bin/swp_process.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

#ifndef UCMS_GMOCK_TESTING

class SWPackage : virtual protected ucm::mock::Sequence
{
public:
    using PackageBlockFiles = lib::pkg::bin::SWP_Process::PackageBlockFiles;
    using BlockId           = lib::pkg::bin::SWP_Process::BlockId;
    using ManifestResult =
        lib::fun::Result<lib::pkg::mnf::Manifest, lib::err::Error>;

    explicit SWPackage(const fun::string&, PackageBlockFiles&&, size_t) {}

    SWPackage(SWPackage&&)      = delete;
    SWPackage(SWPackage const&) = delete;

    SWPackage& operator=(SWPackage&&)      = delete;
    SWPackage& operator=(SWPackage const&) = delete;

    virtual ~SWPackage() = 0;

    virtual lib::err::Error swp_verify() noexcept
    {
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error swp_extract() noexcept
    {
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error swp_verify_block(BlockId) noexcept
    {
        return pop<lib::err::Error>();
    };
    virtual lib::err::Error swp_extract_block(BlockId) noexcept
    {
        return pop<lib::err::Error>();
    };

    const fun::string& manifest() const noexcept
    {
        return pop<fun::string const&>();
    }

    const fun::string& artefact(size_t) const noexcept
    {
        return pop<fun::string const&>();
    }

    virtual lib::err::Error make_processor() noexcept
    {
        return pop<lib::err::Error>();
    }
    pkg::bin::SWP_Process& processor() noexcept
    {
        return pop<pkg::bin::SWP_Process&>();
    }

    bool is_processor_valid() const noexcept { return pop<bool>(); }

    virtual lib::err::Error swp_get_artefacts() noexcept = 0;

    const lib::fun::string& outpath() noexcept { return pop<fun::string&>(); };

    virtual ManifestResult load_manifest() noexcept = 0;

    virtual lib::err::Error swp_reload() noexcept
    {
        return pop<lib::err::Error>();
    }

protected:
    fun::string outpath_{};
    size_t pkg_sz_{};
    PackageBlockFiles files_{};
    fun::string manifest_{};
    fun::vector<fun::string> artefacts_{};
    std::unique_ptr<pkg::bin::SWP_Process> processor_{};

    void sort_artefacts() {}
};

inline SWPackage::~SWPackage() = default;

#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

using ::testing::ByMove;
using ::testing::Return;

class SWPackage_Mock
{
public:
    MOCK_METHOD(lib::err::Error, swp_verify, (), (noexcept));
    MOCK_METHOD(lib::err::Error, swp_extract, (), (noexcept));
    MOCK_METHOD(lib::err::Error, swp_verify_block, (), (noexcept));
    MOCK_METHOD(lib::err::Error, swp_extract_block, (), (noexcept));
    MOCK_METHOD(fun::string&, manifest, (), (const, noexcept));
    MOCK_METHOD(fun::string&, artefact, (), (const, noexcept));
    MOCK_METHOD(lib::err::Error, make_processor, (), (noexcept));
    MOCK_METHOD(pkg::bin::SWP_Process&, processor, (), (noexcept));
    MOCK_METHOD(bool, is_processor_valid, (), (const, noexcept));
    MOCK_METHOD(const fun::string&, outpath, (), (noexcept));
    MOCK_METHOD((lib::fun::Result<lib::pkg::mnf::Manifest, lib::err::Error>),
                load_manifest, (), (noexcept));

    fun::string dummy_string_{};

    SWPackage_Mock()
    {
        using ::testing::Return;
        using ::testing::ReturnRef;
        ON_CALL(*this, swp_verify())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, swp_extract())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, swp_verify_block())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, swp_extract_block())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, manifest()).WillByDefault(ReturnRef(dummy_string_));
        ON_CALL(*this, artefact()).WillByDefault(ReturnRef(dummy_string_));
        ON_CALL(*this, make_processor())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, is_processor_valid()).WillByDefault(Return(true));
        ON_CALL(*this, outpath()).WillByDefault(ReturnRef(dummy_string_));
        ON_CALL(*this, load_manifest())
            .WillByDefault(Return(ByMove(
                lib::fun::Result<lib::pkg::mnf::Manifest, lib::err::Error>::
                    FromValue(lib::pkg::mnf::Manifest{}))));
        //ON_CALL(*this, processor()).WillByDefault(Return()); //Abstract class
    }
};
#pragma GCC diagnostic pop

using SWPackage_NiceMock = ::testing::NiceMock<SWPackage_Mock>;
using SWPackage_MockPtr  = std::unique_ptr<SWPackage_NiceMock>;
extern SWPackage_MockPtr SWPackage_mock;

class SWPackage
{

public:
    static SWPackage_MockPtr make_mock()
    {
        return std::make_unique<SWPackage_NiceMock>();
    }

    static SWPackage_Mock& mock() { return *SWPackage_mock; }

public:
    using PackageBlockFiles = lib::pkg::bin::SWP_Process::PackageBlockFiles;
    using BlockId           = lib::pkg::bin::SWP_Process::BlockId;
    using ManifestResult =
        lib::fun::Result<lib::pkg::mnf::Manifest, lib::err::Error>;

    explicit SWPackage(const fun::string&, PackageBlockFiles&&, size_t) {}

    SWPackage(SWPackage&&)      = delete;
    SWPackage(SWPackage const&) = delete;

    SWPackage& operator=(SWPackage&&)      = delete;
    SWPackage& operator=(SWPackage const&) = delete;

    virtual ~SWPackage() = default;

    virtual lib::err::Error swp_verify() noexcept
    {
        return mock().swp_verify();
    }

    virtual lib::err::Error swp_extract() noexcept
    {
        return mock().swp_extract();
    }

    virtual lib::err::Error swp_verify_block(BlockId) noexcept
    {
        return mock().swp_verify_block();
    };

    virtual lib::err::Error swp_extract_block(BlockId) noexcept
    {
        return mock().swp_extract_block();
    };

    const fun::string& manifest() const noexcept { return mock().manifest(); }

    const fun::string& artefact(size_t) const noexcept
    {
        return mock().artefact();
    }

    virtual lib::err::Error make_processor() noexcept
    {
        return mock().make_processor();
    }

    pkg::bin::SWP_Process& processor() noexcept { return mock().processor(); }

    bool is_processor_valid() const noexcept
    {
        return mock().is_processor_valid();
    }

    virtual lib::err::Error swp_get_artefacts() noexcept = 0;

    const lib::fun::string& outpath() noexcept { return mock().outpath(); };

    virtual ManifestResult load_manifest() noexcept = 0;

protected:
    fun::string outpath_{};
    size_t pkg_sz_{};
    PackageBlockFiles files_{};
    fun::string manifest_{};
    fun::vector<fun::string> artefacts_{};
    std::unique_ptr<pkg::bin::SWP_Process> processor_{};

    void sort_artefacts() {}
};

#endif
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_SWPACKAGE_H_
