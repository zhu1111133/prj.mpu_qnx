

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

/// @file         src/lib/utl/oncetoken.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef ONCETOKEN_HPP
#define ONCETOKEN_HPP

#include <functional>
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
/**
 * @brief some case, we want run destructed.
 */
class OnceToken
{
public:
    using Ptr = std::shared_ptr<OnceToken>;
    typedef std::function<void(void)> task;

    explicit OnceToken(const task& onConstructed, task onDestructed = nullptr) /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
        : m_onDestructed{nullptr}
    {
        onConstructed();
        m_onDestructed = std::move(onDestructed);
    }

    ~OnceToken()
    {
        try {
            if (m_onDestructed) {
                m_onDestructed();
            }
        }
        // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
        catch (const std::exception& e) {
            //std::cerr << e.what() << '\n';
        }
        catch (...) {
            //std::cerr << "Unknown exception caught in destructor.'\n'";
        }
    }

private:
    task m_onDestructed{std::nullptr_t()};
    /// Explicit parameterized constructor
    OnceToken() noexcept = delete;

    /// Copy Semantics
    OnceToken(const OnceToken&) = delete;
    /// Move Semantics
    OnceToken(OnceToken&& that) noexcept = delete;
    /// Copy Semantics
    OnceToken& operator=(const OnceToken& that) = delete;
    /// Move Semantics
    OnceToken& operator=(OnceToken&&) = delete;
};

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //ONCETOKEN_HPP
