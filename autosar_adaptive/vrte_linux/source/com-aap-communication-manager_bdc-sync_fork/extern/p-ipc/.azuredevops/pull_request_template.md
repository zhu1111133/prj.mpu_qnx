# PR for pipc 

*Add a description to the Pull request here*

##  Basic Checklist (Business Work Item)
- [ ] PR complies to the naming convention (i.e. mention a WI ID)
- [ ] Review templates are correctly appended to the PR (if in doubt, add all)
- [ ] Optional and Required Reviewers selected correctly

For more detailed instructions refer to the latest [process description](https://docs.platform.ara.bosch-cloudia.com/master/VRTE-Infrastructure/process-work-instructions/index.html)

## pipc Business Ready
- [ ] Full review for all files with a new Copyright header (implementation & test files)
- [ ] Full traceability, except for requirements (see WI https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/18844)
- [ ] No dynamic STL containers in the code, only containers like FixedVector, FixedString from utils with appropriate upper limits are allowed. If unavoidable, inform architects (comment in code and PR).
- [ ] Tests are put into their own 'test' namespace (e.g. test/rpc_ut, test/rpc_ct etc.)