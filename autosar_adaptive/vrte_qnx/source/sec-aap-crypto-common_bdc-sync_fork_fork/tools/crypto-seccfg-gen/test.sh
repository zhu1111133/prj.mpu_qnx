#!/bin/sh

set -ex

# parse ARXMLs
rm -rf out
~/w/osaka/Osakax64_23_3_0-1115/Osaka -noSplash -venv venv/ -i testdata/ -x scripts/parse.py

. ./venv/bin/activate

# run script which doesn't update
rm -rf out2
python scripts/edit.py -c out -w -o out2 examples/print_keyslots.py

# compare out and out2
diff -r out out2

# run script which updates a keyslot
rm -rf out2
python scripts/edit.py -c out -w -o out2 examples/update_keyslot.py

# compare out and out2
diff -r out out2 || true
