
#ifndef COM_TEST_STUBLOGGER_HPP
#define COM_TEST_STUBLOGGER_HPP

#include <iostream>

namespace com
{
namespace test
{
/** @brief Stubbed logger with no real functionality.
 *
 * The StubLogger only consumes log messages, but does not forward them to a real logger.
 */
class StubLogger
{
public:
    /** @brief Sink for streamop calls with variables. */
    template<typename T>
    inline StubLogger& operator<<(T&)
    {
        return *this;
    }

    /** @brief Sink for streamop calls with variables. */
    template<typename T>
    inline StubLogger& operator<<(const T&)
    {
        return *this;
    }

    /** @brief Sink for streamop calls with functions (like std::endl). */
    inline StubLogger& operator<<(std::ostream& (*)(std::ostream&))
    {
        return *this;
    }

    /** @brief Get a pseudo-object of StubLogger. */
    inline static StubLogger& Get()
    {
        StubLogger* tmp = nullptr;
        return *static_cast<StubLogger*>(tmp);
    }
};

} // namespace test
} // namespace com

#endif // COM_TEST_STUBLOGGER_HPP
