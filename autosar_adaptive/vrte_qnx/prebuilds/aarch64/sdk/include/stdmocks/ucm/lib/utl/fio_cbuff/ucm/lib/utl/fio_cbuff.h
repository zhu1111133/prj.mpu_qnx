// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/ucm/lib/utl/fio_cbuff/ucm/lib/utl/fio_cbuff.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLARFORM__UCM_LIB_UTL__FIO_CBUFF_H_
#define UCMS_PLARFORM__UCM_LIB_UTL__FIO_CBUFF_H_

#include <sys/types.h>

#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/utl/posix_fio.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

#ifndef UCMS_GMOCK_TESTING

class FIO_CBuff final : virtual protected ucm::mock::Sequence
{
public:
    enum class Mode : unsigned
    {
        kNOP,
        kNRead,         ///< Direct read
        kPRead,         ///< Load cache from file
        kNWrite,        ///< Save cache to file
        kPWrite,        ///< Direct write
    };

    enum class Code : unsigned
    {
        kNOP,
        kReadFile,          ///< Direct read
        kLoadCache,         ///< Load cache from file
        kSaveCache,         ///< Save cache to file
        kWriteFile,         ///< Direct write
        kReadCache,         ///< Read from cache
        kWriteCache,        ///< Write to cache
    };

    struct Command
    {
        Mode  iomode_{Mode::kNOP};      ///< Mode of the I/O operation
        Code  iocode_{Code::kNOP};      ///< Code of the I/O operation
        off_t lastio_{0};               ///< number of bytes from the last operation
        off_t cbytes_{0};               ///< number of I/O bytes so far
        off_t nbytes_{0};               ///< total number of bytes requested
        off_t offset_{0};               ///< FIO offset for the operation
        off_t bufpos_{0};               ///< Position in the cache buffer
        off_t begoff_{0};               ///< Begin offset for the operation
        off_t endoff_{0};               ///< End offset for the operation
    };

    // clang-format off
    template<typename T,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    static fun::Result<FIO_CBuff, err::Error>
    create(PosixFIO&, T) noexcept
    {
        using Error = err::Error;
        using Result = fun::Result<FIO_CBuff, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<FIO_CBuff>());
        }
        else {
            return Result(pop<Error>());
        }
    }
    // clang-format on

    explicit FIO_CBuff() noexcept = default;

    explicit FIO_CBuff(off_t, off_t) noexcept {}

    FIO_CBuff(      FIO_CBuff&&) = default;
    FIO_CBuff(const FIO_CBuff& ) = delete;

    FIO_CBuff& operator=(      FIO_CBuff&&) = default;
    FIO_CBuff& operator=(const FIO_CBuff& ) = delete;

    ~FIO_CBuff() = default;

    bool dirty() const noexcept { return pop<bool>(); }

    void dirty(bool) noexcept {}

    bool query(Command&) noexcept { return pop<bool>(); }

    void fiopos(off_t) noexcept {}

    bool update(Command&) noexcept { return pop<bool>(); }

    Command makecmd(Mode) noexcept { return pop<Command>(); }

    Command makecmd(Mode, off_t) noexcept { return pop<Command>(); }

    Command makecmd(Mode, off_t, off_t) noexcept { return pop<Command>(); }
};

#else   // UCMS_GMOCK_TESTING

class FIO_CBuff
{
public:
    enum class Mode : unsigned
    {
        kNOP,
        kNRead,         ///< Direct read
        kPRead,         ///< Load cache from file
        kNWrite,        ///< Save cache to file
        kPWrite,        ///< Direct write
    };

    enum class Code : unsigned
    {
        kNOP,
        kReadFile,          ///< Direct read
        kLoadCache,         ///< Load cache from file
        kSaveCache,         ///< Save cache to file
        kWriteFile,         ///< Direct write
        kReadCache,         ///< Read from cache
        kWriteCache,        ///< Write to cache
    };

