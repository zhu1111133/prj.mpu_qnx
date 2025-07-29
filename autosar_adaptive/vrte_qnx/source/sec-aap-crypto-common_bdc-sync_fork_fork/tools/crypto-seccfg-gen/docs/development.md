# Development

Tested with Osaka version 23.3.0-1115 on Ubuntu 20.04.

NOTE: Osaka version 23.3.0-1115 doesn't work properly on Ubuntu 22.04

## Edit the project

To edit this project, open Osaka then go to `File->New->Osaka project` and choose this folder.

## Apply code style

```
./../../tools/python_style_checker.sh your_file.py
```

Note: ignore warnings about osaka not found

## Generate files

Run:

```
make generate
```

This is needed when the flatbuffers schema is changed or the AlgId or CryptoProvider JSON files are changed.

If `git status` reports any files changed after that command, commit those files.


## Test

This should be enough most of the time:

```
./test.sh
```

### Parse ARXMLS

```
~/osaka/Osaka -noSplash -venv venv -i testdata -x scripts/parse.py
```

### Edit/print content

Use the same virtual environment created by Osaka(or create one yourself: `python3 -m venv venv`) to run the script:

```
source ./venv/bin/activate
```

```
python scripts/edit.py -c out -w -o out.new my_script.py
```

Run `python scripts/edit.py -h` to see more options.

## Misc

### Updating flatbuffers version

Update the version in `venv/requirements.txt`.

Also, the version variable must be updated in the `Makefile`, `flatc` binary removed if it exists and `make generate` needs to be run.
