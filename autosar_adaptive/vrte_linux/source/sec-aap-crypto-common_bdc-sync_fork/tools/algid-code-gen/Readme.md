# algid-code-gen

Generate AlgId C++ code.

## Usage

```
./algid-code-gen -i AlgorithmsIDs.json -t templates -o out
```

This takes the JSON definition of the AlgIDs, parses it,
does some minor processing to it(like converting alg names) then
passes it to the template files and then writes the resulting
C++ files to the output directory.
