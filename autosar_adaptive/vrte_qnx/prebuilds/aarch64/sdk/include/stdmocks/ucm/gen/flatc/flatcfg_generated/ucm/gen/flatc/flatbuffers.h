// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/gen/flatc/ucms_flatcfg_generated/ucm/gen/flatc/flatbuffers.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef FLATBUFFERS_H_
#define FLATBUFFERS_H_

#include <string>
#include <vector>

namespace flatbuffers {
template <typename T>
struct Vector : public std::vector<T>
{
    using std::vector<T>::vector;

    T& Get(uint32_t idx) { return this->at(idx); }
    const T& Get(uint32_t idx) const { return this->at(idx); }
};

struct String : public std::string
{
    using std::string::string;
    std::string str() const { return std::string(c_str(), size()); }
};

template <typename T>
struct Offset
{
    std::unique_ptr<T> off_;

    Offset() { off_ = std::make_unique<T>(); }

    T* operator->() { return off_.get(); }
    operator T*() { return off_.get(); }

    const T* operator->() const { return off_.get(); }
    operator const T*() const { return off_.get(); }
};

using uoffset_t = size_t;

template <typename T, typename IT>
using VectorIterator = typename std::vector<T>::const_iterator;

template <typename T>
T* GetMutableRoot(void* buf)
{
    return reinterpret_cast<T*>(buf);
}

template <typename T>
const T* GetRoot(const void* buf)
{
    // RULECHECKER_comment(1, 1, check_pointer_qualifier_cast_const, "Constness of the pointer here is good for safety reason.", true);
    return GetMutableRoot<T>(const_cast<void*>(buf));
}
}  // namespace flatbuffers

#endif  //FLATBUFFERS_H_
