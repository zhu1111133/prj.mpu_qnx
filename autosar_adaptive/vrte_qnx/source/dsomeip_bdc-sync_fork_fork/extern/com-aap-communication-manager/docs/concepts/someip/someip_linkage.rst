SOME/IP architecture linkage problem
====================================

Issue: The SOME/IP architecture is in "dsomeip" repo but the requirements and tests are in "com" repo.
The scope of this is to find a solution make the linkage possible.

There were 3 possible solutions discussed but no decision taken because this could involve organizational issues as well as technical issues.

1. **Split COM and SOME/IP & re-implement SOME/IP tests to cut out COM dependency**
Changes will affect current concept used for dsomeip integration tests.

    Pros:
      * Dsomeip would be fully independent from COM and viceversa, COM could use other SOMEIP implementation.
      * Separation of responsibilities is reflected by the repositories.
      * Building & testing is faster for each project, as not everything needs to be rebuilt from sources everytime.
    Cons:
      * Most work needed for dsomeip (ported integration tests use COM interfaces and test both COM and SOMEIP).
      * SOMEIP tests would have to be redone by not using COM APIs, so a lot of extra effort.

2. **Split COM and SOME/IP & move SOME/IP integration tests to a separate repo, which depends on com & dsomeip**
This means we introduce an integration test repository and need to build up knowledge and check whetheer we need to change something in our pipelines, w.r.t. publishing packages if tests fail.

    Pros:
      * COM would still be relatively independent from dsomeip
      * No major impact for dsomeip tests
      * Separation of responsibilities is reflected by the repositories
      * Building & testing is faster for each project, as not everything needs to be rebuilt from sources 
    Cons:
      * Unclear how to do proper integration tests for com & dsomeip combined. Breaking changes in dsomeip might only be detected after publishing.

3. **Merge COM and SOME/IP repos**\ , code, architecture, requirements, tests, everything.

    Pros:

      * Makes sense as we are only using dsomeip inside of the COM package.
      * Easy solution to have all linking parts together.
      * Easier to develop and test DSOMEIP directly in COM.

    Cons:

      * More people with different responsibilities will work on the same repo.
      * DSOMEIP would be a part of COM, so no other SOMEIP implementation would be possible, if needed.
      * Much longer build time, everything needs to be always built from scratch. I assume this means that also all INT tests will need to be built, normal & dsomeip types.

4. **Cross repos docs generation**\  (something new that is currently under developement, to link documentation from another repo).

    Pros:

      * Might be the fastest solution to implement at this moment.

    Cons:

      * Might not be available yet.
      * Beeing under developement, we don't know the limitations and if it will work.
