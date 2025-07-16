# Process deviations/extensions in DATA team

Within the data team there are some extensions and deviations from the process.

These are documented here.

The rules are currently only sorted by the date they were added, there is no priority or similar.

## Design decisions within the detailed design/code

### Reason for the extension

The process says, these exist but does not give any information how to write them (format, location, ...)

### Rule

A design decision in the detail design/code shall be written as doxygen `\designdecision`/`@designdecision`.

## Definition of a unit

### Reason for the extension

The process gives some options about how a unit is defined.

This is the definition DATA team uses.

### Rule

A unit is one compilation unit (eg. cpp + h, or c + h).

## Handling of architecture-documentation

### Reason for the extension

This is not documented in the process but is needed as otherwise there will be confusion.

### Rule

The component-part of the architecture has to be stored in `source/<component>/docs/architecture.rst`
and this file has to be included in `docs/architecture/architecture.rst`.

## Copyright header

### Reason for the extension

The copyright header contains a superfluous ":", which is also not used in the process-examples

### Rule

The copyright header shall be as following:

``` cpp
    /// @copyright 2021 Robert Bosch GmbH. All rights reserved.
```

If `///` does not denote a comment in a file/language (like in CMakefiles, Python) use the comment-sign applicable for the language

## UT specification and result-importing

### Reason for the extension

This is only a clarification (done with Bastian Baetz, 2021-09-08), not an extension, as the process is not 100% clear here

### Rule

- If there is no RST/SPHINX-comment in the UT, it shall not be included in the documentation (ie. no test-namespace needed, etc.)
- If there is no UT specification in the documentation, the results shall not be included as they cannot be mapped to the specification

No UT specification and no UT-results should be part of the documentation

## Modification of AUTOSAR SWS

### Reason for the extension

Amongst others AUTOSAR requirements specify the interfaces including all error-returns.
As not all functionality is implemented (yet) not all error values can be returned.

This leads to the situation, that the functionality of an interface is fully implemented and tested,
only an error value will never be returned. As this is required the requirement must not be set to implemented or verified.

To come around this limitation this extension is introduced (after discussing with Bastian Baetz).

### Additional note

Another approach would be to reject the respective requirement and to create two new requirements in SWS_Ext, one containing
the part of the requirement that can be fulfilled an one containing the remaining part.  
This approach was discarded as it would lead to roughly 50% of the requirements to be rejected and rewritten.  
This does not make the requirements more clear and also increases the maintenance effort when updating to a new AR release tremendously.

### Rule

An AUTOSAR requirement that cannot be fully satisfied due to accepted reasons shall contain a **note** that
explains the changes and gives a justification why the change is needed and accepted.

**The PO has to sign off the change to a requirement by also approving the PR.**

There can be more than one note and the placement of the note(s) is direct above the verification criteria.

Template for the note:

``` rst
   .. note:: 
      **Modification to the AR requirement**
      
      **Modification**

         <description of the modification>
      
      **Justification**

         <justification why the modification is necessary>
```

## Requirements: Special tag to achieve traceability (`:tag: AZB-<feature-id>`)

This rule is no longer valid as the linking is now automated and well described in the process

## Test result importing

### Reason for the extension

One point when importing the test results is that the shortname of the `test_spec` has to be the testsuite-id of the junit-xml.  
This was only introduced after we added meaningful shortnames for all tests.  
As these shortnames are also shown in all tables dealing with test_specs, following the process is decreasing the usability of our documentation.

To still fulfill the traceability-requirement, the test results are linked to the test specifications using a `satisfied_by` link at the `test_spec`.
As the `satisfied_by` link is targeted to the `test-file`-need there is no need for automatic link detection/creation.

**Note:** A new link-type is currently being discussed/prepared by the process team (contact Bastian Baetz) that will replace the `satisfied_by`.

**Note:** This extension is made after prior consultation of Bastian Baetz, to test if linking not to the `test-case` but the `test-file` is sufficient and all requirements can still be fulfilled (A `test-file` contains all `test-case`s and normally one junit-xml contains only `test-case`s of one test specification). 

### Rule

Instead of giving the testsuite-id in the shortname of the `test_spec` a `satisfied_by` link has to be added to the `test_spec`.  
This link shall point to the respective `test-file`-need.

The shortname of the `test_spec` shall contain a one-sentence description what the test does.

## [Template for new rules]

### Reason for the extension

[Provide reasoning why this extension is needed here]

### Rule

[Rule/Extension of the process has to be given here]

<!-- Configuration of the Linter -->
<!-- markdownlint-configure-file { "MD024": { "siblings_only": true } } -->
