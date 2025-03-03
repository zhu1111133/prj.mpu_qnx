//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/core/array.h"

#include "json/json_input_interface.h"
#include "json/json_input_istream.h"
#include "json/json_parser_interface.h"
#include "json/json_types.h"
#include <NmConfigDefaultValueProvider.h>
#include <NmConfigValidator.h>
#include <NmJsonStorerImp.h>
#include <config_reader.h>
#include <fstream>

namespace nm
{

EErrorCode CConfigReader::loadConfig(const ara::core::String& f_filePath,
                                     CMachineDesignConfig& f_machineDesign,
                                     ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                                     ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                                     CSystemConfig& f_system,
                                     ara::core::Vector<CPncMappingConfig>& f_pncMapping)
{
    // Check file extension
    size_t extIndex = f_filePath.rfind('.', f_filePath.length());
    ara::core::String fileExtension;

    if (extIndex != ara::core::String::npos)
    {
        fileExtension = f_filePath.substr(extIndex + 1U, f_filePath.length() - extIndex);
    }

    if (fileExtension != CFG_JSON_EXTENSION)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load configuration file '" << f_filePath
            << "' : invalid file";
        return EErrorCode::cannotOpen;
    }

    std::ifstream file(f_filePath.c_str());
    if (!file.is_open())
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load configuration file '" << f_filePath
            << "' : cannot open file";
        return EErrorCode::cannotOpen;
    }

    // Create parser instance
    CNmConfigValidatorExt configValidator;
    CNmConfigDefaultValueProvider configDefaultValueProvider;
    CNmJsonStorerImp jsonStorer(configValidator,
                                configDefaultValueProvider,
                                f_machineDesign,
                                f_nmInstantiation,
                                f_udpNmCluster,
                                f_system,
                                f_pncMapping);

    ara::core::Array<char, NM_CONFIG_MAXIMUM_USED_MEMORY> l_memory;
    bosch::vrte::json::JsonParserInterface* jsonParser_p
        = bosch::vrte::json::JsonParserInterface::create_parser(l_memory.size(), l_memory.data(), jsonStorer);
    if (nullptr == jsonParser_p)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load configuration file : fail to create parser.";
        return EErrorCode::cannotStartParsing;
    }

    // Parse Nm configuration
    auto jsonInput                     = bosch::vrte::json::JsonInputIStream(file);
    bosch::vrte::json::JsonError error = jsonParser_p->parse(jsonInput, NM_CONFIG_MAXIMUM_CALLER_DEEPNESS);
    if (bosch::vrte::json::JSON_NO_ERROR != error)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "could not load configuration file : " << bosch::vrte::json::JsonParserInterface::get_error_text(error);
        return EErrorCode::invalidFormat;
    }

    // Complement unspecified configurations
    if (!jsonStorer.complementUnspecifiedConfigs())
    {
        return EErrorCode::invalidFormat;
    }

    // Check parsed data
    bool isValid = configValidator.checkValidation(jsonStorer.m_machineDesignObject,
                                                   jsonStorer.m_nmInstantiationObject,
                                                   jsonStorer.m_udpNmClusterObject,
                                                   jsonStorer.m_systemObject,
                                                   jsonStorer.m_pncMappingObject);
    if (!isValid)
    {
        return EErrorCode::invalidFormat;
    }

    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "NM configuration file successfully loaded.";
    return EErrorCode::ok;
}

} // namespace nm
