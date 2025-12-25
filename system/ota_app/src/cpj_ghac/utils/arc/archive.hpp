

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/arc/archive.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef ARCHIVE_HPP
#define ARCHIVE_HPP

#include "typesdefine.hpp"
namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace arc
{
class Archive
{
public:
    using Ptr = std::unique_ptr<Archive>;
    /// Virtual destructor
    virtual ~Archive() = default;

    struct Item
    {
        String path;
        UInt64 size;
    };
    using List = std::vector<Item>;

    template <typename T, typename... U>
    static std::unique_ptr<Archive> make(U&&... u)
    {
        return std::unique_ptr<Archive>(new T(static_cast<U&&>(u)...));
    }

    void open(String const&);
    void root(String const&);
    void close();

    List list();
    void extract();
    void extract(String const&);
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    String root();
    UInt64 size();

protected:
    /// Explicit parameterized constructor
    explicit Archive() = default;

    /// Copy Semantics
    Archive(const Archive&) = delete;
    /// Move Semantics
    Archive(Archive&& that) noexcept = delete;
    /// Copy Semantics
    Archive& operator=(const Archive& that) = delete;
    /// Move Semantics
    Archive& operator=(Archive&&) = delete;
    enum class State : std::uint8_t
    {
        uninitialized,
        opened,
        done
    };
    State state{State::uninitialized};

    // interface implementation
    virtual void openArchive() = 0;
    virtual List listArchive() = 0;
    virtual void closeArchive() = 0;
    virtual void extractArchive(String const&) = 0;

    static String realPath(String const&);

    String m_root{};
    String m_path{};
    std::mutex m_mutex{};
};

}  // namespace arc
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //ARCHIVE_HPP
