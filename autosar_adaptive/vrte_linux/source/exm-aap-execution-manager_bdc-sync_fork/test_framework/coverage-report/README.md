# coverage-report

The `coverage-report` tool automatically generates a `report.pdf` and
`report.xlsx` in the `_coverage` folder showcasing the code that is not covered
by the tests. It also automatically collects reasons for why the code is not
covered. This is done by looking for specific comments in the code that you can
provide:

```cpp
// Not covered: This is defensive programming.
if (only_one_branch_is_covered)
{
    // Not covered: Here is a more specific reason.
    some_uncovered_code();
    some_uncovered_code_part_2();
}
```

In this example the condition for the if was not true in any of the tests, so
only one of the two branches is covered. Also the code inside the if is not
covered. To annotate the reason for why this might be the case, a reason can be
provided like so: `// Not covered: Put the reason here` in either the same line
or any of the lines above that correspond to the same chunk that is not covered.
One line above the chunk that is not covered is also fine. This means that you
can provide a single reason for multiple lines, but you can also provide more
specific reasons for specific lines within a chunk.

So in the example above the comment inside the block describes both statements
in the block, while the comment above the if describes the condition.

## Building

In order to build the tool, you need to install the [Rust
compiler](https://rust-lang.org). You can then build the tool via cargo:
```bash
cargo build --release
```
The tool is then available at `target/release/coverage-report`. You can directly
run it via cargo as well:
```bash
cargo run --release
```
