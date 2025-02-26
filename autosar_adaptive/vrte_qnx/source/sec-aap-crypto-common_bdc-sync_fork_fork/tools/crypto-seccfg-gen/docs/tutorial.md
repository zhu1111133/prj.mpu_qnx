# Tutorial

## Prerequisites

- OS: Ubuntu 20.04; Windows - not tested(may or may not work)
- Osaka installed and working(license setup etc.)
- valid ARXML configuration for FC Crypto is available
- you have this repository cloned

## Parse ARXMLs and generate Crypto configuration

Go to the `tools/crypto-seccfg-gen`:

```
cd tools/crypto-seccfg-gen
```

Run the script(assuming your ARXMLs are in directory named `arxmls`):

```
/path/to/Osaka -venv venv -i arxmls -x scripts/parse.py
```

This will generate a directory named `out` which contains the configuration files.

## Update KeySlot contents

The keystore generated above contains only the "static" properties of each KeySlot(
e.g. `KeySlotPrototypeProps`, `uid`, `InstanceSpecifier` etc.)

To fill in the other needed information you need to write a script which contains a function like this one:

```python
def run(crypto_providers, keyslots):
    pass
```

`crypto_providers` is a dictionary which maps CryptoProvider names(i.e. their `SHORT-NAME` as defined in ARXML)
to an objects of [this type](./../scripts/dataclass_crypto_provider.py).

`keyslots` is a dictionary which maps KeySlot InstanceSpecifiers
to an objects of [this type](./../scripts/dataclass_keyslot.py).

In that function you can write the code to update whatever you need to update.

For example, to update a specific KeySlot write the code below and save it to a file(e.g. `myscript.py`):

```python
def run(crypto_providers, keyslots):
    ks = keyslots["instance/specifier/of/the/keyslot"]
    ks.content_props.mAlgId = "AES-128"
    ks.content_props.mObjectType = "SYMMETRIC-KEY"
    ks.payload.local = "00112233445566778899aabbccddeeff"
```

Then run that script like this:

```
python scripts/edit.py -c=out -o out2 -w myscript.py
```

Where:

- `-c=out` is the initial configuration directory, like the one generated above
- `-o=out2` is the path where to write the new configuration directory
- `-w` tells the script to save the modified configuration to the directory specified by `-o`

If `-w` is not specified the script will not write anything to disk.

The script can contain code which only extracts data from the configuration.

For example, this script will print all keyslots which have the
attribute `prototype_props.slotCapacity` > 100 as JSON:

```python
def run(crypto_providers, keyslots):
    for ks in keyslots.values():
        if ks.prototype_props.slotCapacity > 100:
            print(ks.to_json())
```

More examples can be found [here](./../examples)
