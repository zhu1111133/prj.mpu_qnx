#ifndef ARA_DIAG_CONVERSATION_H_
#define ARA_DIAG_CONVERSATION_H_

#include <cstdint>
#include <functional>
#include <vector>

namespace ara {
namespace core {

template <typename T>
using Vector = std::vector<T>;

} // namespace core

namespace diag {

using SessionControlType = std::uint8_t;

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

inline void ResetConversationState()
{
    ConfiguredSessions().clear();
    VisitedSessions().clear();
}

} // namespace test

class Conversation {
public:
    using ConversationRef = std::reference_wrapper<Conversation>;

    class DiagnosticSession {
    public:
        explicit DiagnosticSession(std::uint8_t value = 0U) : m_value(value) {}

        std::uint8_t Value() const
        {
            test::VisitedSessions().push_back(m_value);
            return m_value;
        }

    private:
        std::uint8_t m_value;
    };

    explicit Conversation(std::uint8_t session = 0U) : m_session(session) {}

    static ara::core::Vector<ConversationRef> GetAllConversations()
    {
        ara::core::Vector<ConversationRef> conversations{};
        static std::vector<Conversation> storage{};
        storage.clear();
        storage.reserve(test::ConfiguredSessions().size());
        for (const std::uint8_t session : test::ConfiguredSessions())
        {
            storage.emplace_back(session);
            conversations.emplace_back(storage.back());
        }
        return conversations;
    }

    DiagnosticSession GetDiagnosticSession() const
    {
        return DiagnosticSession{m_session};
    }

    template <typename Callback>
    int SetDiagnosticSessionNotifier(Callback&& callback)
    {
        callback(static_cast<SessionControlType>(m_session));
        return 0;
    }

private:
    std::uint8_t m_session;
};

} // namespace diag
} // namespace ara

#endif // ARA_DIAG_CONVERSATION_H_