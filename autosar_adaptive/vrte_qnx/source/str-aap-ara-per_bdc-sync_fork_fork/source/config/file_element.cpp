/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "file_element.h"

#include "_detail/file_element_parser.h"
#include "flatc/str_flatcfg_generated.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <unistd.h>

#include <utility>

using ara::core::Optional;
using ara::core::Result;
using ara::core::StringView;
using ara::per::PerErrc;

// definitions for declarations from header file
namespace config
{
/* RULECHECKER_comment(1, 4, check_max_parameters, "Required by current design.", false) */
FileElement::FileElement(const FileInterfaceT* iFileNullable,
                         const FileDeploymentT* dFileNullable,
                         StringView fsName,
                         Result<void>& resOut) noexcept
{
    using _detail::FileElementParser;
    using _detail::ParsedFrom;

    // get name first so that we can use it in log messages
    auto nameRes { FileElementParser::parseName(iFileNullable, dFileNullable, fsName) };
    if (!nameRes.HasValue())
    {
        resOut = Result<void>::FromError(nameRes.Error());
        return;
    }
    m_name = nameRes.Value();

    // get update strategy
    ParsedFrom updateStrategyParsedFrom {};
    auto updateStrategyPairOptRes { FileElementParser::parseUpdateStrategy(iFileNullable, dFileNullable, fsName, m_name) };
    if (!updateStrategyPairOptRes.HasValue())
    {
        resOut = Result<void>::FromError(updateStrategyPairOptRes.Error());
        return;
    }
    else if (updateStrategyPairOptRes.Value().has_value())
    {
        m_updateStrategy = updateStrategyPairOptRes.Value()->first;
        updateStrategyParsedFrom = updateStrategyPairOptRes.Value()->second;
    }
    else  // required by MISRA 6-4-2
    { }

    // get contentUri
    ParsedFrom contentUriParsedFrom {};
    auto contentUriPairOpt { FileElementParser::parseContentUri(iFileNullable, dFileNullable, fsName, m_name) };
    if (contentUriPairOpt.has_value())
    {
        m_contentUri = contentUriPairOpt->first;
        contentUriParsedFrom = contentUriPairOpt->second;
    }

    // check that contentUri is not present if updateStrategy == DELETE
    if (m_contentUri.has_value() && (m_updateStrategy == ElementUpdateStrategy::DELETE))
    {
        // error if both were parsed in the same section
        if (updateStrategyParsedFrom == contentUriParsedFrom)
        {
            ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << ", fileElement: " << m_name
                                << "] found contentUri but updateStrategy == DELETE";
            resOut = Result<void>::FromError(PerErrc::kExtConfigConstraintFailed);
            return;
        }
        // can't keep contentUri
        else
        {
            ARA_PER_LOG_WARN() << "[fsMapping: " << fsName << ", fileElement: " << m_name
                               << "] removing contentUri because updateStrategy == DELETE";
            m_contentUri.reset();
        }
    }
    // likely not what the user wants
    else if (!m_contentUri.has_value() && m_updateStrategy.has_value() &&
             (m_updateStrategy != ElementUpdateStrategy::DELETE))
    {
        ARA_PER_LOG_WARN() << "[fsMapping: " << fsName << ", fileElement: " << m_name
                           << "] no contentUri found but updateStrategy != DELETE";
    }
    else  // required by MISRA 6-4-2
    { }

    // check that file referenced by contentUri can be accessed
    if (m_contentUri.has_value() && (::access(m_contentUri->data(), R_OK)) != 0)
    {
        ARA_PER_LOG_WARN() << "[fsMapping: " << fsName << ", fileElement: " << m_name << ", contentUri: " << *m_contentUri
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
