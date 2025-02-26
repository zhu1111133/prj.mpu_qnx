# SW-Requirements
##  Checklist
### Name
- [ ] Does the software requirement specification stick to the defined naming convention?     Evidence: Filename starts with either "VRTE_SWS_" or "VRTE_SWSOut_" or "AUTOSAR_"

### Content
- [ ] Realizable: No requirement shall contradict unchangeable environment conditions.
- [ ] Comprehensible: Requirements shall be formulated in a way which can be understood when reading them only once.
- [ ] Solution-neutral: Requirements shall always address the problem space, not the solution space.
- [ ] Correct: Requirements shall be formulated in a way which leads to the same understanding of this requirement on both the requestor and requirements engineer side.
- [ ] Atomic: Each requirement shall express only a single need.
- [ ] Are the keywords defined in RFC2119 (must, shall, should, may) used according to the semantics defined in this standard? Are they used in natural case (e.g. "shall" not "SHALL") and are the keywords "must" and "must not" only used if the related requirement is enforced by law?

### Attribute
- [ ] Are all SW requirements either in one of the state: clarification, accepted, rejected or obsolete?  Evidence: Attribute "status" is either set to "new/changed", "in clarification", "accepted", "rejected", "obsolete", "implemented" or "verified".
- [ ] Are verification criteria defined for each accepted SW requirement? Are these verification criteria either realistically testable or can be satisfied by a design or code review?   Evidence: Attribute "Verification Criteria" is not empty in SW requirements with state "accepted".
- [ ] Is the safety level attribute set to the correct value for each accepted SW requirement?    Evidence: Attribute "safety_level" set in SW requirements with state "accepted"
- [ ] Is the security level attribute set to the correct value for each accepted SW requirement?    Evidence: Attribute "securityrelevant" set in SW requirements with state "accepted"
- [ ] Do all rejected SW requirements have a attribute explaining the reason for rejection?       Evidence: Attribute "reject_reason" exists for all SW requirements with state "rejected" or "obsolete"

### Links
As the VRTE sub system level and stakeholder level is currently not defined, the following elements are currently not applicable:
- [ ] Is it made clear which corresponding system requirement or customer/stakeholder requirement is satisfied by each accepted SW requirement (mandatory if applicable)?     Evidence: Each SW requirement with state "accepted" has zero or one "satisfies" links to a system or customer/stakeholder requirement, no open review finding related to missing or wrong "satisfies" links