    struct Command
    {
        Mode  iomode_{Mode::kNOP};      ///< Mode of the I/O operation
        Code  iocode_{Code::kNOP};      ///< Code of the I/O operation
        off_t lastio_{0};               ///< number of bytes from the last operation
        off_t cbytes_{0};               ///< number of I/O bytes so far
        off_t nbytes_{0};               ///< total number of bytes requested
        off_t offset_{0};               ///< FIO offset for the operation
        off_t bufpos_{0};               ///< Position in the cache buffer
        off_t begoff_{0};               ///< Begin offset for the operation
        off_t endoff_{0};               ///< End offset for the operation
    };

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class FIO_CBuff_Mock
    {
    public:
        MOCK_METHOD(bool, dirty, (), (const, noexcept));
        MOCK_METHOD(void, dirty, (bool flag), (noexcept));
        MOCK_METHOD(bool, query, (Command& cmd), (noexcept));
        MOCK_METHOD(void, fiopos, (off_t offset), (noexcept));
        MOCK_METHOD(bool, update, (Command& cmd), (noexcept));
        MOCK_METHOD(Command, makecmd, (Mode mode), (noexcept));
        MOCK_METHOD(Command, makecmd, (Mode mode, off_t offset), (noexcept));
        MOCK_METHOD(Command, makecmd, (Mode mode, off_t beg, off_t end), (noexcept));

        FIO_CBuff_Mock()
        {
            using ::testing::_;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, dirty())
                .WillByDefault(Return(false));
            ON_CALL(*this, dirty(_))
                .WillByDefault([](bool dirty) { (void)dirty; });
            ON_CALL(*this, query(Command& cmd))
                .WillByDefault(Return(true));
            ON_CALL(*this, fiopos(_))
                .WillByDefault([](off_t fiopos) { (void)fiopos; });
            ON_CALL(*this, update(Command& cmd))
                .WillByDefault(Return(true));
            ON_CALL(*this, makecmd(Mode mode))
                .WillByDefault(Return(Command{}));
            ON_CALL(*this, makecmd(Mode mode, off_t offset))
                .WillByDefault(Return(Command{}));
            ON_CALL(*this, makecmd(Mode mode, off_t beg, off_t end))
                .WillByDefault(Return(Command{}));
        }
    };
#pragma GCC diagnostic pop

    using FIO_CBuff_NiceMock = ::testing::NiceMock<FIO_CBuff_Mock>;
    using FIO_CBuff_MockPtr  = std::unique_ptr<FIO_CBuff_NiceMock>;
    static FIO_CBuff_MockPtr FIO_CBuff_mock;

    static void make_mock()
    {
        if (not FIO_CBuff_mock) {
            FIO_CBuff_mock = std::make_unique<FIO_CBuff_NiceMock>();
        }
    }

    static FIO_CBuff_Mock& mock() { return *FIO_CBuff_mock; }

public:
    template<typename T,
           std::enable_if_t<
               std::is_integral<T>::value &&
              !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    static lib::fun::Result<FIO_CBuff, lib::err::Error>
    create(PosixFIO&, T) noexcept
    {
        return lib::fun::Result<FIO_CBuff, lib::err::Error>{FIO_CBuff{}};
    }

    explicit FIO_CBuff() = default;

    explicit FIO_CBuff(off_t, off_t) noexcept {}

    FIO_CBuff(FIO_CBuff&&) noexcept = default;
    FIO_CBuff(const FIO_CBuff&)     = delete;

    FIO_CBuff& operator=(FIO_CBuff&&)      = default;
    FIO_CBuff& operator=(const FIO_CBuff&) = delete;

    virtual ~FIO_CBuff() {}

    bool dirty() const noexcept { return mock().dirty(); }

    void dirty(bool) noexcept {}

    bool query(Command& cmd) noexcept { return mock().query(cmd); }

    void fiopos(off_t) noexcept {}

    bool update(Command& cmd) noexcept { return mock().update(cmd); }

    Command makecmd(Mode mode) noexcept { return mock().makecmd(mode); }

    Command makecmd(Mode mode, off_t offset) noexcept
    { return mock().makecmd(mode, offset); }

    Command makecmd(Mode mode, off_t beg, off_t end) noexcept
    { return mock().makecmd(mode, beg, end); }
};

#endif  // UCMS_GMOCK_TESTING

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLARFORM__UCM_LIB_UTL__FIO_CBUFF_H_
