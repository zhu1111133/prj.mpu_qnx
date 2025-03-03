# SCT strategy

## Goal

Software component tests shall ensure:

- Correct implementation of the static and dynamic architecture of components.
- Compliance to interfaces on component level.
- Proper integration of units into components.
- Proper implementation of particular design decisions.

This means:

- Components adhere to the architectural design
- Units properly integrate into components
- Interfaces work as specified

## From where shall the test cases be derived

Main source of test cases are the architectural descriptions of a component,
i.e. the interfaces provided and the interactions with other components.
Thus, interactions modeled e.g. in sequence diagrams can serve as input for tests.

### Test end criteria

Component tests are complete when all APIs and interfaces of a software component are properly tested.

This means:

- Each related architectural element has a link to a test specification
- All offered interfaces are tested
- All testable detailed design decisions are tested

## When to write SCTs

SCTs consist of tests of the interfaces and interactions of the component.

So basically the type of the interfaces define whether a test is necessary:

**No** test of an interface is required if

- Interface is a public interface of the binary (requirement(s) for it exist)  
  -> done with BT
- Interface is not interacting with other units (= classes) of the component (or there are no other units)  
  -> done with UT

A test of an interface is required if

- Interface is calling interfaces in other units of the same component
- Interface is not specified with a requirement

![Visualization of the necessity of SCTs](sct_strategy.png)

## What to do if no SCT is necessary

As the process states "Every software component modelled and testable design decision shall be linked to a test specification",
the respective UT or BT has to be linked against the tested element instead of a SCT.

## Final notes

- SCTs are not performance tests, as they only test one component (other components are stubbed/mocked)
- SCTs are very similar to UT but not identical!
  - SCT are written against design decisions and architectural elements
  - For an SCT the interfaces outside the component are stubbed/mocked, for UT the ones outside the class are
