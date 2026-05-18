#ifndef ARA_DIAG_CONVERSATION_H_
#define ARA_DIAG_CONVERSATION_H_

#include <cstdint>
#include <stdexcept>
#include <vector>

namespace ara {
namespace core {

template <typename T>
using Vector = std::vector<T>;

} // namespace core

namespace diag {

namespace test {

inline std::vector<std::uint8_t>& ConfiguredSessions()
{
    static std::vector<std::uint8_t> sessions{};
    return sessions;
}

inline std::vector<std::uint8_t>& VisitedSessions()
{
    static std::vector<std::uint8_t> sessions{};
    return sessions;
}

inline bool& ThrowOnGetAllConversations()
{
    static bool should_throw{false};
    return should_throw;
}

inline bool& ThrowOnSessionValue()
{
    static bool should_throw{false};
    return should_throw;
}

inline void ResetConversationState()
{
    ConfiguredSessions().clear();
    VisitedSessions().clear();
    ThrowOnGetAllConversations() = false;
    ThrowOnSessionValue() = false;
}

} // namespace test

class Conversation {
public:
    using ConversationRef = Conversation;

    class DiagnosticSession {
    public:
        explicit DiagnosticSession(std::uint8_t value = 0U) : m_value(value) {}

        std::uint8_t Value() const
        {
            if (test::ThrowOnSessionValue())
            {
                throw std::runtime_error("session value failure");
            }

            test::VisitedSessions().push_back(m_value);
            return m_value;
        }

    private:
        std::uint8_t m_value;
    };

    explicit Conversation(std::uint8_t session = 0U) : m_session(session) {}

    static ara::core::Vector<ConversationRef> GetAllConversations()
    {
        if (test::ThrowOnGetAllConversations())
        {
            throw std::runtime_error("conversation lookup failure");
        }

        ara::core::Vector<ConversationRef> conversations{};
        for (const std::uint8_t session : test::ConfiguredSessions())
        {
            conversations.emplace_back(session);
        }
        return conversations;
    }

    DiagnosticSession GetDiagnosticSession() const
    {
        return DiagnosticSession{m_session};
    }

private:
    std::uint8_t m_session;
};

} // namespace diag
} // namespace ara

#endif // ARA_DIAG_CONVERSATION_H_