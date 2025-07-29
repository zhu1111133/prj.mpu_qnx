# crypto_api

## Supported alogorithms

A list of supported AlgIDs is found in `./config/AlgorithmIDs.json`

This list is the source of truth when it comes to AlgIDs.

The code is generated from it when cmake is run by `tools/algid-code-gen` tool.

`importfmt` tool must be recompiled if KeyAlgId enum is modified
(see `tools/importfmt/Readme.md` for instructions) .
