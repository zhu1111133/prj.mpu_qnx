from autosar40.adaptiveplatform.platformmoduledeployment.cryptodeployment import (
    CryptoProviderToPortPrototypeMapping,
    CryptoKeySlotToPortPrototypeMapping,
    ComSecOcToCryptoKeySlotMapping,
    CryptoModuleInstantiation,
)

from seccfg_config_schema_generated import (
    CryptoProviderMappingsT,
    CryptoProviderMappingT,
    KeyType,
    KeyT,
    KeySlotReadOnlyDataT,
    KeySlotReadWriteDataT,
    KeySlotPrototypePropsT,
    CryptoObjectUidT,
    UuidT,
    KeySlotContentPropsT,
    CryptoObjectType,
    KeySlotMappingT,
)

import os
import hashlib

import gen_algid
import gen_crypto_providers
import keystore
import crypto_provider
import util


# GLOBALS

out_dir = "out"


def get_instance_specifier_from_mapping(m) -> str:
    process = m.getProcess().getShortName()
    exe = m.getPortPrototype().getBase().getShortName()

    root_swc = m.getPortPrototype().getContextRootSwComponentPrototype().getShortName()

    port = m.getPortPrototype().getTargetPortPrototype().getShortName()

    ispec = f"{process}/{exe}/{root_swc}/{port}"

    return ispec


def generate_crypto_provider_mappings():
    mappings = CryptoProviderMappingsT()
    mappings.mappings = []

    for m in osaka.getAllOfType(CryptoProviderToPortPrototypeMapping):
        provider = m.getCryptoProvider().getShortName()
        ispec = get_instance_specifier_from_mapping(m)

        i = find_provider(mappings.mappings, provider)
        if i is None:
            entry = CryptoProviderMappingT()
            entry.name = provider
            entry.instanceSpecifiers = []
            entry.instanceSpecifiers.append(ispec)
            mappings.mappings.append(entry)
        else:
            mappings.mappings[i].instanceSpecifiers.append(ispec)

        osaka.info("provider mapping: %s -> %s" % (ispec, provider))

    crypto_provider.encode(out_dir, mappings)


def find_provider(providers, name):
    for i in range(len(providers)):
        if providers[i].name == name:
            return i
    return None


def update_keyslot(kstore, ks, mapping):
    ks_path = osaka.arPath(ks)

    # check if ks was already parsed
    ks_index = find_keyslot(kstore.keyslots_ro, ks_path)

    ks_ro = None

    if ks_index is None:
        crypto_provider_name = str(ks.getCryptoProvider().getShortName())
        if not is_crypto_provider_configured(crypto_provider_name):
            osaka.warn(
                f"CryptoProvider with SHORT-NAME '{crypto_provider_name}' is not configured and is ignored"
            )
            return

        allowed_modification = ks.getKeySlotAllowedModification()

        content_allowed_usage = []
        for v in ks.getKeySlotContentAllowedUsages():
            content_allowed_usage.append(str(v.getAllowedKeyslotUsage()))

        osaka.info(
            "keyslot: path=%s, provider=%s, allocShadowCopy=%s, algId=%s, objType=%s, allowContentChange=%s, exportable=%s, maxNumUpdates=%s, restrictUpdate=%s, allowedUsage=%s, capacity=%s, type=%s"
            % (
                ks_path,
                crypto_provider_name,
                ks.getAllocateShadowCopy(),
                ks.getCryptoAlgId(),
                ks.getCryptoObjectType(),
                allowed_modification.getAllowContentTypeChange(),
                allowed_modification.getExportability(),
                allowed_modification.getMaxNumberOfAllowedUpdates(),
                allowed_modification.getRestrictUpdate(),
                ";".join(content_allowed_usage),
                ks.getSlotCapacity(),
                ks.getSlotType(),
            )
        )

        algid = int(ks.getCryptoAlgId())
        validate_algid(algid)

        p_props = KeySlotPrototypePropsT()
        p_props.slotType = int(util.slot_type_from_str(str(ks.getSlotType())))
        p_props.algId = algid
        p_props.slotCapacity = int(ks.getSlotCapacity())
        p_props.objectType = int(
            util.crypto_object_type_from_str(str(ks.getCryptoObjectType()))
        )
        p_props.allocateSpareSlot = bool(ks.getAllocateShadowCopy())
        p_props.allowContentTypeChange = bool(
            allowed_modification.getAllowContentTypeChange()
        )
        p_props.exportAllowed = bool(allowed_modification.getExportability())
        p_props.contentAllowedUsage = int(
            util.allowed_usage_from_str(content_allowed_usage)
        )

        if allowed_modification.getRestrictUpdate():
            p_props.maxUpdateAllowed = int(
                allowed_modification.getMaxNumberOfAllowedUpdates()
            )
        else:
            p_props.maxUpdateAllowed = -1

        validate_prototype_props(p_props)

        couid = CryptoObjectUidT()
        couid.generatorUid = UuidT()

        c_props = KeySlotContentPropsT()
        c_props.objectUid = couid

        payload = KeyT()
        payload.type = KeyType.LOCAL
        payload.local = bytearray()

        ks_ro = KeySlotReadOnlyDataT()
        ks_ro.path = ks_path
        ks_ro.cryptoProvider = crypto_provider_name
        ks_ro.prototypeProps = p_props
        ks_ro.mappings = []

        ks_rw = KeySlotReadWriteDataT()
        ks_rw.contentProps = c_props
        ks_rw.payload = payload

        # add KeySlot to keystore
        kstore.keyslots_ro.append(ks_ro)
        kstore.keyslots_rw.append(ks_rw)

        # KSID
        ks_id = hashlib.sha256(ks_ro.path.encode()).hexdigest()

        kstore.header2.keyslots.append(ks_id)
    else:
        ks_ro = kstore.keyslots_ro[ks_index]

    ks_ro.mappings.append(mapping)

    osaka.info(
        "keyslot mapping: %s <- (%d, %s)"
        % (ks_path, mapping.uid, mapping.instanceSpecifier)
    )


