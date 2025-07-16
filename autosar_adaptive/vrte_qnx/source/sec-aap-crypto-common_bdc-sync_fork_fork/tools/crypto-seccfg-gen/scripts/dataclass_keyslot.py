import jsons
from dataclasses import dataclass, field
from typing import List

from seccfg_config_schema_generated import (
    KeySlotReadOnlyDataT,
    KeySlotReadWriteDataT,
    KeyType,
    KeySlotPrototypePropsT,
    KeySlotContentPropsT,
    KeyT,
    UuidT,
    KeySlotMappingT,
)

import util
import gen_algid


@dataclass
class KeySlotPrototypeProps(object):
    allocateShadowCopy: bool = False
    cryptoAlgId: str = ""
    cryptoObjectType: str = ""
    allowContentTypeChange: bool = False
    exportability: bool = False
    maxNumberOfAllowedUpdates: int = 0
    restrictUpdate: bool = False
    keySlotContentAllowedUsage: List[str] = field(default_factory=list)
    slotCapacity: int = 0
    slotType: str = ""

    def to_json(self):
        return jsons.dumps(self)

    def convert_from(self, other: KeySlotPrototypePropsT):
        self.allocateShadowCopy = other.allocateSpareSlot
        self.cryptoAlgId = util.algid_to_str(other.algId)
        self.cryptoObjectType = util.crypto_object_type_to_str(other.objectType)
        self.allowContentTypeChange = other.allowContentTypeChange
        self.exportability = other.exportAllowed
        self.maxNumberOfAllowedUpdates = other.maxUpdateAllowed
        self.restrictUpdate = other.maxUpdateAllowed >= 0
        self.slotCapacity = other.slotCapacity
        self.slotType = util.slot_type_to_str(other.slotType)
        self.keySlotContentAllowedUsage = util.allowed_usage_to_str(
            other.contentAllowedUsage
        )


@dataclass
class KeySlotContentProps(object):
    mGeneratorUid: str = ""
    mVersionStamp: int = 0
    mAlgId: str = ""
    mObjectSize: int = 0
    mContentAllowedUsage: List[str] = field(default_factory=list)
    mObjectType: str = ""

    def to_json(self):
        return jsons.dumps(self)

    def convert_from(self, other: KeySlotContentPropsT):
        generator_uid_ms = other.objectUid.generatorUid.qwordMs.to_bytes(
            8, byteorder="big"
        )
        generator_uid_ls = other.objectUid.generatorUid.qwordLs.to_bytes(
            8, byteorder="big"
        )

        self.mGeneratorUid = (generator_uid_ms + generator_uid_ls).hex()
        self.mVersionStamp = other.objectUid.versionStamp
        self.mAlgId = util.algid_to_str(other.algId)
        self.mObjectSize = other.objectSize
        self.mContentAllowedUsage = util.allowed_usage_to_str(other.contentAllowedUsage)
        self.mObjectType = util.crypto_object_type_to_str(other.objectType)

    def convert_to(self, other: KeySlotContentPropsT):
        generator_uid_bytes = bytes.fromhex(self.mGeneratorUid)

        generator_uid = UuidT()
        generator_uid.qwordMs = int.from_bytes(generator_uid_bytes[:8], byteorder="big")
        generator_uid.qwordLs = int.from_bytes(generator_uid_bytes[8:], byteorder="big")

        other.objectUid.generatorUid = generator_uid
        other.objectUid.versionStamp = self.mVersionStamp
        other.algId = util.algid_from_str(self.mAlgId)
        other.objectSize = self.mObjectSize
        other.contentAllowedUsage = util.allowed_usage_from_str(
            self.mContentAllowedUsage
        )
        other.objectType = util.crypto_object_type_from_str(self.mObjectType)


@dataclass
class KeySlotPayload(object):
    type: str = ""
    hsm: int = 0
    local: str = ""

    def to_json(self):
        return jsons.dumps(self)

    def convert_from(self, other: KeyT):
        self.type = util.key_type_to_str(other.type)
        if other.type == KeyType.LOCAL:
            self.local = bytes(other.local).hex()
        else:
            self.hsm = other.hsm

    def convert_to(self, other: KeyT):
        other.type = util.key_type_from_str(self.type)
        if other.type == KeyType.LOCAL:
            other.local = bytes.fromhex(self.local)
        else:
            other.hsm = self.hsm


@dataclass
class KeySlotMapping(object):
    uid: int = 0
    instance_specifier: str = ""

    def to_json(self):
        return jsons.dumps(self)

    def convert_from(self, other: KeySlotMappingT):
        self.uid = other.uid
        self.instance_specifier = other.instanceSpecifier.decode()

    def convert_to(self, other: KeySlotMappingT):
        other.uid = self.uid
        other.instanceSpecifier = self.instance_specifier


