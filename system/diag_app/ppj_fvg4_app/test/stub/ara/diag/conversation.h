#ifndef ARA_DIAG_CONVERSATION_H_
#define ARA_DIAG_CONVERSATION_H_

#include <cstdint>
#include <vector>

namespace ara {
namespace core {

template <typename T>
using Vector = std::vector<T>;

} // namespace core

namespace diag {

class Conversation {
public:
    using ConversationRef = Conversation;

    class DiagnosticSession {
    public:
        std::uint8_t Value() const
        {
            return 0U;
        }
    };

    static ara::core::Vector<ConversationRef> GetAllConversations()
    {
        return {};
    }

    DiagnosticSession GetDiagnosticSession() const
    {
        return {};
    }
};

} // namespace diag
} // namespace ara

#endif // ARA_DIAG_CONVERSATION_H_