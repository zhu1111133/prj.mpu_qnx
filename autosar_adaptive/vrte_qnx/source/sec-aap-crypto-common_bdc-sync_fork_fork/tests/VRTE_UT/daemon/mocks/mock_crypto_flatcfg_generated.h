//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Important Note: This file is a mock of the generated flatbuffer header file. This is has to be
// modified accordingly with changes in generated flatbuffer header file.

#ifndef TESTS_VRTE_UT_DAEMON_MOCKS_MOCK_CRYPTO_FLATCFG_GENERATED
#define TESTS_VRTE_UT_DAEMON_MOCKS_MOCK_CRYPTO_FLATCFG_GENERATED

#include "../stubs/flatbuffers/flatbuffers.h"

#include <gmock/gmock.h>
#include <stdint.h>
#include <string>

namespace CRYPTOFlatBuffer
{
namespace testing
{
class Mock_CryptoModuleInstantiation
{
public:
    MOCK_CONST_METHOD0(ruleContextKey, flatbuffers::String*());
};

class Mock_CryptoKeySlotContentAllowedUsage
{
public:
    MOCK_CONST_METHOD0(cryptoAllowedKeyslotUsage, flatbuffers::String*());
    MOCK_CONST_METHOD0(ruleContextKey, int32_t());
};

enum class CryptoKeySlotTypeEnum : int8_t
{
    Machine = 0,
    Application = 1,
    MIN = Machine,
    MAX = Application
};
enum class CryptoObjectTypeEnum : int8_t
{
    Undefined = 0,
    SymmetricKey = 1,
    PrivateKey = 2,
    PublicKey = 3,
    Signature = 4,
    SecretSeed = 5,
    MIN = Undefined,
    MAX = SecretSeed
};

class Mock_RO_UID
{
public:
    MOCK_CONST_METHOD0(ro_uid, uint32_t());
};

class Mock_CryptoKeySlot
{
public:
    MOCK_CONST_METHOD0(ruleContextKey, flatbuffers::String*());
    MOCK_CONST_METHOD0(shortName, flatbuffers::String*());
    MOCK_CONST_METHOD0(cryptoAlgId, flatbuffers::String*());
    MOCK_CONST_METHOD0(cryptoObjectType, CryptoObjectTypeEnum());
    MOCK_CONST_METHOD0(slotCapacity, uint32_t());
    MOCK_CONST_METHOD0(slotType, CryptoKeySlotTypeEnum());
    MOCK_CONST_METHOD0(allowedModification_allowContentTypeChange, bool());
    MOCK_CONST_METHOD0(allocateShadowCopy, bool());
    MOCK_CONST_METHOD0(allowedModification_exportability, bool());
    MOCK_CONST_METHOD0(allowedModification_maxNumberOfAllowedUpdates, uint32_t());
    MOCK_CONST_METHOD0(allowedModification_restrictUpdate, bool());
    MOCK_CONST_METHOD0(vrte_deploymentType, flatbuffers::String*());
    MOCK_CONST_METHOD0(vrte_deploymentDetails, flatbuffers::String*());
    MOCK_CONST_METHOD0(mappedInstanceSpecifier, flatbuffers::String*());
    MOCK_CONST_METHOD0(associatedProvider, flatbuffers::String*());
    MOCK_CONST_METHOD0(
        keySlotContentAllowedUsage,
        const flatbuffers::Vector<flatbuffers::Offset<Mock_CryptoKeySlotContentAllowedUsage>>*());
    MOCK_CONST_METHOD0(rw_uid, uint32_t());
    MOCK_CONST_METHOD0(ro_uids, const flatbuffers::Vector<flatbuffers::Offset<Mock_RO_UID>>*());
};

class Mock_KeySlotISpecs
{
public:
    MOCK_CONST_METHOD0(instanceSpecifier, flatbuffers::String*());
    MOCK_CONST_METHOD0(keySlotARPath, flatbuffers::String*());
};

class Mock_CryptoCertificate
{
public:
    MOCK_CONST_METHOD0(ruleContextKey, flatbuffers::String*());
    MOCK_CONST_METHOD0(shortName, flatbuffers::String*());
    MOCK_CONST_METHOD0(vrte_deploymentType, flatbuffers::String*());
    MOCK_CONST_METHOD0(vrte_deploymentDetails, flatbuffers::String*());
    MOCK_CONST_METHOD0(vrte_CertSlotNum, uint32_t());
    MOCK_CONST_METHOD0(mappedInstanceSpecifier, flatbuffers::String*());
    MOCK_CONST_METHOD0(associatedProvider, flatbuffers::String*());
    MOCK_CONST_METHOD0(cryptoCertificateIsPrivate, bool());
    MOCK_CONST_METHOD0(cryptoCertificateHasWriteAccess, bool());
};

class Mock_Process
{
};

class Mock_CryptoKeySlotInterface
{
};

class Mock_CryptoKeySlotInterfaceAllowedUsage
{
};

class Mock_CryptoProviderInterface
{
};

class Mock_CryptoPortPrototype
{
};

class Mock_CryptoProviderRefs
{
};

class Mock_CryptoProvider
{
public:
    MOCK_CONST_METHOD0(shortName, flatbuffers::String*());
    MOCK_CONST_METHOD0(ruleContextKey, flatbuffers::String*());
};

class Mock_CryptoKeySlotRefs
{
};

class Mock_CryptoKeySlotToPortPrototypeMapping
{
};

class Mock_CryptoProviderToPortPrototypeMapping
{
public:
    MOCK_CONST_METHOD0(ruleContextKey, flatbuffers::String*());
    MOCK_CONST_METHOD0(providerShortName, flatbuffers::String*());
    MOCK_CONST_METHOD0(cryptoProvider, 
    const flatbuffers::Vector<flatbuffers::Offset<Mock_CryptoProvider>>*());
    MOCK_CONST_METHOD0(mappedInstanceSpecifier, flatbuffers::String*());
};

class Mock_CryptoProviderToPortPrototypeIref
{
};

class Mock_CRYPTOEcuCfg
{
public:

    MOCK_CONST_METHOD0(functionCluster, flatbuffers::String*());
    MOCK_CONST_METHOD0(versionMajor, int32_t());
    MOCK_CONST_METHOD0(versionMinor, int32_t());
    MOCK_CONST_METHOD0(
        CryptoModuleInstantiation,
        const flatbuffers::Vector<flatbuffers::Offset<Mock_CryptoModuleInstantiation>>*());

    MOCK_CONST_METHOD0(CryptoKeySlot,
                       const flatbuffers::Vector<flatbuffers::Offset<Mock_CryptoKeySlot>>*());
    MOCK_CONST_METHOD0(CryptoProvider,
                       const flatbuffers::Vector<flatbuffers::Offset<Mock_CryptoProvider>>*());
    MOCK_CONST_METHOD0(CryptoProviderToPortPrototypeMapping,
                       const flatbuffers::Vector<flatbuffers::Offset<Mock_CryptoProviderToPortPrototypeMapping>>*());
    MOCK_CONST_METHOD0(KeySlotISpecs,
                       const flatbuffers::Vector<flatbuffers::Offset<Mock_KeySlotISpecs>>*());
    MOCK_CONST_METHOD0(CryptoCertificate,
                       const flatbuffers::Vector<flatbuffers::Offset<Mock_CryptoCertificate>>*());
};

} // namespace testing
} // namespace CRYPTOFlatBuffer

#endif /* TESTS_VRTE_UT_DAEMON_MOCKS_MOCK_CRYPTO_FLATCFG_GENERATED */
