/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "file_element_parser.h"

#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

using ara::core::Optional;
using ara::core::Result;
using ara::core::StringView;
using ara::per::PerErrc;

namespace config
{
namespace _detail
{

Result<StringView>
FileElementParser::parseName(const FileInterfaceT* iFileNullable,
                             const FileDeploymentT* dFileNullable,
                             StringView fsName) noexcept
{
    using RetT = Result<StringView>;

    // check name is available
    if ((iFileNullable == nullptr) && (dFileNullable == nullptr))
    {
        ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] both interface and deployment are null";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // deployment takes priority over interface
    if (dFileNullable != nullptr)
    {
        if ((dFileNullable->fileName() == nullptr) || (dFileNullable->fileName()->size() == 0U))
        {
            ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] no fileName found in deployment";
            return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
        }
        return StringView { dFileNullable->fileName()->c_str(), dFileNullable->fileName()->size() };
    }
    else
    {
        if ((iFileNullable->fileName() == nullptr) || (iFileNullable->fileName()->size() == 0U))
        {
            ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] no fileName found in interface";
            return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
        }
        return StringView { iFileNullable->fileName()->c_str(), iFileNullable->fileName()->size() };
    }
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>
FileElementParser::parseUpdateStrategy(const FileInterfaceT* iFileNullable,
                                       const FileDeploymentT* dFileNullable,
                                       StringView fsName,
                                       StringView fileName) noexcept
{
    using RetT = Result<Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>;

    // check updateStrategy is available
    if ((iFileNullable == nullptr) && (dFileNullable == nullptr))
    {
        ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << ", fileElement: " << fileName
                            << "] both interface and deployment are null";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // deployment takes priority over interface
    STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum tempUpdateStrategy {
        (dFileNullable != nullptr) ? dFileNullable->updateStrategy() : iFileNullable->updateStrategy()
    };
    ParsedFrom parsedFrom { (dFileNullable != nullptr) ? ParsedFrom::DEPLOYMENT : ParsedFrom::INTERFACE };

    // parse value
    ElementUpdateStrategy elementUpdateStrategy;
    switch (tempUpdateStrategy)
    {
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Delete:
            elementUpdateStrategy = ElementUpdateStrategy::DELETE;
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", fileElement: " << fileName
                               << ", updateStrategy: DELETE] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::KeepExisting:
            elementUpdateStrategy = ElementUpdateStrategy::KEEP_EXISTING;
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", fileElement: " << fileName
                               << ", updateStrategy: KEEP_EXISTING] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Overwrite:
            elementUpdateStrategy = ElementUpdateStrategy::OVERWRITE;
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", fileElement: " << fileName
                               << ", updateStrategy: OVERWRITE] loaded updateStrategy";
            break;
        default:
            ARA_PER_LOG_ERROR()
                << "[fsMapping: " << fsName << ", fileElement: " << fileName
                << "] failed to parse updateStrategy value (enum): " << static_cast<int>(tempUpdateStrategy);
            return RetT::FromError(PerErrc::kExtConfigParsingFailed);
    }

    // success
    return RetT::FromValue(RetT::value_type::value_type { elementUpdateStrategy, parsedFrom });
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Optional<std::pair<StringView, ParsedFrom>>
FileElementParser::parseContentUri(const FileInterfaceT* iFileNullable,
                                   const FileDeploymentT* dFileNullable,
                                   StringView fsName,
                                   StringView fileName) noexcept
{
    // setup
    ParsedFrom parsedFrom {};
    Optional<StringView> contentUri {};
    bool iUriExists { (iFileNullable != nullptr) && (iFileNullable->contentUri() != nullptr) &&
                      (iFileNullable->contentUri()->size() != 0U) };
    bool dUriExists { (dFileNullable != nullptr) && (dFileNullable->contentUri() != nullptr) &&
                      (dFileNullable->contentUri()->size() != 0U) };

    // try to parse content uri
    if (dUriExists)
    {
        contentUri = StringView { dFileNullable->contentUri()->c_str(), dFileNullable->contentUri()->size() };
        parsedFrom = ParsedFrom::DEPLOYMENT;
        ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", fileElement: " << fileName
                           << ", contentUri: " << *contentUri << "] loaded contentUri";
    }
    else if (iUriExists)
    {
        contentUri = StringView { iFileNullable->contentUri()->c_str(), iFileNullable->contentUri()->size() };
        parsedFrom = ParsedFrom::INTERFACE;
        ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", fileElement: " << fileName
                           << ", contentUri: " << *contentUri << "] loaded contentUri";
    }
    else
    {
        // it is allowed for contentUri to be absent, even if updateStrategy != DELETE (ar-21-11)
        ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", fileElement: " << fileName << "] no contentUri found";
    }

    // return parsed data if available
    if (contentUri.has_value())
    {
        return {
            {*contentUri, parsedFrom}
        };
    }
    else
    {
        return ara::core::nullopt;
    }
}

}  // namespace _detail
}  // namespace config
