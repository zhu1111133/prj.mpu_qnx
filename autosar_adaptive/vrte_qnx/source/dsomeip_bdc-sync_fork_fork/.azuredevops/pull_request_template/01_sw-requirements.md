# SW-Requirements
##  Checklist
### Name
- [ ] Does the software requirement specification stick to the defined naming convention?     Evidence: Filename starts with either "VRTE_SWS_" or "VRTE_SWSOut_" or "AUTOSAR_"

### Content
- [ ] Realizable: No requirement shall contradict unchangeable environment conditions.
- [ ] Comprehensible: Requirements shall be formulated in a way which can be understood when reading them only once.
- [ ] Solution-neutral: Requirements shall always address the problem space, not the solution space.
- [ ] Correct: Requirements shall be formulated in a way which leads to the same understanding of this requirement on both the requestor and requirements engineer side.
- [ ] Timing constraints shall be considered incase of safety relevant requirement.
- [ ] Consistent: Requirements shall be consistent with other requirements. Ex.: no redundant requirements.
- [ ] Requirements shall be consistent with the product architecture (static (interfaces, packages, …) and dynamic aspects (sequences, …)).
- [ ] Conforming: Requirements shall not conflict with other applicable stakeholder requirement specifications (especially those that refer government, automotive industry and product standards, specifications and interfaces).
- [ ] Atomic: Each requirement shall express only a single need.
- [ ] Are the keywords defined in RFC2119 (must, shall, should, may) used according to the semantics defined in this standard? Are they used in natural case (e.g. "shall" not "SHALL") and are the keywords "must" and "must not" only used if the related requirement is enforced by law?
- [ ] Structured: The requirements shall be grouped into senseful chapters and sections.

### Attribute
- [ ] Attribute “id” shall follow the naming convention to prevent duplication of IDs (unique prefix for each requirement specification).
- [ ] Attribute “id” shall not be reassigned (no more applicable requirements shall be kept in state “obsolete”).
- [ ] Attribute “status” shall be either set to “new/changed”, “in clarification”, “accepted”, “decomposed”, “rejected”, “obsolete”, “implemented” or “verified”.
- [ ] Attribute “safety_level” shall be set if state is “accepted” or higher.
- [ ] Attribute “security_relevant” shall be set if state is “accepted” or higher.
- [ ] Attribute “reject_reason” shall be set if state is “rejected” or “obsolete”
- [ ] Are all SW requirements either in one of the state: clarification, accepted, rejected or obsolete?  Evidence: Attribute "status" is either set to "new/changed", "in clarification", "accepted", "rejected", "obsolete", "implemented" or "verified".
- [ ] Are verification criteria defined for each accepted SW requirement? Are these verification criteria either realistically testable or can be satisfied by a design or code review?   Evidence: Attribute "Verification Criteria" is not empty in SW requirements with state "accepted".
- [ ] Is the safety level attribute set to the correct value for each accepted SW requirement?    Evidence: Attribute "safety_level" set in SW requirements with state "accepted"
- [ ] Is the security level attribute set to the correct value for each accepted SW requirement?    Evidence: Attribute "securityrelevant" set in SW requirements with state "accepted"
- [ ] Do all rejected SW requirements have a attribute explaining the reason for rejection?       Evidence: Attribute "reject_reason" exists for all SW requirements with state "rejected" or "obsolete"

### Links
As the VRTE sub system level and stakeholder level is currently not defined, the following elements are currently not applicable:
- [ ] Is it made clear which corresponding system requirement or customer/stakeholder requirement is satisfied by each accepted SW requirement (mandatory if applicable)?     Evidence: Each SW requirement with state "accepted" has zero or one "satisfies" links to a system or customer/stakeholder requirement, no open review finding related to missing or wrong "satisfies" links