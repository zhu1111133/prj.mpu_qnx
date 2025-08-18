// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/fbs/flat_cfg/ucm/lib/cfg/fbs/flat_cfg.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup

#ifndef UCMS_PLATFORM__UCM_APP_CFG_FBS__FLAT_CFG_H_
#define UCMS_PLATFORM__UCM_APP_CFG_FBS__FLAT_CFG_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include <ostream>
#include <flatcfg/flatcfg.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include "ucm/gen/flatc/ucms_flatcfg_generated.h"
#pragma GCC diagnostic pop

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/fun/vector.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {
namespace fbs {

#ifndef UCMS_GMOCK_TESTING
namespace {
flatbuffers::FlatBufferBuilder builder{1024};
}

class Flatcfg : virtual protected ucm::mock::Sequence
{
    static void phony_free(const UCMSFlatBuffer::UCMSEcuCfg*) {}

    using pointer_type = std::unique_ptr<const UCMSFlatBuffer::UCMSEcuCfg,
                                         decltype(&phony_free)>;

public:
    using EcuCfgType = UCMSFlatBuffer::UCMSEcuCfg;

    explicit Flatcfg() noexcept { valid_ = parse(); }

    Flatcfg(Flatcfg&&) noexcept            = default;
    Flatcfg(const Flatcfg&)                = delete;
    Flatcfg& operator=(Flatcfg&&) noexcept = default;
    Flatcfg& operator=(const Flatcfg&)     = delete;
    virtual ~Flatcfg()                     = default;

    virtual bool parse() noexcept
    {

        int vermaj = pop<int>();
        int vermin = pop<int>();

        if (vermaj == 1)  // image_specs, device_specs, memslots_specs
        {
            builder.Clear();
            // MemSlot
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::MemSlot>>
                memslots_v{UCMSFlatBuffer::CreateMemSlot(builder)};
            //auto memslots_v_off = builder.CreateVector(memslots_v);

            // Device
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Device>> devices_v{
                UCMSFlatBuffer::CreateDevice(builder, 1,
                                             builder.CreateString("type"),
                                             builder.CreateString("node"))};
            auto devices_v_off = builder.CreateVector(devices_v);

            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Image>> images_v{};
            images_v.emplace_back(
                UCMSFlatBuffer::CreateImageDirect(builder, 1, "GroupA"));
            images_v.emplace_back(
                UCMSFlatBuffer::CreateImageDirect(builder, 2, "GroupB"));
            auto images_v_off = builder.CreateVector(images_v);

            // Pipeline
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Pipeline>>
                pipeline_v{UCMSFlatBuffer::CreatePipeline(builder)};
            auto pipeline_v_off = builder.CreateVector(pipeline_v);

            // General
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::General>> general_v{
                UCMSFlatBuffer::CreateGeneral(
                    builder, builder.CreateString("/scratch"),
                    builder.CreateString("/db"), true, true, false, true)};
            auto general_v_off = builder.CreateVector(general_v);

            // ExtendedSettings
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::ExtendedSettings>>
                extended_settings_v{UCMSFlatBuffer::CreateExtendedSettings(
                    builder, general_v_off, pipeline_v_off, devices_v_off,
                    images_v_off)};
            auto extended_settings_v_off =
                builder.CreateVector(extended_settings_v);

            // AutosarSettings
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::AutosarSettings>>
                autosar_settings_v{UCMSFlatBuffer::CreateAutosarSettings(
                    builder, builder.CreateString("identifier"), 4,
                    builder.CreateString("1.2.3"))};
            auto autosar_settings_v_off =
                builder.CreateVector(autosar_settings_v);

            // cryptocertificate
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::CryptoCertificate>>
                crypto_cert_v{UCMSFlatBuffer::CreateCryptoCertificate(
                    builder, builder.CreateString("name1"),
                    builder.CreateString("inst1"))};
            auto crypto_cert_v_off = builder.CreateVector(crypto_cert_v);

            // cryptoprovider
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::CryptoProvider>>
                crypto_prov_v{UCMSFlatBuffer::CreateCryptoProvider(
                    builder, builder.CreateString("name1"),
                    builder.CreateString("inst1"))};
            auto crypto_prov_v_off = builder.CreateVector(crypto_prov_v);

            // UCMSEcuCfg
            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder, builder.CreateString("UCMS"), vermaj, vermin,
                autosar_settings_v_off, extended_settings_v_off,
                crypto_prov_v_off, crypto_cert_v_off);

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
        else if (vermaj == 2)  //if functioncluster != UCMS
        {
            builder.Clear();

            // UCMSEcuCfg
            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder, builder.CreateString("functionCluster"), vermaj,
                vermin, 0, 0);

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
        else if (vermaj == 3)  //if autosarsettings = nullptr
        {
            builder.Clear();

            // UCMSEcuCfg
            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder, builder.CreateString("UCMS"), vermaj, vermin, 0, 0);

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
        else if (vermaj == 4) {
            //if (devices == nullptr),(images == nullptr)

            builder.Clear();
            // Create AutosarSettings vector
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::AutosarSettings>>
                autosar_settings_v;
            autosar_settings_v.push_back(
                UCMSFlatBuffer::CreateAutosarSettings(builder));
            auto autosar_settings_v_off =
                builder.CreateVector(autosar_settings_v);

            // Create ExtendedSettings vector
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::ExtendedSettings>>
                extended_settings_v;
            extended_settings_v.push_back(
                UCMSFlatBuffer::CreateExtendedSettings(builder));
            auto extended_settings_v_off =
                builder.CreateVector(extended_settings_v);

            // Create UCMSEcuCfg
            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder,
                builder.CreateString("UCMS"),  // functionCluster
                vermaj, vermin,
                autosar_settings_v_off,  // autosarSettings
                extended_settings_v_off  // extendedSettings
            );

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
        else if (vermaj == 5)  //if extended_settings = nullptr
        {
            builder.Clear();

            builder.Clear();
            // Create AutosarSettings vector
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::AutosarSettings>>
                autosar_settings_v;
            autosar_settings_v.push_back(
                UCMSFlatBuffer::CreateAutosarSettings(builder));
            auto autosar_settings_v_off =
                builder.CreateVector(autosar_settings_v);

            // Create ExtendedSettings vector
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::ExtendedSettings>>
                extended_settings_v;
            extended_settings_v.push_back(
                UCMSFlatBuffer::CreateExtendedSettings(builder));
            auto extended_settings_v_off =
                builder.CreateVector(extended_settings_v);

            (void)extended_settings_v_off;

            // Create UCMSEcuCfg
            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder,
                builder.CreateString("UCMS"),  // functionCluster
                vermaj, vermin,
                autosar_settings_v_off,  // autosarSettings
                0                        // extendedSettings
            );

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
        else if (vermaj == 6)  //if function cluster = nullptr
        {
            builder.Clear();

            // UCMSEcuCfg
            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder, 0, vermaj, vermin, 0, 0);

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
        else if (vermaj == 7)  //if valid_ is not true
        {
            builder.Clear();

            // UCMSEcuCfg
            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder, 0, vermaj, vermin, 0, 0);

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return false;
        }
        else if (vermaj == 8) {
            //if (swc_group == nullptr)

            builder.Clear();
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::MemSlot>>
                memslots_v{UCMSFlatBuffer::CreateMemSlotDirect(builder)};

            // Device
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Device>> devices_v{
                UCMSFlatBuffer::CreateDeviceDirect(builder)};
            auto devices_v_off = builder.CreateVector(devices_v);

            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Image>> images_v{};
            images_v.emplace_back(
                UCMSFlatBuffer::CreateImageDirect(builder, 1));
            images_v.emplace_back(
                UCMSFlatBuffer::CreateImageDirect(builder, 2));
            auto images_v_off = builder.CreateVector(images_v);

            // Pipeline
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Pipeline>>
                pipeline_v{UCMSFlatBuffer::CreatePipeline(builder)};
            auto pipeline_v_off = builder.CreateVector(pipeline_v);

            // General
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::General>> general_v{
                UCMSFlatBuffer::CreateGeneral(
                    builder, builder.CreateString("/scratch"),
                    builder.CreateString("/db"), true, true, false, true)};
            auto general_v_off = builder.CreateVector(general_v);

            // ExtendedSettings
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::ExtendedSettings>>
                extended_settings_v{UCMSFlatBuffer::CreateExtendedSettings(
                    builder, general_v_off, pipeline_v_off, devices_v_off,
                    images_v_off)};
            auto extended_settings_v_off =
                builder.CreateVector(extended_settings_v);

            // AutosarSettings
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::AutosarSettings>>
                autosar_settings_v{UCMSFlatBuffer::CreateAutosarSettings(
                    builder, builder.CreateString("identifier"), 4,
                    builder.CreateString("1.2.3"))};
            auto autosar_settings_v_off =
                builder.CreateVector(autosar_settings_v);

            // UCMSEcuCfg
            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder, builder.CreateString("UCMS"), vermaj, vermin,
                autosar_settings_v_off, extended_settings_v_off);

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
        else if (vermaj == 9) {
            //if (memslots == nullptr)

            builder.Clear();

            // Device
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Device>> devices_v{
                UCMSFlatBuffer::CreateDeviceDirect(builder, 1)};
            auto devices_v_off = builder.CreateVector(devices_v);

            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Image>> images_v{};
            images_v.emplace_back(
                UCMSFlatBuffer::CreateImageDirect(builder, 1));
            images_v.emplace_back(
                UCMSFlatBuffer::CreateImageDirect(builder, 2));
            auto images_v_off = builder.CreateVector(images_v);

            // Pipeline
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Pipeline>>
                pipeline_v{UCMSFlatBuffer::CreatePipeline(builder)};
            auto pipeline_v_off = builder.CreateVector(pipeline_v);

            // General
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::General>> general_v{
                UCMSFlatBuffer::CreateGeneral(
                    builder, builder.CreateString("/scratch"),
                    builder.CreateString("/db"), true, true, false, true)};
            auto general_v_off = builder.CreateVector(general_v);

            // ExtendedSettings
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::ExtendedSettings>>
                extended_settings_v{UCMSFlatBuffer::CreateExtendedSettings(
                    builder, general_v_off, pipeline_v_off, devices_v_off,
                    images_v_off)};
            auto extended_settings_v_off =
                builder.CreateVector(extended_settings_v);

            // AutosarSettings
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::AutosarSettings>>
                autosar_settings_v{UCMSFlatBuffer::CreateAutosarSettings(
                    builder, builder.CreateString("identifier"), 4,
                    builder.CreateString("1.2.3"))};
            auto autosar_settings_v_off =
                builder.CreateVector(autosar_settings_v);

            // UCMSEcuCfg
            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder, builder.CreateString("UCMS"), vermaj, vermin,
                autosar_settings_v_off, extended_settings_v_off);

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
        else if (vermaj == 10)  // crypto provider null
        {
            builder.Clear();

            // MemSlot
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::MemSlot>>
                memslots_v{UCMSFlatBuffer::CreateMemSlot(builder)};
            //auto memslots_v_off = builder.CreateVector(memslots_v);

            // Device
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Device>> devices_v{
                UCMSFlatBuffer::CreateDevice(builder, 1,
                                             builder.CreateString("type"),
                                             builder.CreateString("node"))};
            auto devices_v_off = builder.CreateVector(devices_v);

            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Image>> images_v{};
            images_v.emplace_back(
                UCMSFlatBuffer::CreateImageDirect(builder, 1));
            images_v.emplace_back(
                UCMSFlatBuffer::CreateImageDirect(builder, 2));
            auto images_v_off = builder.CreateVector(images_v);

            // Pipeline
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Pipeline>>
                pipeline_v{UCMSFlatBuffer::CreatePipeline(builder)};
            auto pipeline_v_off = builder.CreateVector(pipeline_v);

            // General
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::General>> general_v{
                UCMSFlatBuffer::CreateGeneral(
                    builder, builder.CreateString("/scratch"),
                    builder.CreateString("/db"), true, true, false, true)};
            auto general_v_off = builder.CreateVector(general_v);

            // ExtendedSettings
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::ExtendedSettings>>
                extended_settings_v{UCMSFlatBuffer::CreateExtendedSettings(
                    builder, general_v_off, pipeline_v_off, devices_v_off,
                    images_v_off)};
            auto extended_settings_v_off =
                builder.CreateVector(extended_settings_v);

            // AutosarSettings
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::AutosarSettings>>
                autosar_settings_v{UCMSFlatBuffer::CreateAutosarSettings(
                    builder, builder.CreateString("identifier"), 4,
                    builder.CreateString("1.2.3"))};
            auto autosar_settings_v_off =
                builder.CreateVector(autosar_settings_v);

            std::vector<flatbuffers::Offset<UCMSFlatBuffer::CryptoCertificate>>
                crypto_cert_v{UCMSFlatBuffer::CreateCryptoCertificate(
                    builder, builder.CreateString("name1"),
                    builder.CreateString("inst1"))};
            auto crypto_cert_v_off = builder.CreateVector(crypto_cert_v);

            // UCMSEcuCfg

            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder, builder.CreateString("UCMS"), vermaj, vermin,
                autosar_settings_v_off, extended_settings_v_off, 0,
                crypto_cert_v_off);

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
        else if (vermaj == 11)  // crypto certificate null
        {
            builder.Clear();

            // MemSlot
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::MemSlot>>
                memslots_v{UCMSFlatBuffer::CreateMemSlot(builder)};
            //auto memslots_v_off = builder.CreateVector(memslots_v);

            // Device
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Device>> devices_v{
                UCMSFlatBuffer::CreateDevice(builder, 1,
                                             builder.CreateString("type"),
                                             builder.CreateString("node"))};
            auto devices_v_off = builder.CreateVector(devices_v);

            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Image>> images_v{};
            images_v.emplace_back(
                UCMSFlatBuffer::CreateImageDirect(builder, 1));
            images_v.emplace_back(
                UCMSFlatBuffer::CreateImageDirect(builder, 2));
            auto images_v_off = builder.CreateVector(images_v);

            // Pipeline
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::Pipeline>>
                pipeline_v{UCMSFlatBuffer::CreatePipeline(builder)};
            auto pipeline_v_off = builder.CreateVector(pipeline_v);

            // General
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::General>> general_v{
                UCMSFlatBuffer::CreateGeneral(
                    builder, builder.CreateString("/scratch"),
                    builder.CreateString("/db"), true, true, false, true)};
            auto general_v_off = builder.CreateVector(general_v);

            // ExtendedSettings
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::ExtendedSettings>>
                extended_settings_v{UCMSFlatBuffer::CreateExtendedSettings(
                    builder, general_v_off, pipeline_v_off, devices_v_off,
                    images_v_off)};
            auto extended_settings_v_off =
                builder.CreateVector(extended_settings_v);

            // AutosarSettings
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::AutosarSettings>>
                autosar_settings_v{UCMSFlatBuffer::CreateAutosarSettings(
                    builder, builder.CreateString("identifier"), 4,
                    builder.CreateString("1.2.3"))};
            auto autosar_settings_v_off =
                builder.CreateVector(autosar_settings_v);

            std::vector<flatbuffers::Offset<UCMSFlatBuffer::CryptoProvider>>
                crypto_prov_v{UCMSFlatBuffer::CreateCryptoProvider(
                    builder, builder.CreateString("name1"),
                    builder.CreateString("inst1"))};
            auto crypto_prov_v_off = builder.CreateVector(crypto_prov_v);

            // UCMSEcuCfg

            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder, builder.CreateString("UCMS"), vermaj, vermin,
                autosar_settings_v_off, extended_settings_v_off,
                crypto_prov_v_off, 0);

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
        else {
            //if (devices == nullptr),(images == nullptr)

            builder.Clear();
            // Create AutosarSettings vector
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::AutosarSettings>>
                autosar_settings_v;
            autosar_settings_v.push_back(
                UCMSFlatBuffer::CreateAutosarSettings(builder));
            auto autosar_settings_v_off =
                builder.CreateVector(autosar_settings_v);

            // Create ExtendedSettings vector
            std::vector<flatbuffers::Offset<UCMSFlatBuffer::ExtendedSettings>>
                extended_settings_v;
            extended_settings_v.push_back(
                UCMSFlatBuffer::CreateExtendedSettings(builder));
            auto extended_settings_v_off =
                builder.CreateVector(extended_settings_v);

            // Create UCMSEcuCfg
            auto ucms_ecu_cfg = UCMSFlatBuffer::CreateUCMSEcuCfg(
                builder,
                builder.CreateString("UCMS"),  // functionCluster
                vermaj, vermin,
                autosar_settings_v_off,  // autosarSettings
                extended_settings_v_off  // extendedSettings
            );

            builder.Finish(ucms_ecu_cfg);

            const UCMSFlatBuffer::UCMSEcuCfg* flatbuf =
                UCMSFlatBuffer::GetUCMSEcuCfg(builder.GetBufferPointer());
            pointer_ = pointer_type(flatbuf, &phony_free);

            valid_ = flatbuf != nullptr;

            return valid_;
        }
    }

    bool isvalid() const noexcept { return valid_; }
    const UCMSFlatBuffer::UCMSEcuCfg& get() const noexcept
    {
        return *pointer_.get();
    }
    const UCMSFlatBuffer::UCMSEcuCfg& operator()() const noexcept
    {
        return *pointer_.get();
    }

private:
    bool valid_{false};
    pointer_type pointer_{nullptr, &phony_free};
};
#else

class Flatcfg final
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class Flatcfg_Mock
    {
    public:
        MOCK_METHOD(bool, parse, (), (noexcept));
        MOCK_METHOD(bool, isvalid, (), (const, noexcept));
        MOCK_METHOD(const UCMSFlatBuffer::UCMSEcuCfg&, get, (),
                    (const, noexcept));
    };
#pragma GCC diagnostic pop

    using Flatcfg_NiceMock = ::testing::NiceMock<Flatcfg_Mock>;
    using Flatcfg_MockPtr  = std::unique_ptr<Flatcfg_NiceMock>;
    static Flatcfg_MockPtr Flatcfg_mock;
    static void make_mock()
    {
        if (not Flatcfg_mock) {
            Flatcfg_mock = std::make_unique<Flatcfg_NiceMock>();
        }
    }

    static Flatcfg_Mock& mock() { return *Flatcfg_mock; }

public:
    using EcuCfgType = UCMSFlatBuffer::UCMSEcuCfg;

    explicit Flatcfg() noexcept { make_mock(); }
    virtual ~Flatcfg() = default;

    Flatcfg(Flatcfg&&) noexcept            = default;
    Flatcfg(const Flatcfg&)                = delete;
    Flatcfg& operator=(Flatcfg&&) noexcept = default;
    Flatcfg& operator=(const Flatcfg&)     = delete;

    virtual bool parse() noexcept { return mock().parse(); }

    bool isvalid() const noexcept { return mock().isvalid(); }

    const UCMSFlatBuffer::UCMSEcuCfg& get() const noexcept
    {
        return mock().get();
    }

    const UCMSFlatBuffer::UCMSEcuCfg& operator()() const noexcept
    {
        return mock().get();
    }
};

#endif
}  // namespace fbs
}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCMS_PLATFORM__UCM_APP_CFG_FBS__FLAT_CFG_H_
