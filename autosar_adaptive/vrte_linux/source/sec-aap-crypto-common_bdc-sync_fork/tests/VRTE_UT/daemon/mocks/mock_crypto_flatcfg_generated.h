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
    MOCK_CONST_METHOD0(vrte_keySlotNum, uint32_t());
    MOCK_CONST_METHOD0(mappedInstanceSpecifier, flatbuffers::String*());
    MOCK_CONST_METHOD0(associatedProvider, flatbuffers::String*());
    MOCK_CONST_METHOD0(
        keySlotContentAllowedUsage,
        const flatbuffers::Vector<flatbuffers::Offset<Mock_CryptoKeySlotContentAllowedUsage>>*());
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
};

class Mock_CryptoKeySlotRefs
{
};

class Mock_CryptoKeySlotToPortPrototypeMapping
{
};

class Mock_CryptoProviderToPortPrototypeMapping
{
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
};

} // namespace testing
} // namespace CRYPTOFlatBuffer

#endif /* TESTS_VRTE_UT_DAEMON_MOCKS_MOCK_CRYPTO_FLATCFG_GENERATED */
