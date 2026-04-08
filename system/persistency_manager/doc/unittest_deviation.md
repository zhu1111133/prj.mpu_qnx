# code coverage deviation for persistency

## persistency_001
firstRun is a local variable initialized to true before every evaluation of the if. The FALSE branch (skipping the if body) is structurally unreachable.
