# importfmt

## Install

### Precompiled binary

See `bin/` folder.

### Build from source

- install go

Follow instructions from [here](https://go.dev/doc/install)

- install the tool

`make install`

## Usage

- dump schema to use it later on when writing the input file for encode

`importfmt schema`

- generate input file with default values

`importfmt defaults > input.json`

- edit the input file and add wanted values according to the schema

- encode input file then wrap its output

`importfmt encode input.json | importfmt wrap > wrapped`

- now you can unwrap the result, decode it and it should be the same as `input.json`

`cat wrapped | importfmt unwrap | importfmt decode > input2.json`
