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

/// @file         ucm/lib/swc/frecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__FRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__FRECORD_H_

#include "ucm/lib/fun/vector.h"

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/types.h"
#include "ucm/lib/swc/peruri.h"
#include "ucm/lib/swc/depunit.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class FRecord : virtual protected ucm::mock::Sequence
{

public:
    enum class Type : unsigned
    {
        kCurr,
        kNext,
        kRemove
    };

    explicit FRecord() = default;

    explicit FRecord(unique_type&& unique, unique_type&& cookie, Type&& type,
                     DepUnit&& swunit, fun::string&& fsroot,
                     fun::vector<fun::string>&& fslist,
                     fun::vector<PerUri>&& pulist) noexcept
        : type_(std::move(type))
        , swunit_(std::move(swunit))
        , unique_(std::move(unique))
        , cookie_(std::move(cookie))
        , fsroot_(std::move(fsroot))
        , fslist_(std::move(fslist))
        , pulist_(std::move(pulist))
    {}

    explicit FRecord(unique_type&& unique, unique_type&& cookie, Type&& type,
                     DepUnit&& swunit, fun::string&& fsroot,
                     fun::vector<fun::string>&& fslist) noexcept
        : FRecord{std::move(unique),    std::move(cookie), std::move(type),
                  std::move(swunit),    std::move(fsroot), std::move(fslist),
                  fun::vector<PerUri>{}}
    {}

    explicit FRecord(unique_type unique, unique_type cookie, const Type& type,
                     DepUnit&& swunit, const fun::string& fsroot,
                     fun::vector<fun::string>&& fslist,
                     fun::vector<PerUri>&& pulist) noexcept
        : FRecord(unique_type(unique), unique_type(cookie), Type(type),
                  std::move(swunit), fun::string(fsroot), std::move(fslist),
                  std::move(pulist))
    {}

    explicit FRecord(unique_type unique, unique_type cookie, const Type& type,
                     DepUnit&& swunit, fun::string&& fsroot,
                     fun::vector<fun::string>&& fslist) noexcept
        : FRecord(unique_type(unique), unique_type(cookie), Type(type),
                  std::move(swunit), std::move(fsroot), std::move(fslist))
    {}

    explicit FRecord(Type&& type, DepUnit&& swunit, fun::string&& fsroot,
                     fun::vector<fun::string>&& fslist) noexcept
        : FRecord(0, 0, std::move(type), std::move(swunit), std::move(fsroot),
                  std::move(fslist))
    {}

    explicit FRecord(Type&&, DepUnit&&, fun::string&&,
                     fun::vector<fun::string>&&, fun::vector<PerUri>&&) noexcept
    {}

    FRecord(FRecord&&)      = default;
    FRecord(FRecord const&) = default;

    FRecord& operator=(FRecord&&)      = default;
    FRecord& operator=(FRecord const&) = default;

    virtual ~FRecord() = default;

    void set_type(Type&&) noexcept;
    void set_fsroot(fun::string&&) noexcept;

    Type& type() & noexcept;
    DepUnit& swunit() & noexcept;
    unique_type& unique() & noexcept;
    unique_type& cookie() & noexcept;
    fun::string& fsroot() & noexcept;
    fun::vector<fun::string>& fslist() & noexcept;
    fun::vector<PerUri>& pulist() & noexcept;

    Type type() && noexcept;
    DepUnit swunit() && noexcept;
    unique_type unique() && noexcept;
    unique_type cookie() && noexcept;
    fun::string fsroot() && noexcept;
    fun::vector<fun::string> fslist() && noexcept;
    fun::vector<PerUri> pulist() && noexcept;

    const Type& type() const& noexcept;
    const DepUnit& swunit() const& noexcept;
    const unique_type& unique() const& noexcept;
    const unique_type& cookie() const& noexcept;
    const fun::string& fsroot() const& noexcept;
    const fun::vector<fun::string>& fslist() const& noexcept;
    const fun::vector<PerUri>& pulist() const& noexcept;

    const auto& swname() const noexcept;
    const auto& version() const noexcept;

    bool add_pu(PerUri&& pu, bool only_if_proc_exists = true) noexcept;

protected:
    Type type_{};
    DepUnit swunit_{};
    unique_type unique_{};
    unique_type cookie_{};
    fun::string fsroot_{};
    fun::vector<fun::string> fslist_{};
    fun::vector<PerUri> pulist_{};
};

template <typename OS>
OS operator<<(OS&& os, FRecord const&)
{
    return os;
}

inline void FRecord::set_type(Type&&) noexcept {}

inline void FRecord::set_fsroot(fun::string&&) noexcept {}

inline FRecord::Type& FRecord::type() & noexcept
{
    return pop<FRecord::Type&>();
}

inline DepUnit& FRecord::swunit() & noexcept
{
    return pop<DepUnit&>();
}

inline unique_type& FRecord::unique() & noexcept
{
    return pop<unique_type&>();
}

inline unique_type& FRecord::cookie() & noexcept
{
    return pop<unique_type&>();
}

inline fun::string& FRecord::fsroot() & noexcept
{
    return pop<fun::string&>();
}

inline fun::vector<fun::string>& FRecord::fslist() & noexcept
{
    return pop<fun::vector<fun::string>&>();
}

inline fun::vector<PerUri>& FRecord::pulist() & noexcept
{
    return pop<fun::vector<PerUri>&>();
}

inline FRecord::Type FRecord::type() && noexcept
{
    return pop<FRecord::Type>();
}

inline DepUnit FRecord::swunit() && noexcept
{
    return pop<DepUnit>();
}

inline unique_type FRecord::unique() && noexcept
{
    return pop<unique_type>();
}

inline unique_type FRecord::cookie() && noexcept
{
    return pop<unique_type>();
}

inline fun::string FRecord::fsroot() && noexcept
{
    return pop<fun::string>();
}

inline fun::vector<fun::string> FRecord::fslist() && noexcept
{
    return pop<fun::vector<fun::string>>();
}

inline fun::vector<PerUri> FRecord::pulist() && noexcept
{
    return pop<fun::vector<PerUri>>();
}

inline const FRecord::Type& FRecord::type() const& noexcept
{
    return pop<FRecord::Type const&>();
}

inline const unique_type& FRecord::unique() const& noexcept
{
    return pop<unique_type const&>();
}

inline const unique_type& FRecord::cookie() const& noexcept
{
    return pop<unique_type const&>();
}

inline const DepUnit& FRecord::swunit() const& noexcept
{
    return pop<DepUnit const&>();
}

inline const fun::string& FRecord::fsroot() const& noexcept
{
    return pop<fun::string const&>();
}

inline const fun::vector<fun::string>& FRecord::fslist() const& noexcept
{
    return pop<fun::vector<fun::string> const&>();
}

inline const fun::vector<PerUri>& FRecord::pulist() const& noexcept
{
    return pop<fun::vector<PerUri> const&>();
}

inline const auto& FRecord::swname() const noexcept
{
    return pop<fun::string const&>();
}

inline const auto& FRecord::version() const noexcept
{
    return pop<Version const&>();
}

inline bool FRecord::add_pu(PerUri&&, bool) noexcept
{
    return pop<bool>();
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__FRECORD_H_
