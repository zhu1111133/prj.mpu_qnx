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

/// @file         ucm/lib/swc/db/result.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__RESULT_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__RESULT_H_

#include <bitset>
#include <functional>

#include "ucm/lib/swc/error.h"
#include "ucm/lib/swc/irecord.h"
#include "ucm/lib/swc/hrecord.h"
#include "ucm/lib/swc/frecord.h"
#include "ucm/lib/swc/srecord.h"

#ifdef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
#ifndef UCMS_GMOCK_TESTING
class Result final : virtual protected ucm::mock::Sequence
{

public:
    explicit Result() = default;

    Result(Result&&)      = default;
    Result(Result const&) = delete;

    Result& operator=(Result&&)      = default;
    Result& operator=(Result const&) = delete;

    ~Result() = default;

    fun::vector<IRecord>& irecords() & noexcept;
    fun::vector<HRecord>& hrecords() & noexcept;
    fun::vector<FRecord>& frecords() & noexcept;
    fun::vector<SRecord>& srecords() & noexcept;
    fun::vector<unique_type>& uniques() & noexcept;

    fun::vector<IRecord> irecords() && noexcept;
    fun::vector<HRecord> hrecords() && noexcept;
    fun::vector<FRecord> frecords() && noexcept;
    fun::vector<SRecord> srecords() && noexcept;
    fun::vector<unique_type> uniques() && noexcept;

    const fun::vector<IRecord>& irecords() const& noexcept;
    const fun::vector<HRecord>& hrecords() const& noexcept;
    const fun::vector<FRecord>& frecords() const& noexcept;
    const fun::vector<SRecord>& srecords() const& noexcept;
    const fun::vector<unique_type>& uniques() const& noexcept;

    void add_record(IRecord&&) { pop<void>(); }
    void add_record(HRecord&&) { pop<void>(); }
    void add_record(FRecord&&) { pop<void>(); }
    void add_record(SRecord&&) { pop<void>(); }
    void add_unique(unique_type&&) { pop<void>(); }

    void set_count(unique_type) noexcept;

    const unique_type& get_count() const noexcept;

    void set_uniques(fun::vector<unique_type>&&) noexcept(
        std::is_nothrow_move_assignable<fun::vector<unique_type>>::value)
    {}

    void set_uniques(const fun::vector<unique_type>&) noexcept(
        std::is_nothrow_copy_assignable<fun::vector<unique_type>>::value)
    {}

    void set_records(fun::vector<IRecord>&&) noexcept(
        std::is_nothrow_move_assignable<fun::vector<IRecord>>::value)
    {}

#ifndef UT_MOCK_CONFIG_UCM_LIB_SWC_DB_RESULT_NO_POP
    void set_records(fun::vector<HRecord>&&) noexcept(
        std::is_nothrow_move_assignable<fun::vector<HRecord>>::value)
    {}
#else
    void set_records(fun::vector<HRecord>&& recs) noexcept(
        std::is_nothrow_move_assignable<fun::vector<HRecord>>::value)
    {
        hrecords_ = std::move_if_noexcept(recs);
    }
#endif

    void set_records(fun::vector<FRecord>&&) noexcept(
        std::is_nothrow_move_assignable<fun::vector<FRecord>>::value)
    {}

    void set_records(fun::vector<SRecord>&&) noexcept(
        std::is_nothrow_move_assignable<fun::vector<SRecord>>::value)
    {}

private:
    unique_type count_{0U};
    fun::vector<IRecord> irecords_{};
    fun::vector<HRecord> hrecords_{};
    fun::vector<FRecord> frecords_{};
    fun::vector<SRecord> srecords_{};
    fun::vector<unique_type> uniques_{};
};

inline void Result::set_count(unique_type) noexcept
{
    pop<void>();
}

inline const unique_type& Result::get_count() const noexcept
{
    return pop<unique_type const&>();
}

inline fun::vector<IRecord>& Result::irecords() & noexcept
{
    return pop<fun::vector<IRecord>&>();
}

