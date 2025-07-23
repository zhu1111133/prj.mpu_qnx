def run(crypto_providers, keyslots):
    ks = keyslots["/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER/RP_empty_keyslot"]

    ks.payload.type = "LOCAL"
    ks.payload.local = "00112233445566778899aabbccddeeff"

    ks.content_props.mAlgId = "AES-128"
    ks.content_props.mObjectSize = 16
    ks.content_props.mObjectType = "SYMMETRIC-KEY"
    ks.content_props.mContentAllowedUsage= [
        "ALLOW-DATA-ENCRYPTION",
        "ALLOW-DATA-DECRYPTION",
    ]

    print(ks.to_json())
