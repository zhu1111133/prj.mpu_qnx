# Secure keystore

## flatbuffers

When flatbuffers schema is changed, the generated header and the tool need to be updated.

Then you need to commit the header and the compiled binary to the repository.

More details below.

### Generated header used by daemon

Flatbuffers schema header use by the daemon is generated automatically via cmake at build time.

So, no manual action needed.

### CLI tool

The CLI tool present at `/tools/bin/dn-keystore` needs to be re-compiled when the schema changes.

This can be done like this(you'll need to have `Go` installed, see `/tools/dn-keystore/README.md`):

```
cd tools/dn-keystore
make
```