inline fun::vector<HRecord>& Result::hrecords() & noexcept
{
#ifndef UT_MOCK_CONFIG_UCM_LIB_SWC_DB_RESULT_NO_POP
    return pop<fun::vector<HRecord>&>();
#else
    return hrecords_;
#endif
}

inline fun::vector<FRecord>& Result::frecords() & noexcept
{
    return pop<fun::vector<FRecord>&>();
}

inline fun::vector<SRecord>& Result::srecords() & noexcept
{
    return pop<fun::vector<SRecord>&>();
}

inline fun::vector<unique_type>& Result::uniques() & noexcept
{
    return pop<fun::vector<unique_type>&>();
}

inline fun::vector<IRecord> Result::irecords() && noexcept
{
    return pop<fun::vector<IRecord>>();
}

inline fun::vector<HRecord> Result::hrecords() && noexcept
{
#ifndef UT_MOCK_CONFIG_UCM_LIB_SWC_DB_RESULT_NO_POP
    return pop<fun::vector<HRecord>>();
#else
    return hrecords_;
#endif
}

inline fun::vector<FRecord> Result::frecords() && noexcept
{
    return pop<fun::vector<FRecord>>();
}

inline fun::vector<SRecord> Result::srecords() && noexcept
{
    return pop<fun::vector<SRecord>>();
}

inline fun::vector<unique_type> Result::uniques() && noexcept
{
    return pop<fun::vector<unique_type>>();
}

inline const fun::vector<unique_type>& Result::uniques() const& noexcept
{
    return pop<fun::vector<unique_type> const&>();
}

inline const fun::vector<IRecord>& Result::irecords() const& noexcept
{
    return pop<fun::vector<IRecord> const&>();
}

inline const fun::vector<HRecord>& Result::hrecords() const& noexcept
{
#ifndef UT_MOCK_CONFIG_UCM_LIB_SWC_DB_RESULT_NO_POP
    return pop<fun::vector<HRecord> const&>();
#else
    return hrecords_;
#endif
}

inline const fun::vector<FRecord>& Result::frecords() const& noexcept
{
    return pop<fun::vector<FRecord> const&>();
}

inline const fun::vector<SRecord>& Result::srecords() const& noexcept
{
    return pop<fun::vector<SRecord> const&>();
}

#else
class Result final
{
public:
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class Result_Mock
    {
    public:
        MOCK_METHOD((const unique_type&), get_count, (), (noexcept));

        MOCK_METHOD((fun::vector<IRecord>&), irecords, (), (noexcept, ref(&)));
        MOCK_METHOD((fun::vector<HRecord>&), hrecords, (), (noexcept, ref(&)));
        MOCK_METHOD((fun::vector<FRecord>&), frecords, (), (noexcept, ref(&)));
        MOCK_METHOD((fun::vector<SRecord>&), srecords, (), (noexcept, ref(&)));
        MOCK_METHOD((fun::vector<unique_type>&), uniques, (),
                    (noexcept, ref(&)));

        MOCK_METHOD((fun::vector<IRecord>), irecords, (), (noexcept, ref(&&)));
        MOCK_METHOD((fun::vector<HRecord>), hrecords, (), (noexcept, ref(&&)));
        MOCK_METHOD((fun::vector<FRecord>), frecords, (), (noexcept, ref(&&)));
        MOCK_METHOD((fun::vector<SRecord>), srecords, (), (noexcept, ref(&&)));
        MOCK_METHOD((fun::vector<unique_type>), uniques, (),
                    (noexcept, ref(&&)));

        Result_Mock()
        {
            using ::testing::_;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, irecords()).WillByDefault(ReturnRef(irecords_));
            ON_CALL(*this, hrecords()).WillByDefault(ReturnRef(hrecords_));
            ON_CALL(*this, frecords()).WillByDefault(ReturnRef(frecords_));
            ON_CALL(*this, srecords()).WillByDefault(ReturnRef(srecords_));
            ON_CALL(*this, uniques()).WillByDefault(ReturnRef(uniques_));
            ON_CALL(*this, uniques()).WillByDefault(ReturnRef(uniques_));
            ON_CALL(*this, get_count()).WillByDefault(ReturnRef(count_));
        }

