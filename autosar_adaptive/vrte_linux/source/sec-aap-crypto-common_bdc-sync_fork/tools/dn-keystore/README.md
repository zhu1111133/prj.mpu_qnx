# dn-keystore

CLI tool for handling DN keystore.

## Schema changes

When flatbuffers schema(see `source/crypto_daemon_common/svc/config/seccfg/seccfg_config_schema.fbs`)
is updated, the tool needs to be recompiled with this command:

`make generate build`

## Build

- install go

    Follow instructions from [here](https://go.dev/doc/install)

- install the tool

    `go install`

- or compile it and use it from `/tools/bin/`

    `make`

## Usage

### Creating the JSON file

Before generating the keystore, a JSON file which specifies the keystore contents has to be written.

There are some commands that help with this task.

The first one is the `defaults` command.
This will output the default structure of the JSON file.

``` shell
dn-keystore defaults
```

The second command is the `schema` command.
This will output the `flatbuffers` schema.

``` shell
dn-keystore schema
```

Now, based on the schema you can fill in all the fields or add new fields(e.g. new keyslot) in the JSON file.

#### Notes

##### Fields with byte vector type must be base64 encoded in the JSON file

One important note is that the value for the fields that have the type `[ubyte]` in the schema
must have their value in base64 encoding in the JSON file.

Example:

Let's say we have a field with the hex value `00112233445566`.

The corresponding base64 encoding for that value is `ABEiM0RVZg==` and this must be used in the JSON file.

On Linux, this kind of transformations can be done with the `xxd` and `base64` tools.

See the `tools/hexToBase64.sh` and `tools/hexFromBase64.sh` scripts.

### Create keystore

``` shell
dn-keystore encode keystore.json
```

### Decode keystore to JSON

``` shell
dn-keystore decode -o keystore.json keystore
```

### Update/Edit the keystore

First edit the JSON file and then run the `encode` command.
