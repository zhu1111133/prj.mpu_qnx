# Result demonstration

This is a small example which demonstrates how to use the result type and error codes in general.

The expected output of the example looks as follows:

```
Half of 0 is 0
Error: number is not even
Half of 2 is 1
Error: number is not even
Half of 4 is 2
ValueOr(0) for is_even(2) yields: 1
ErrorOr("Even") for is_even(2) yields: this is a demo error

ValueOr(0) for is_even(3) yields: 0
ErrorOr("Even") for is_even(3) yields: number is not even

```
