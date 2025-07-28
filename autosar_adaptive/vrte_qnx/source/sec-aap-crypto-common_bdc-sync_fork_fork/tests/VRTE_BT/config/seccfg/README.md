# seccfg

## scripts

Holds scripts to update the content of the KeySlots.

### `update.py`

This holds the code which updates all keyslots with the
required information(content props and key material).

### `create_keystore.py`

Uses `update.py` to update the contents of the keystore and leaves all other information as defined in the ARXMLs, except it adds mappings for uid=0(for pipeline tests) and
uid=1000(for local tests).

## bin

Holds the configuration dirs which will be used by the daemon.

## json

Holds the keystore from `bin` folder as JSON.

## How to update

Parse the ARXMLs:

```
/path/Osaka -venv tools/crypto-seccfg-gen/venv -x tools/crypto-seccfg-gen/scripts/parse.py -i tests/VRTE_BT/CryptoQtManifest/Manifest
```

Update the contents of the keystore:

First, activate the virtualenv:

```
source ./tools/crypto-seccfg-gen/venv/bin/activate
```

Then run:

```
rm -rf tests/VRTE_BT/config/seccfg/bin/*
python tools/crypto-seccfg-gen/scripts/edit.py -c out -w -o tests/VRTE_BT/config/seccfg/bin/ tests/VRTE_BT/config/seccfg/scripts/create_keystore.py
```
