#ifndef TESTS_FLATC_STR_FLATCFG_GENERATED_H
#define TESTS_FLATC_STR_FLATCFG_GENERATED_H

#include "flatbuffers/flatbuffers.h"
#include "flatbuffers/vrte.h"

#include <gmock/gmock.h>

#include <memory>

namespace flatbuffers
{
namespace vrte
{

#define FLATBUFFERS_VRTE_STR 1

class STR : public FcBase<STR>
{
private:
    static constexpr std::int32_t
    _versionMajor() noexcept
    {
        return static_cast<int32_t>(6L);
    }

    static constexpr std::int32_t
    _versionMinor() noexcept
    {
        return static_cast<int32_t>(0L);
    }

    static constexpr const char*
    _name() noexcept
    {
        return "STR";
    }

    friend FcBase<STR>;
};

}  // namespace vrte
}  // namespace flatbuffers

namespace STRFlatBuffer
{

class STREcuCfg;
class Process;
class PersistencyKeyValueStorageInterface;
class PersistencyDataElement;
class PersistencyFileStorageInterface;
class PersistencyFileElement;
class PersistencyKeyValueStorage;
class PersistencyKeyValuePair;
class PersistencyRedundancyHandling;
class PersistencyKeyInitValueElement;
class PersistencyPortPrototypeToKeyValueStorageMapping;
class IREF4KeyValueStoragePortPrototype;
class IREF4KeyValueStoragePortPrototypeOWNERS;
class PersistencyFileStorage;
class PersistencyFile;
class PersistencyPortPrototypeToFileStorageMapping;
class IREF4FileStoragePortPrototype;
class IREF4FileStoragePortPrototypeOWNERS;
class PersistencyPortPrototype;
class PersistencyDataRequiredComSpec;
class PersistencyDataRequiredInitValueElement;
class ProcessToMachineMapping;

}  // namespace STRFlatBuffer

namespace STRFlatBuffer
{

enum class PersistencyRedundancyEnum : int8_t {
  Redundant = 0,
  None = 1,
  RedundantPerElement = 2,
  MIN = Redundant,
  MAX = RedundantPerElement
};

enum class PersistencyCollectionLevelUpdateStrategyEnum : int8_t {
  KeepExisting = 0,
  Delete = 1,
  MIN = KeepExisting,
  MAX = Delete
};

enum class PersistencyElementLevelUpdateStrategyEnum : int8_t {
  Overwrite = 0,
  KeepExisting = 1,
  Delete = 2,
  MIN = Overwrite,
  MAX = Delete
};

enum class PersistencyRedundancyHandlingScopeEnum : int8_t {
  PersistencyRedundancyHandlingScopeElement = 0,
  PersistencyRedundancyHandlingScopeStorage = 1,
  MIN = PersistencyRedundancyHandlingScopeElement,
  MAX = PersistencyRedundancyHandlingScopeStorage
};

}  // namespace STRFlatBuffer

namespace STRFlatBuffer
{

class STREcuCfg : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, functionCluster, (), (const));
    MOCK_METHOD(std::int32_t, versionMajor, (), (const));
    MOCK_METHOD(std::int32_t, versionMinor, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::Process>*, Process, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyKeyValueStorageInterface>*,
                PersistencyKeyValueStorageInterface,
                (),
                (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyFileStorageInterface>*,
                PersistencyFileStorageInterface,
                (),
                (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyKeyValueStorage>*, PersistencyKeyValueStorage, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping>*,
                PersistencyPortPrototypeToKeyValueStorageMapping,
                (),
                (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyFileStorage>*, PersistencyFileStorage, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyPortPrototypeToFileStorageMapping>*,
                PersistencyPortPrototypeToFileStorageMapping,
                (),
                (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyPortPrototype>*, PersistencyPortPrototype, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::ProcessToMachineMapping>*, ProcessToMachineMapping, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::IREF4KeyValueStoragePortPrototype>*,
                IREF4KeyValueStoragePortPrototype,
                (),
                (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::IREF4FileStoragePortPrototype>*,
                IREF4FileStoragePortPrototype,
                (),
                (const));
};

class Process : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
};

class PersistencyKeyValueStorageInterface : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(std::uint32_t, minimumSustainedSize, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyRedundancyEnum, redundancy, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum, updateStrategy, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyDataElement>*, dataElement, (), (const));
};

class PersistencyDataElement : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum, updateStrategy, (), (const));
    MOCK_METHOD(const String*, typeKind, (), (const));
    MOCK_METHOD(const String*, typeName, (), (const));
};

