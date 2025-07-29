//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================
#include "s2s/s2s_e2e_factory.hpp"

namespace com
{
namespace s2s
{
com::e2e::IE2EProtector* getProtector(const S2SE2EConfig& cfg)
{
    EndToEndTransformationDescription desc  = cfg.e2eDescription;
    EndToEndTransformationISignalProps prop = cfg.e2eProps;

    com::e2e::StateMachineConfig sm{desc.windowSizeValid,
                                    desc.windowSizeInvalid,
                                    desc.windowSizeInit,
                                    desc.clearFromValidToInvalid,
                                    desc.maxErrorStateInit,
                                    desc.maxErrorStateInvalid,
                                    desc.maxErrorStateValid,
                                    desc.minOkStateInit,
                                    desc.minOkStateInvalid,
                                    desc.minOkStateValid};

    if (desc.profileName == "PROFILE_04")
    {
        com::e2e::ProfileConfig_04 profile_04{prop.dataIds[0U],
                                              prop.minDataLength,
                                              prop.maxDataLength,
                                              desc.maxDeltaCounter,
                                              0, // offset
                                              sm};
        return ::com::e2e::getE2EProtector(profile_04);
    }
    else if (desc.profileName == "PROFILE_05")
    {
        com::e2e::ProfileConfig_05 profile_05{prop.dataIds[0U],
                                              prop.dataLength,
                                              desc.maxDeltaCounter,
                                              0, // offset
                                              sm};
        return ::com::e2e::getE2EProtector(profile_05);
    }
    else if (desc.profileName == "PROFILE_06")
    {
        com::e2e::ProfileConfig_06 profile_06{prop.dataIds[0U],
                                              prop.minDataLength,
                                              prop.maxDataLength,
                                              desc.maxDeltaCounter,
                                              0, // offset
                                              sm};
        return ::com::e2e::getE2EProtector(profile_06);
    }
    else if (desc.profileName == "PROFILE_07")
    {
        com::e2e::ProfileConfig_07 profile_07{prop.dataIds[0U],
                                              prop.minDataLength,
                                              prop.maxDataLength,
                                              desc.maxDeltaCounter,
                                              0, // offset
                                              sm};
        return ::com::e2e::getE2EProtector(profile_07);
    }
    else if (desc.profileName == "PROFILE_11")
    {
        com::e2e::ProfileConfig_11 profile_11{prop.dataIds[0U],
                                              desc.dataIdMode,
                                              prop.dataLength,
                                              desc.maxDeltaCounter,
                                              0, // crcOffset
                                              sm};
        return ::com::e2e::getE2EProtector(profile_11);
    }

    return nullptr;
}

com::e2e::IE2EChecker* getChecker(const S2SE2EConfig& cfg)
{
    EndToEndTransformationDescription desc  = cfg.e2eDescription;
    EndToEndTransformationISignalProps prop = cfg.e2eProps;

    com::e2e::StateMachineConfig sm{desc.windowSizeValid,
                                    desc.windowSizeInvalid,
                                    desc.windowSizeInit,
                                    desc.clearFromValidToInvalid,
                                    desc.maxErrorStateInit,
                                    desc.maxErrorStateInvalid,
                                    desc.maxErrorStateValid,
                                    desc.minOkStateInit,
                                    desc.minOkStateInvalid,
                                    desc.minOkStateValid};

    if (desc.profileName == "PROFILE_04")
    {
        com::e2e::ProfileConfig_04 profile_04{prop.dataIds[0U],
                                              prop.minDataLength,
                                              prop.maxDataLength,
                                              desc.maxDeltaCounter,
                                              0, // offset
                                              sm};
        return ::com::e2e::getE2EChecker(profile_04);
    }
    else if (desc.profileName == "PROFILE_05")
    {
        com::e2e::ProfileConfig_05 profile_05{prop.dataIds[0U],
                                              prop.dataLength,
                                              desc.maxDeltaCounter,
                                              0, // offset
                                              sm};
        return ::com::e2e::getE2EChecker(profile_05);
    }
    else if (desc.profileName == "PROFILE_06")
    {
        com::e2e::ProfileConfig_06 profile_06{prop.dataIds[0U],
                                              prop.minDataLength,
                                              prop.maxDataLength,
                                              desc.maxDeltaCounter,
                                              0, // offset
                                              sm};
        return ::com::e2e::getE2EChecker(profile_06);
    }
    else if (desc.profileName == "PROFILE_07")
    {
        com::e2e::ProfileConfig_07 profile_07{prop.dataIds[0U],
                                              prop.minDataLength,
                                              prop.maxDataLength,
                                              desc.maxDeltaCounter,
                                              0, // offset
                                              sm};
        return ::com::e2e::getE2EChecker(profile_07);
    }
    else if (desc.profileName == "PROFILE_11")
    {
        com::e2e::ProfileConfig_11 profile_11{prop.dataIds[0U],
                                              desc.dataIdMode,
                                              prop.dataLength,
                                              desc.maxDeltaCounter,
                                              0, // crcOffset
                                              sm};
        return ::com::e2e::getE2EChecker(profile_11);
    }

    return nullptr;
}

} // namespace s2s
} // namespace com
