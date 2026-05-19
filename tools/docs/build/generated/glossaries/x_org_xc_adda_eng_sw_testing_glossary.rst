:orphan:

..
   This file 'x_org_xc_adda_eng_sw_testing_glossary.rst' has been generated automatically by the makeglossaries extension and should therefore not be altered manually.

SW Testing - Terminology
========================
During discussions a common vocabulary helps avoid confusion and
misunderstandings. The following terms may be used differently
elsewhere, that’s why we chose to start with one (hopefully coherent)
set of definitions and improve on them, if necessary. Please feel free
to contribute.

Business Terms
--------------
A 'Business Term' is a concept that will be realized as a data element.
The business term specifies:  the definition and usage of the business
term amongst the different Lines of Business, the physical instantiation
of the data including the authoritative source, acceptable data quality
rules for measuring the business terms, and the owners and partners
responsible for creating and defining the usage of the term.

.. glossary::
   :sorted:

   Automated Test
      A test that is run automatically for each {commit,release,…}.

   Class Under Test
   Code Under Test
      The part of the software that is exercised by a test.
              The abbreviation `cut` might be used e.g. within tests to more clearly identify the target, i.e. class under test.

   Integration Test (sw-testing-term:IntegrationTest)
      A test that is written at a higher level compared to unit tests (e.g., due to design limitations) and tests more than a single unit.
              Often less precise, but more resilient and more likely to survive refactoring/changes to the code under test.
              At the same time, more likely to need changes during refactoring.
      
              Due to its broader scope, it’s usually slower, but increases the confidence that different pieces of the system work together.

   Manual Test
      A test that is performed manually, usually made reproducible by following written instructions.

   Smoke Test
   Confidence Test
   Sanity Test
      A test that covers the main functionality of a component;
              first hurdle before further/narrower planned testing or investigation.
              Usually an end-to-end test of the “happy path”.

   System Test
      The full system is a combination of hardware and software.
              As Level4 AD is a system-of-systems project, there is no single "system test" level.
              A "system test" must declare the test scope (or system under test).

   Test Case
      One test, usually exercises one specific behavior of the CUT.

   Test Doubles
      Stand-ins used to replace external dependencies in the CUT during testing.
              See SW Testing - Test doubles (Mocks, Stubs)

   Test Fixture
      Sets up the environment to use for a group of tests.

   Test Oracle
      The source of truth for a test case.
              Provides expected results to compare with actual results of the CUT.
              Can be either the developer (manual calculation, “obvious” results) or an automated process (e.g., a slower alternative implementation).

   Test Suite
      A group of related tests.

   Unit Test
      A test with a small scope, that only relies on well-understood or “internalized” abstractions. Often has higher precision
              (i.e., a failing test points to the cause) than tests with a broader scope.
              Keeping the scope small may require using “pure” functions or introducing test doubles to decouple the CUT from its dependencies.

..
   This file 'x_org_xc_adda_eng_sw_testing_glossary.rst' has been generated automatically by the makeglossaries extension and should therefore not be altered manually.
