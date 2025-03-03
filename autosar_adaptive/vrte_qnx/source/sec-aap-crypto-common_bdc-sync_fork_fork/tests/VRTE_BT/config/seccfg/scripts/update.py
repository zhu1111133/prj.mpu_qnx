generator_uid = "8392257a1a8445018b988b4c8e1d1bd3"
version_stamp = 0


def update(ks, key, alg_id, obj_size, obj_type, allowed_usage):
    global generator_uid
    global version_stamp

    ks.payload.type = "LOCAL"
    ks.payload.local = key
    ks.content_props.mAlgId = alg_id
    ks.content_props.mObjectSize = obj_size
    ks.content_props.mObjectType = obj_type
    ks.content_props.mContentAllowedUsage = allowed_usage
    ks.content_props.mGeneratorUid = generator_uid
    ks.content_props.mVersionStamp = version_stamp
    version_stamp += 1


def update_all(keyslots):
    update(
        ks=keyslots[
            "/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER/master_symmetric_key"
        ],
        key="000102030405060708090a0b0c0d0e0f",
        alg_id="AES-128",
        obj_type="SYMMETRIC-KEY",
        obj_size=16,
        allowed_usage=[
            "ALLOW-DATA-ENCRYPTION",
            "ALLOW-DATA-DECRYPTION",
            "ALLOW-KEY-EXPORTING",
            "ALLOW-KEY-IMPORTING",
            "ALLOW-EXPORT",
        ],
    )

    update(
        ks=keyslots[
            "/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER/private_key"
        ],
        alg_id="RSA-2048",
        obj_type="PRIVATE-KEY",
        obj_size=1192,
        key="308204a40201000282010100afc9331970a30c88e4d53af8d4093b005ed73c531731d5d007860f5af7fd0d81d681629e60775f0d4133e950da112b7d4ae6256e2dffcefba817ea647e51d70da210769e5606d80245348f0970eed67fac27b903452e056044d074d03514d5d85beb598348bcf01b65c21ca1319b273c29af93d8c146f0786d5ca363c34a14ab0303fb74bd84e3c9b560e8f7d57e58406347f9662b674a234e22cafb3ba465ce240b00b180acfd9a18f0f3af408bff9a6c8cf5a5858c18731ece612efbb73ec3c8da916d7f68d16c85def455b015f3c75da9679ef74b280e6d96b313875dec4119e4975f40e266c63b7a67937b5113288582b251e63e27df4d5ab7598e303497020301000102820100035e297410859595183d4263946f973c97c7c57bb3a675f9d2be472dd5cb4559c7104dee307559054063bf6b64bbc1e1250a9c8dc5d7d6d159144c381fdea25488ef8a363f2d4996f7f20fd6b0779c8ed66f8797800c34789018f31d9546c3b6e10f280ead0ce1a1918b861ce54ace7c6dcb3a28b6f4d960fbadcd7b929f75eb7a4e1bd9b8bc49995e66b9466b2dd8e19704e870dda29f223d06d4a4860a4f5ce4891ae0f71abe995139d8149782144ba8b22fb4e743e664baa696d0ece3e6f6cb7d917b14a9bc69dedadb6ad2009227fc64bbb0be59b4e1eb02810968fc5a05968907a981284a4f22cb1f35a544c28509ffd0cde82c3ec06ea35f751890ffc102818100dc5350b748c8e4ccb2ab88fe8630354e1d3004e2d8093a96da17f26606a82f2aaa6e5482636c15138382b7715ff13f4728bcc05dff027f9c4f159db825a672e1dd3ef35c2ea1bfc4f3c911feb44e97b17cb299b417e59234e6da6fd56c03980da53ffa90f3a75dfcd8b94175579b173eb0785927f4925aac5ea9c3603928e74702818100cc3fae9b92a9bdbbaf6c1f8eb4f31bf744d9ad09242b95b19c07e55b003666eb19c928609f10eedfd717081ef871d9d2dbdcd93a08b2b047b6fc90054a5b5df7c40fb7615f743c0fc89428227fc6d68c6dbe6ed993220d28bce2183302c59ccc0327f4f06335ec70eb3970fdd3f307b2c230ada1240a760ac4cfd7bdf49c90310281803e3c0a80bb3e83e28e5585ccdf7a9e94020a9e56b54f660d566d8d3ae4867d4c3ff80a470a6e6d45a5d036a0ffc8d566f44adccbb04cb45f22b7a8656bbd2896443893e56606aa74a7a8143d2e1145280d6125a989567f8611ef81c7774b4c980e2594517d81b93ac2bd119063be9b4249f6b4b8648d32af9dcdb63267f2f5e102818100a44b717bc8fceb170723f53a88c9a9ac3c60d0b4b2b8b0801edfa7198d51357655d69eb9221aafdbb49bdd377467b86cc9d89b8ff8212c75737733ae5dc2a312c34e5517697e093635052047a7fadce836fae115f92981e64c119e9fa1d22daf59b6916bb09256affa36c9721444c0e3851b3cff8b0b332ab467efc5e7f6ec7102818100b6eb827a8640a03c44c4ee29db05770529fa237912b01ea9979b17ecba60fefdb8a94839841959080f6ea48dbd8776522a1bbe79647bbfd0ee2f8966aa30a23d354ce0f302c39baa0d3e01b3bea715053bfe6850a43d2281c54da67228e4dd53775c8b4ff0aef01c29564bb2252a4cd85b3800f4d2c4febd60781dca820b5b06",
        allowed_usage=[
            "ALLOW-DATA-ENCRYPTION",
            "ALLOW-DATA-DECRYPTION",
            "ALLOW-KEY-IMPORTING",
        ],
    )

    update(
        ks=keyslots[
            "/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER/public_key"
        ],
        alg_id="RSA-2048",
        obj_type="PUBLIC-KEY",
        obj_size=294,
        key="30820122300d06092a864886f70d01010105000382010f003082010a0282010100afc9331970a30c88e4d53af8d4093b005ed73c531731d5d007860f5af7fd0d81d681629e60775f0d4133e950da112b7d4ae6256e2dffcefba817ea647e51d70da210769e5606d80245348f0970eed67fac27b903452e056044d074d03514d5d85beb598348bcf01b65c21ca1319b273c29af93d8c146f0786d5ca363c34a14ab0303fb74bd84e3c9b560e8f7d57e58406347f9662b674a234e22cafb3ba465ce240b00b180acfd9a18f0f3af408bff9a6c8cf5a5858c18731ece612efbb73ec3c8da916d7f68d16c85def455b015f3c75da9679ef74b280e6d96b313875dec4119e4975f40e266c63b7a67937b5113288582b251e63e27df4d5ab7598e3034970203010001",
        allowed_usage=[
            "ALLOW-KDF-MATERIAL",
            "ALLOW-KEY-EXPORTING",
            "ALLOW-KEY-IMPORTING",
        ],
    )

    update(
        ks=keyslots[
            "/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER/ecb_symmetric_key"
        ],
        alg_id="AES-128",
        obj_type="SYMMETRIC-KEY",
        obj_size=16,
        key="2b7e151628aed2a6abf7158809cf4f3c",
        allowed_usage=[
            "ALLOW-DATA-ENCRYPTION",
            "ALLOW-DATA-DECRYPTION",
        ],
    )

    update(
        ks=keyslots[
            "/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER/wrap_symmetric_key"
        ],
        alg_id="AES-128",
        obj_type="SYMMETRIC-KEY",
        obj_size=16,
        key="00112233445566778899aabbccddeeff",
        allowed_usage=[
            "ALLOW-KEY-EXPORTING",
        ],
    )

    update(
        ks=keyslots[
            "/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER/key_from_trusted"
        ],
        alg_id="AES-128",
        obj_type="SYMMETRIC-KEY",
        obj_size=16,
        key="00112233445566778899aabbccddeeff",
        allowed_usage=[
            "ALLOW-KEY-IMPORTING",
        ],
    )

    update(
        ks=keyslots[
            "/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER/pbkdf2_password"
        ],
        alg_id="AES-128",
        obj_type="SYMMETRIC-KEY",
        obj_size=8,
        key="70617373776f7264",
        allowed_usage=[
            "ALLOW-DATA-ENCRYPTION",
            "ALLOW-KDF-MATERIAL",
            "ALLOW-KEY-IMPORTING",
            "ALLOW-DERIVED-DATA-ENCRYPTION",
        ],
    )

    update(
        ks=keyslots[
            "/RB/VRTE/Machines/FlexibleSafety/CryptoModuleInstantiation_PrpClass1/WOLFCRYPT_PROVIDER/SHE_Master"
        ],
        alg_id="AES-128",
        obj_type="SYMMETRIC-KEY",
        obj_size=16,
        key="000102030405060708090a0b0c0d0e0f",
        allowed_usage=[
            "ALLOW-KEY-IMPORTING",
        ],
    )
