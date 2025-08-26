# SW Resource Consumption
SAF Team specific checklist for resource consumption targets.
## Checklist: Resource Consumption
- [ ] Absolute runtime of a daemon process is less than 5% after initialization (with default configuration).
- [ ] Each binary size is < 5 MB.
- [ ] For each binary the static size in memory (code, data, stack) < 5 MB.

Note: Dynamic aspects for memory consumption (e.g. heap, shared memories) is out of scope.
Checks will be done centrally since resource consumption is heavily dependent on configuration.