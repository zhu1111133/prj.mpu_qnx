#ifndef CONVERSATION_H_INCLUDED
#define CONVERSATION_H_INCLUDED

#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>
#include <cstdint>
#include <functional>

#include <gmock/gmock.h>

namespace ara
{
namespace diag
{
namespace internal
{
class ConversationImpl;
}

enum class ActivityStatusType
{
    kActive   = 0x00,  ///<  Currently active; i.e. request is currently processed or non-default session is active.
    kInactive = 0x01,  ///<  Currently not active
};

/**
 * @brief Type for the active security level.
 * @traceid{SWS_DM_00705}@tracestatus{draft}
 * @uptrace{RS_AP_00125}
 */
enum class SecurityLevelType : std::uint8_t
{
    kLocked = 0x00,  ///<  security level locked;
    // k<configuration_dependent> ///< i.e. the security is enabled, configuration dependent; formula:
    // (SecurityAccessType (requestSeed) + 1) / 2
};

/**
 * @brief Type for the active diagnostic session.
 * @traceid{SWS_DM_00706}@tracestatus{draft}
 * @uptrace{RS_AP_00125}
 */
enum class SessionControlType : std::uint8_t
{
    kDefaultSession                = 0x01,  ///< default session according to IS0 14229-1.
    kProgrammingSession            = 0x02,  ///< programming session according to IS0 14229-1.
    kExtendedDiagnosticSession     = 0x03,  ///< extended diagnostic session according to IS0 14229-1.
    kSafetySystemDiagnosticSession = 0x04   ///< safety system diagnostic session according to IS0 14229-1.
    ///< configuration dependent sessions
};

// Stub for ara::diag::Metainfo class
class MetaInfo
{
};
/**
 * @brief Conversation interface
 *
 * @traceid{SWS_DM_00693}@tracestatus{draft}
 * @uptrace{RS_Diag_04166}
 * @uptrace{RS_Diag_04169}
 */
class Conversation
{
public:
    using ConversationRef = std::reference_wrapper<ara::diag::Conversation>;

    /**
     * @brief Get one conversation based on given MetaInfo
     * @returns Conversation object or error
     * @param metaInfo contains additional meta information
     *
     * @traceid{SWS_DM_00692}@tracestatus{draft}
     * @uptrace{RS_AP_00139}
     * @uptrace{RS_Diag_04169}
     * @uptrace{RS_Diag_04170}
     */
    static ara::core::Result<ConversationRef> GetConversation(const MetaInfo& metaInfo);

    /**
     * @brief Get all possible conversations
     * @returns a vector of all possibe Conversation objects
     *
     * @traceid{SWS_DM_00782}@tracestatus{draft}
     * @uptrace{RS_Diag_04166}
     * @uptrace{RS_Diag_04169}
     * @uptrace{RS_Diag_04209}
     * @uptrace{RS_Diag_04210}
     */
    static ara::core::Vector<ConversationRef> GetAllConversations()

    {
        return m_conversations;
    }

    MOCK_CONST_METHOD0(GetActivityStatus, ara::core::Result<ActivityStatusType>());
    MOCK_METHOD1(SetActivityNotifier, ara::core::Result<void>(std::function<void(ActivityStatusType)> notifier));

    static ara::core::Vector<ConversationRef> m_conversations;

    /**
     * @brief Ctor is vendor-specific
     *
     * @traceid{SWS_DM_00703}@tracestatus{draft}
     */
    // The constructor is made public for testing, otherwise we would need a manager class to create the  objects
    Conversation() = default;

    /**
     * @brief Dtor is vendor-specific
     *
     * @traceid{SWS_DM_00704}@tracestatus{draft}
     * @uptrace{RS_AP_00134}
     */
    ~Conversation() noexcept = default;

private:
    Conversation(const Conversation&) = delete;             // non construction-copyable
    Conversation& operator=(const Conversation&) = delete;  // non copyable
};
}  // namespace diag
}  // namespace ara

#endif  // CONVERSATION_H_INCLUDED
