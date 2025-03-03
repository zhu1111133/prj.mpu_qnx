# Heap Tests

Tests meant for measuring heap allocations for specific usecases.
The tests should avoid allocating on heap to not polute the report.

## How to collect all allocations

Run the tests with valgrind's DHAT:

```
valgrind --tool=dhat --dhat-out-file=dhat.out ./your/test/exe
```

Then parse that report with the `dhat.py` script:

```
./dhat.py dhat.out
```

This will print the stack trace for all program allocation points.

Specific allocations can be ignored by using a ignore file.
See ./ignore.txt for an example.
