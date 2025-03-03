// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#ifndef ARA_TSYNC_CONFIGLOADER_H_
#define ARA_TSYNC_CONFIGLOADER_H_

#include "flatcfg/flatcfg.h"
#include "tsync_flatcfg_generated.h"

#include <ara/core/string_view.h>
#include <memory>

namespace ara {
namespace tsync {

class TimeBaseConfiguration;
struct TsyncEthTimeDomain;
struct TsyncConsumerConfig;
struct TsyncProviderConfig;

class ConfigLoader final {
   public:
    ConfigLoader();
    ~ConfigLoader() = default;
    ConfigLoader(const ConfigLoader&) = delete;
    ConfigLoader& operator=(const ConfigLoader&) = delete;
    ConfigLoader(ConfigLoader&&) = delete;
    ConfigLoader& operator=(ConfigLoader&&) = delete;

    const TimeBaseConfiguration& GetConfig() const noexcept;
    void DumpConfig() noexcept;

   private:
    void ParseDomainConfig(std::shared_ptr<void> cfg);
    void ParseEthernetDomainConfig(const TSYNCFlatBuffer::EthGlobalTimeDomainProps& cfg, 
                                TsyncEthTimeDomain& out);
    void ParseConsumerConfig(const TSYNCFlatBuffer::SynchronizedTimeBaseConsumer& cfg, TsyncConsumerConfig& out);
    void ParseProviderConfig(const TSYNCFlatBuffer::SynchronizedTimeBaseProvider& cfg, TsyncProviderConfig& out);
    const TSYNCFlatBuffer::TSYNCEcuCfg* GetEcuCfg(std::shared_ptr<void> cfg);
};
}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_CONFIGLOADER_H_