@dataclass
class KeySlot(object):
    path: str = ""
    ar_version: int = 0
    crypto_provider: str = ""
    prototype_props: KeySlotPrototypeProps = None
    mappings: List[KeySlotMapping] = field(default_factory=list)

    update_counter: int = 0
    content_props: KeySlotContentProps = None
    payload: KeySlotPayload = None

    def to_json(self):
        return jsons.dumps(self)

    def convert_from(
        self, other_ro: KeySlotReadOnlyDataT, other_rw: KeySlotReadWriteDataT
    ):
        self.path = other_ro.path.decode()
        self.ar_version = other_ro.arVersion
        self.crypto_provider = other_ro.cryptoProvider.decode()

        self.prototype_props = KeySlotPrototypeProps()
        self.prototype_props.convert_from(other_ro.prototypeProps)

        for mapping in other_ro.mappings:
            newMapping = KeySlotMapping()
            newMapping.convert_from(mapping)
            self.mappings.append(newMapping)

        self.update_counter = other_rw.updateCounter

        self.content_props = KeySlotContentProps()
        self.content_props.convert_from(other_rw.contentProps)

        self.payload = KeySlotPayload()
        self.payload.convert_from(other_rw.payload)

    def convert_to(
        self, other_ro: KeySlotReadOnlyDataT, other_rw: KeySlotReadWriteDataT
    ):
        self.__validate_generator_uid()
        self.__validate_algid()
        self.__validate_object_type()
        self.__validate_object_size()
        self.__validate_key()

        other_ro.mappings = []
        for mapping in self.mappings:
            newMapping = KeySlotMappingT()
            mapping.convert_to(newMapping)
            other_ro.mappings.append(newMapping)

        self.content_props.convert_to(other_rw.contentProps)
        self.payload.convert_to(other_rw.payload)

    def __validate_generator_uid(self):
        generator_uid = bytes.fromhex(self.content_props.mGeneratorUid)
        generator_uid_len = len(generator_uid)
        if generator_uid_len != 16:
            raise ValueError(
                f"{self.instance_specifier}: content_props.mGeneratorUid({generator_uid_len}): invalid length, must be 16 bytes"
            )

    def __validate_object_type(self):
        try:
            _ = util.crypto_object_type_from_str(self.content_props.mObjectType)
        except ValueError:
            raise ValueError(
                f"{self.instance_specifier}: content_props.mObjectType({self.content_props.mObjectType}): invalid value, must be one of {[k for k in util.crypto_object_type_mapping.keys()]}"
            )
        if (
            self.content_props.mObjectType != "UNDEFINED"
            and self.prototype_props.cryptoObjectType != "UNDEFINED"
            and self.content_props.mObjectType != self.prototype_props.cryptoObjectType
        ):
            raise ValueError(
                f"{self.instance_specifier}: content_props.mObjectType({self.content_props.mObjectType}): the value is restricted to {self.prototype_props.cryptoObjectType}"
            )

    def __validate_algid(self):
        try:
            _ = util.algid_from_str(self.content_props.mAlgId)
        except ValueError:
            raise ValueError(
                f"{self.instance_specifier}: content_props.mAlgId({self.content_props.mAlgId}): invalid value, must be one of {[e['name'] for e in gen_algid.algid_for_keys]}"
            )
        if (
            self.content_props.mAlgId != "UNDEFINED"
            and self.prototype_props.cryptoAlgId != "UNDEFINED"
            and self.content_props.mAlgId != self.prototype_props.cryptoAlgId
        ):
            raise ValueError(
                f"{self.instance_specifier}: content_props.mAlgId({self.content_props.mAlgId}): the value is restricted to {self.prototype_props.cryptoAlgId}"
            )

    def __validate_object_size(self):
        if (
            self.prototype_props.slotCapacity != 0
            and self.content_props.mObjectSize > self.prototype_props.slotCapacity
        ):
            raise ValueError(
                f"{self.instance_specifier}: content_props.mObjectSize({self.content_props.mObjectSize}): cannot be greater than {self.prototype_props.slotCapacity}"
            )

    def __validate_key(self):
        key = bytes.fromhex(self.payload.local)
        key_len = len(key)
        if (
            self.prototype_props.slotCapacity != 0
            and key_len > self.prototype_props.slotCapacity
        ):
            raise ValueError(
                f"{self.instance_specifier}: payload.local({key_len}): invalid length, cannot be greater than {self.prototype_props.slotCapacity}"
            )