    private:
        fun::vector<IRecord> irecords_{};
        fun::vector<HRecord> hrecords_{};
        fun::vector<FRecord> frecords_{};
        fun::vector<SRecord> srecords_{};
        fun::vector<unique_type> uniques_{};
        unique_type count_{};
    };
#pragma GCC diagnostic pop

    using Result_NiceMock = ::testing::NiceMock<Result_Mock>;
    using Result_MockPtr  = std::unique_ptr<Result_NiceMock>;
    static Result_MockPtr Result_mock;

    static void make_mock()
    {
        if (not Result_mock) {
            Result_mock = std::make_unique<Result_NiceMock>();
        }
    }

    static Result_Mock& mock() { return *Result_mock; }

public:
    explicit Result() { make_mock(); };

    Result(Result&&)      = default;
    Result(Result const&) = delete;

    Result& operator=(Result&&)      = default;
    Result& operator=(Result const&) = delete;

    ~Result() = default;

    fun::vector<IRecord>& irecords() & noexcept { return mock().irecords(); }
    fun::vector<HRecord>& hrecords() & noexcept { return mock().hrecords(); }
    fun::vector<FRecord>& frecords() & noexcept { return mock().frecords(); }
    fun::vector<SRecord>& srecords() & noexcept { return mock().srecords(); }
    fun::vector<unique_type>& uniques() & noexcept { return mock().uniques(); }

    fun::vector<IRecord> irecords() && noexcept { return mock().irecords(); }
    fun::vector<HRecord> hrecords() && noexcept { return mock().hrecords(); }
    fun::vector<FRecord> frecords() && noexcept { return mock().frecords(); }
    fun::vector<SRecord> srecords() && noexcept { return mock().srecords(); }
    fun::vector<unique_type> uniques() && noexcept { return mock().uniques(); }

    const fun::vector<IRecord>& irecords() const& noexcept
    {
        return mock().irecords();
    }
    const fun::vector<HRecord>& hrecords() const& noexcept
    {
        return mock().hrecords();
    }
    const fun::vector<FRecord>& frecords() const& noexcept
    {
        return mock().frecords();
    }
    const fun::vector<SRecord>& srecords() const& noexcept
    {
        return mock().srecords();
    }
    const fun::vector<unique_type>& uniques() const& noexcept
    {
        return mock().uniques();
    }

    void add_record(IRecord&&) {}
    void add_record(HRecord&&) {}
    void add_record(FRecord&&) {}
    void add_record(SRecord&&) {}
    void add_unique(unique_type&&) {}

    void set_count(unique_type) noexcept;

    const unique_type& get_count() const noexcept
    {
        return mock().get_count();
    };

    void set_uniques(fun::vector<unique_type>&&) noexcept(
        std::is_nothrow_move_assignable<fun::vector<unique_type>>::value)
    {}

    void set_uniques(const fun::vector<unique_type>&) noexcept(
        std::is_nothrow_copy_assignable<fun::vector<unique_type>>::value)
    {}

    void set_records(fun::vector<IRecord>&&) noexcept(
        std::is_nothrow_move_assignable<fun::vector<IRecord>>::value)
    {}

    void set_records(fun::vector<HRecord>&&) noexcept(
        std::is_nothrow_move_assignable<fun::vector<HRecord>>::value)
    {}

    void set_records(fun::vector<FRecord>&&) noexcept(
        std::is_nothrow_move_assignable<fun::vector<FRecord>>::value)
    {}

    void set_records(fun::vector<SRecord>&&) noexcept(
        std::is_nothrow_move_assignable<fun::vector<SRecord>>::value)
    {}
};
#endif
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__RESULT_H_
