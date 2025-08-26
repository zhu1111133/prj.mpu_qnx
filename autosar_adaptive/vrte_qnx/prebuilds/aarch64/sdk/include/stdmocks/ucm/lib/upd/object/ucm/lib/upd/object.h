// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/upd/object.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__OBJECT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__OBJECT_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/types.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/span.h"
#include "ucm/lib/utl/file_io.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/update_counter.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class Object final : virtual protected ucm::mock::Sequence
{

public:
    using ObjectCounter = utl::CounterPair<usize_type>;

    enum class Method : unsigned
    {
        kUpload,
        kStream,
    };

    enum class FileId : uint8_t
    {
        kTotSize,
        kAtag,
        kBIT,
        kManifest,
        kData,
        kEnumMax
    };

    explicit Object(const Method&, size_t) {}

    explicit Object(const Method&, size_t, fun::string&&) {}

    explicit Object(const Method&, size_t, const fun::string&) {}

    explicit Object(size_t, const fun::string&) {}

    Object(Object&&)      = default;
    Object(Object const&) = delete;

    Object& operator=(Object&&)      = default;
    Object& operator=(Object const&) = delete;

    ~Object() = default;

    utl::PosixFIO& file() & noexcept;
    ObjectCounter& counters() & noexcept;

    const Method& method() const& noexcept;
    const ObjectCounter& counters() const& noexcept;
    const fun::string& filepath() const& noexcept;

    lib::err::Error open(FileId, bool) noexcept
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error close(FileId) noexcept { return pop<lib::err::Error>(); }
    lib::err::Error sync(FileId) noexcept { return pop<lib::err::Error>(); }
    lib::err::Error write(FileId, fun::ByteSpan, off_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error write(FileId, fun::ByteSpan) noexcept
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error file_create(FileId, std::size_t) noexcept
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error file_exists(FileId) noexcept
    {
        return pop<lib::err::Error>();
    }
    std::size_t file_size(FileId) const noexcept { return pop<size_t>(); }
    lib::err::Error save_package_size() noexcept
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error load_package_size() noexcept
    {
        return pop<lib::err::Error>();
    }

    void method(Method) noexcept {};

    const fun::string& filepath(FileId) const& noexcept
    {
        return pop<const fun::string&>();
    }
};

inline utl::PosixFIO& Object::file() & noexcept
{
    return pop<utl::PosixFIO&>();
}

inline Object::ObjectCounter& Object::counters() & noexcept
{
    return pop<ObjectCounter&>();
}

inline const Object::Method& Object::method() const& noexcept
{
    return pop<Method&>();
}

inline const Object::ObjectCounter& Object::counters() const& noexcept
{
    return pop<ObjectCounter const&>();
}

inline const fun::string& Object::filepath() const& noexcept
{
    return pop<fun::string const&>();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__OBJECT_H_