class PersistencyFileStorageInterface : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(std::uint32_t, minimumSustainedSize, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyRedundancyEnum, redundancy, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum, updateStrategy, (), (const));
    MOCK_METHOD(std::uint32_t, maxNumberOfFiles, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyFileElement>*, fileElement, (), (const));
};

class PersistencyFileElement : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(const String*, contentUri, (), (const));
    MOCK_METHOD(const String*, fileName, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum, updateStrategy, (), (const));
};

class PersistencyKeyValueStorage : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(std::uint64_t, maximumAllowedSize, (), (const));
    MOCK_METHOD(std::uint32_t, minimumSustainedSize, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum, updateStrategy, (), (const));
    MOCK_METHOD(const String*, uri, (), (const));
    MOCK_METHOD(std::uint32_t, vrte_kvsMemSize, (), (const));
    MOCK_METHOD(const String*, version, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyKeyValuePair>*, keyValuePair, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyRedundancyHandling>*, redundancyHandling, (), (const));
};

class PersistencyKeyValuePair : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum, updateStrategy, (), (const));
    MOCK_METHOD(const String*, initValue_typeName, (), (const));
    MOCK_METHOD(const String*, initValue_typeKind, (), (const));
    MOCK_METHOD(const String*, initValue_name, (), (const));
    MOCK_METHOD(const String*, initValue_kind, (), (const));
    MOCK_METHOD(const String*, initValue_numerical, (), (const));
    MOCK_METHOD(const String*, initValue_text, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyKeyInitValueElement>*, initValue_array, (), (const));
};

class PersistencyRedundancyHandling : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(std::int32_t, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, crc_algorithmFamily, (), (const));
    MOCK_METHOD(std::uint32_t, crc_length, (), (const));
    MOCK_METHOD(std::uint32_t, mn_m, (), (const));
    MOCK_METHOD(std::uint32_t, mn_n, (), (const));
    MOCK_METHOD(const String*, kind, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyRedundancyHandlingScopeEnum, scope, (), (const));
};

class PersistencyKeyInitValueElement : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(std::int32_t, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, value_name, (), (const));
    MOCK_METHOD(const String*, value_kind, (), (const));
    MOCK_METHOD(const String*, value_numerical, (), (const));
    MOCK_METHOD(const String*, value_text, (), (const));
};

class PersistencyPortPrototypeToKeyValueStorageMapping : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyKeyValueStorage*, keyValueStorage, (), (const));
    MOCK_METHOD(const STRFlatBuffer::Process*, process, (), (const));
    MOCK_METHOD(const STRFlatBuffer::IREF4KeyValueStoragePortPrototype*, iref, (), (const));
};

class IREF4KeyValueStoragePortPrototype : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, processShortName, (), (const));
    MOCK_METHOD(const String*, base, (), (const));
    MOCK_METHOD(const String*, interface_kind, (), (const));
    MOCK_METHOD(const String*, contextRootSwComponentPrototype, (), (const));
    MOCK_METHOD(const String*, port_shortName, (), (const));
    MOCK_METHOD(const String*, keyValueStorage_shortName, (), (const));
    MOCK_METHOD(const String*, keyValueStorage_uri, (), (const));
    MOCK_METHOD(const String*, port_kind, (), (const));
    MOCK_METHOD(const String*, interface_name, (), (const));
    MOCK_METHOD(const STRFlatBuffer::Process*, process, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyKeyValueStorageInterface*, providedInterface, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyKeyValueStorageInterface*, providedRequiredInterface, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyKeyValueStorageInterface*, requiredInterface, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyPortPrototype*, port, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyKeyValueStorageInterface*, interface, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::IREF4KeyValueStoragePortPrototypeOWNERS>*, OWNERS, (), (const));
};

class IREF4KeyValueStoragePortPrototypeOWNERS : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping*, irefOwner, (), (const));
};

