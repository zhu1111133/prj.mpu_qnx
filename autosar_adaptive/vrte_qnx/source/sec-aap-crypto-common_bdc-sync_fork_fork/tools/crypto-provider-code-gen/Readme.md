# crypto-provider-code-gen

Generate CryptoProviders C++ code.

## Usage

```
./crypto-provider-code-gen -i CryptoProviders.json -t templates -o out
```

This takes the JSON definition of the CryptoProviders, parses it,
does some minor processing to it then
passes it to the template files and then writes the resulting
C++ files to the output directory.
