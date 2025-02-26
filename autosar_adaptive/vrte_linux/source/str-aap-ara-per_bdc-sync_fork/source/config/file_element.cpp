/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "file_element.h"

#include "flatc/str_flatcfg_generated.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <unistd.h>

#include <utility>

using ara::core::Optional;
using ara::core::Result;
using ara::core::StringView;
using ara::per::PerErrc;
using utils::Log;

using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
using FileDeploymentT = STRFlatBuffer::PersistencyFile;

// anonymous namespace, gives internal linkage to all symbols
namespace
{
/// @brief Used to report from which part of the configuration a value was parsed.
enum class ParsedFrom
{
    INTERFACE = 0,
    DEPLOYMENT = 1
};

/// @brief Helper to parse and combine interface and deployment update strategy.
/// @pre   At least one of iFileNullable and dFileNullable is non-null.
Result<Optional<std::pair<config::ElementUpdateStrategy, ParsedFrom>>>
parseUpdateStrategy(const FileInterfaceT* iFileNullable,
                    const FileDeploymentT* dFileNullable,
                    StringView fsName,
                    StringView fileName) noexcept
{
    using RetT = Result<Optional<std::pair<config::ElementUpdateStrategy, ParsedFrom>>>;

    // deployment takes priority over interface
    STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum tempUpdateStrategy =
        (dFileNullable != nullptr) ? dFileNullable->updateStrategy() : iFileNullable->updateStrategy();
    ParsedFrom parsedFrom = (dFileNullable != nullptr) ? ParsedFrom::DEPLOYMENT : ParsedFrom::INTERFACE;

    // parse value
    config::ElementUpdateStrategy elementUpdateStrategy;
    switch (tempUpdateStrategy)
    {
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum_Delete:
            elementUpdateStrategy = config::ElementUpdateStrategy::DELETE;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << fileName
                          << ", updateStrategy: DELETE] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum_KeepExisting:
            elementUpdateStrategy = config::ElementUpdateStrategy::KEEP_EXISTING;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << fileName
                          << ", updateStrategy: KEEP_EXISTING] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum_Overwrite:
            elementUpdateStrategy = config::ElementUpdateStrategy::OVERWRITE;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << fileName
                          << ", updateStrategy: OVERWRITE] loaded updateStrategy";
            break;
        default:
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << fileName
                           << "] failed to parse updateStrategy value (enum): " << static_cast<int>(tempUpdateStrategy);
            return RetT::FromError(PerErrc::kExtInternal);
    }

    // success
    return RetT::FromValue(RetT::value_type::value_type { elementUpdateStrategy, parsedFrom });
}

}  // namespace

// definitions for declarations from header file
namespace config
{

FileElement::FileElement(const FileInterfaceT* iFileNullable,
                         const FileDeploymentT* dFileNullable,
                         StringView fsName,
                         Result<void>* resOut) noexcept
{
    // get name first so that we can use it in log messages
    if (iFileNullable != nullptr)
    {
        m_name = StringView { iFileNullable->fileName()->c_str(), iFileNullable->fileName()->size() };
    }
    else
    {
        m_name = StringView { dFileNullable->fileName()->c_str(), dFileNullable->fileName()->size() };
    }

    // get update strategy
    ParsedFrom updateStrategyParsedFrom {};
    auto updateStrategyRes = parseUpdateStrategy(iFileNullable, dFileNullable, fsName, m_name);
    if (!updateStrategyRes.HasValue())
    {
        *resOut = Result<void>::FromError(updateStrategyRes.Error());
        return;
    }
    else if (updateStrategyRes.Value().has_value())
    {
        m_updateStrategy = updateStrategyRes.Value()->first;
        updateStrategyParsedFrom = updateStrategyRes.Value()->second;
    }
    else  // required by MISRA 6-4-2
    { }

    // get contentUri
    ParsedFrom contentUriParsedFrom {};
    bool iUriExists = (iFileNullable != nullptr) && (iFileNullable->contentUri() != nullptr) &&
                      (iFileNullable->contentUri()->size() != 0U);
    bool dUriExists = (dFileNullable != nullptr) && (dFileNullable->contentUri() != nullptr) &&
                      (dFileNullable->contentUri()->size() != 0U);
    if (dUriExists)  // deployment takes priority
    {
        m_contentUri = StringView { dFileNullable->contentUri()->c_str(), dFileNullable->contentUri()->size() };
        contentUriParsedFrom = ParsedFrom::DEPLOYMENT;
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << m_name
                      << ", contentUri: " << *m_contentUri << "] loaded contentUri";
    }
    else if (iUriExists)  // fallback to interface
    {
        m_contentUri = StringView { iFileNullable->contentUri()->c_str(), iFileNullable->contentUri()->size() };
        contentUriParsedFrom = ParsedFrom::INTERFACE;
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << m_name
                      << ", contentUri: " << *m_contentUri << "] loaded contentUri";
    }
    else  // it is allowed for contentUri to be absent, even if updateStrategy != DELETE
    {
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << m_name
                      << "] no contentUri found";
    }

    // check that contentUri is not present if updateStrategy == DELETE
    if (m_contentUri.has_value() && (m_updateStrategy == ElementUpdateStrategy::DELETE))
    {
        // error if both were parsed in the same section
        if (updateStrategyParsedFrom == contentUriParsedFrom)
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << m_name
                           << "] found contentUri but updateStrategy == DELETE";
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
        // can't keep contentUri
        else
        {
            Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << m_name
                          << "] removing contentUri because updateStrategy == DELETE";
            m_contentUri.reset();
        }
    }
    // likely not what the user wants
    else if (!m_contentUri.has_value() && m_updateStrategy.has_value() &&
             (m_updateStrategy != ElementUpdateStrategy::DELETE))
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << m_name
                      << "] no contentUri found but updateStrategy != DELETE";
    }
    else  // required by MISRA 6-4-2
    { }

    // check that file referenced by contentUri can be accessed
    if (m_contentUri.has_value() && (::access(m_contentUri->data(), R_OK)) != 0)
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << m_name
                      << ", contentUri: " << *m_contentUri
                      << "] file referenced by contentUri cannot be accessed with read permissions";
    }
}

Optional<ElementUpdateStrategy>
FileElement::updateStrategy() const noexcept
{
    return m_updateStrategy;
}

StringView
FileElement::name() const noexcept
{
    return m_name;
}

Optional<StringView>
FileElement::contentUri() const noexcept
{
    return m_contentUri;
}

bool
operator<(const FileElement& lhs, const FileElement& rhs) noexcept
{
    return lhs.name() < rhs.name();
}

bool
operator<(const FileElement& lhs, StringView rhs) noexcept
{
    return lhs.name() < rhs;
}

bool
operator<(StringView lhs, const FileElement& rhs) noexcept
{
    return lhs < rhs.name();
}

}  // namespace config