class PersistencyFileStorage : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(std::uint64_t, maximumAllowedSize, (), (const));
    MOCK_METHOD(std::uint32_t, minimumSustainedSize, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum, updateStrategy, (), (const));
    MOCK_METHOD(const String*, uri, (), (const));
    MOCK_METHOD(const String*, version, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyFile>*, file, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyRedundancyHandling>*, redundancyHandling, (), (const));
};

class PersistencyFile : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(const String*, contentUri, (), (const));
    MOCK_METHOD(const String*, fileName, (), (const));
    MOCK_METHOD(STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum, updateStrategy, (), (const));
};

class PersistencyPortPrototypeToFileStorageMapping : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyFileStorage*, fileStorage, (), (const));
    MOCK_METHOD(const STRFlatBuffer::Process*, process, (), (const));
    MOCK_METHOD(const STRFlatBuffer::IREF4FileStoragePortPrototype*, iref, (), (const));
};

class IREF4FileStoragePortPrototype : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, processShortName, (), (const));
    MOCK_METHOD(const String*, base, (), (const));
    MOCK_METHOD(const String*, interface_kind, (), (const));
    MOCK_METHOD(const String*, contextRootSwComponentPrototype, (), (const));
    MOCK_METHOD(const String*, port_shortName, (), (const));
    MOCK_METHOD(const String*, fileStorage_shortName, (), (const));
    MOCK_METHOD(const String*, fileStorage_uri, (), (const));
    MOCK_METHOD(const STRFlatBuffer::Process*, process, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyFileStorageInterface*, providedInterface, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyFileStorageInterface*, providedRequiredInterface, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyFileStorageInterface*, requiredInterface, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::IREF4KeyValueStoragePortPrototypeOWNERS>*, OWNERS, (), (const));
};

class IREF4FileStoragePortPrototypeOWNERS : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyPortPrototypeToFileStorageMapping*, irefOwner, (), (const));
};

class PersistencyPortPrototype : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, kind, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(const String*, interface_name, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyKeyValueStorageInterface*, interface_keyValue, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyDataRequiredComSpec>*, requiredComSpec, (), (const));
};

class PersistencyDataRequiredComSpec : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(std::int32_t, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, initValue_name, (), (const));
    MOCK_METHOD(const String*, initValue_kind, (), (const));
    MOCK_METHOD(const String*, initValue_numerical, (), (const));
    MOCK_METHOD(const String*, initValue_text, (), (const));
    MOCK_METHOD(const STRFlatBuffer::PersistencyDataElement*, dataElement, (), (const));
    MOCK_METHOD(const OffsetVector<STRFlatBuffer::PersistencyDataRequiredInitValueElement>*, initValue_array, (), (const));
};

class PersistencyDataRequiredInitValueElement : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(std::int32_t, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, value_name, (), (const));
    MOCK_METHOD(const String*, value_kind, (), (const));
    MOCK_METHOD(const String*, value_numerical, (), (const));
    MOCK_METHOD(const String*, value_text, (), (const));
};

class ProcessToMachineMapping : public ::testing::internal::StrictMockImpl<STREcuCfg>
{
private:
    USING_FLATBUFFERS_TYPES;

public:
    MOCK_METHOD(const String*, ruleContextKey, (), (const));
    MOCK_METHOD(const String*, shortName, (), (const));
    MOCK_METHOD(const String*, persistencyCentralStorageURI, (), (const));
    MOCK_METHOD(const STRFlatBuffer::Process*, process, (), (const));
};

}  // namespace STRFlatBuffer

namespace STRFlatBuffer
{

class MockFreeFunctions
{
public:
    MOCK_METHOD(const STREcuCfg*, GetSTREcuCfg, (const void*), (const));
};

/// @warning: this MUST be inline and NOT static if we want to use it in an inline function below
inline std::unique_ptr<::testing::StrictMock<MockFreeFunctions>> mockFreeFunctionsPtr;

inline const STREcuCfg*
GetSTREcuCfg(const void* buf)
{
    return mockFreeFunctionsPtr->GetSTREcuCfg(buf);
}

}  // namespace STRFlatBuffer

#endif  // TESTS_FLATC_STR_FLATCFG_GENERATED_H