def generate_keystore(h2_provider: str, h2_key: bytes, h2_nonce: bytes):
    crypto_module_instantiations = osaka.getAllOfType(CryptoModuleInstantiation)
    if len(crypto_module_instantiations) > 1:
        osaka.error(
            "unexpected number of CRYPTO-MODULE-INSTANTIATION: %d"
            % (len(crypto_module_instantiations))
        )

    crypto_module_instantiation = crypto_module_instantiations[0]

    osaka.info(
        "using the following CRYPTO-MODULE-INSTANTIATION: %s"
        % (crypto_module_instantiation.getShortName())
    )

    # com_process = osaka.editAdminData(crypto_module_instantiation).goTo(
    #     False, "CryptoUsers-Stack/COM"
    # )
    # com_uid = osaka.editAdminData(com_process).sdValueAt("VRTE/uid")

    # TODO: should be retrived by the code above
    com_uid = 0

    kstore = keystore.KeyStore()

    # parse COM-SEC-OC-TO-CRYPTO-KEY-SLOT-MAPPINGs
    for m in osaka.getAllOfType(ComSecOcToCryptoKeySlotMapping):
        ks = m.getCryptoKeySlot()

        ispec = osaka.arPath(m)[1:]

        mapping = KeySlotMappingT()
        mapping.uid = int(com_uid)
        mapping.instanceSpecifier = str(ispec)

        update_keyslot(kstore, ks, mapping)

    # parse CRYPTO-KEY-SLOT-TO-PORT-PROTOTYPE-MAPPING
    for m in osaka.getAllOfType(CryptoKeySlotToPortPrototypeMapping):
        ks = m.getKeySlot()

        uid = osaka.editAdminData(m.getProcess()).sdValueAt("VRTE/uid")
        ispec = get_instance_specifier_from_mapping(m)

        mapping = KeySlotMappingT()
        mapping.uid = int(uid)
        mapping.instanceSpecifier = str(ispec)

        update_keyslot(kstore, ks, mapping)

    # update header2
    kstore.header2.cryptoProvider = h2_provider
    assert kstore.header2.cryptoProvider is not None, "unknown provider for header2"
    kstore.header2.nonce = h2_nonce
    kstore.header2.key = KeyT()
    kstore.header2.key.type = KeyType.LOCAL
    kstore.header2.key.local = h2_key

    kstore.encode(out_dir)


def find_keyslot(keyslots, path):
    for i in range(len(keyslots)):
        if keyslots[i].path == path:
            return i
    return None


def validate_algid(algid: int):
    if algid == 0:
        return
    for entry in gen_algid.algid_for_keys:
        if entry["value"] == algid:
            return
    raise RuntimeError(
        f"unexpected value {algid} for CryptoAlgId, must be one of: {gen_algid.algid_for_keys}"
    )


def is_crypto_provider_configured(name: str) -> bool:
    for entry in gen_crypto_providers.crypto_providers:
        if entry["name"] == name:
            return True
    return False


# based on TPS_Manifest
def validate_prototype_props(v: KeySlotPrototypePropsT):
    if v.objectType == CryptoObjectType.kUndefined:
        if v.slotCapacity <= 0:
            raise RuntimeError(
                "cannot have cryptoObjectType=UNDEFINED and slotCapacity <= 0"
            )
        if not v.allowContentTypeChange:
            raise RuntimeError(
                "cannot have cryptoObjectType=UNDEFINED and keySlotAllowedModification.allowContentTypeChange=False"
            )
    if v.maxUpdateAllowed < -1:
        raise RuntimeError(
            "cannot have keySlotAllowedModification.maxNumberOfAllowedUpdates < -1"
        )


def main():
    os.makedirs(out_dir, exist_ok=True)

    # by default use hardcoded header2
    h2_provider = "WOLFCRYPT_PROVIDER"
    h2_key = bytes.fromhex("36b11cf744cd8be45a1daea1b0e91195")
    h2_nonce = bytes.fromhex("cf202734a19386cbfed8285d")

    if osaka.parameterExists("key"):
        h2_key = osaka.paramValue("key")
    if osaka.parameterExists("nonce"):
        h2_nonce = osaka.paramValue("nonce")

    generate_crypto_provider_mappings()
    generate_keystore(h2_provider, h2_key, h2_nonce)


main()
