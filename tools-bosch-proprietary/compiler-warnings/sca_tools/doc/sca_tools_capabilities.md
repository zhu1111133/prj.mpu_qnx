# SCA Tools Capabilities

<a name="qac"></a>

## QAC

- [Creating Helix QAC Project](qac_create.md#creating-helix-qac-project)
    - [Helix QAC project setup](qac_setup.md#helix-qac-project-setup)
        - [Naming your project](qac_setup.md#naming-your-project)
        - [Setting the root directory of sources](qac_setup.md#setting-the-root-directory-of-sources)
        - [Choosing the compulsory Helix QAC configuration files](qac_setup.md#choosing-the-compulsory-helix-qac-configuration-files)
        - [Working with multiple configuration files of the same type](qac_setup.md#working-with-multiple-configuration-files-of-the-same-type)
        - [Configuration files pre-validation](qac_setup.md#configuration-files-pre-validation)
            - [Check if QAC components specified in ACF configuration files are available in QAC installation](qac_setup.md#check-if-qac-components-specified-in-acf-configuration-files-are-available-in-qac-installation)
        - [Working with help pages from custom locations](qac_setup.md#working-with-help-pages-from-custom-locations)
        - [Setting the file extensions for sources](qac_setup.md#setting-the-file-extensions-for-sources)
        - [Filter out individual files or folders from the project synchronization](qac_setup.md#filter-out-individual-files-or-folders-from-the-project-synchronization)
        - [Suppress the generation of diagnostic and metrics output for the specified file or files in the specified path](qac_setup.md#suppress-the-generation-of-diagnostic-and-metrics-output-for-the-specified-file-or-files-in-the-specified-path)
    - [Helix QAC project population](qac_sync.md#helix-qac-project-population)
        - [Suppress build command return codes](qac_sync.md#suppress-build-command-return-codes)
        - [Using extracted data from build process - MONITOR sync type](qac_sync.md#using-extracted-data-from-build-process---monitor-sync-type)
        - [Using JSON compilation database - JSON sync type](qac_sync.md#using-json-compilation-database---json-sync-type)
            - [Generating JSON compilation database using specified shell command automatically](qac_sync.md#generating-json-compilation-database-using-specified-shell-command-automatically)
            - [Adaption of JSON compilation database with MSVC specific symbols](qac_sync.md#adaption-of-json-compilation-database-with-msvc-specific-symbols)
            - [Filtering JSON compilation database](qac_sync.md#filtering-json-compilation-database)
            - [Path validation in JSON compilation database](qac_sync.md#path-validation-in-json-compilation-database)
        - [Using extracted data from build log - BUILD_LOG sync type](qac_sync.md#using-extracted-data-from-build-log---build_log-sync-type)
            - [Generating build log using specified shell command automatically](qac_sync.md#generating-build-log-using-specified-shell-command-automatically)
            - [Filtering build log](qac_sync.md#filtering-build-log)
        - [Removing files from Helix QAC Project](qac_sync.md#removing-files-from-helix-qac-project)
        - [Baseline diagnostics suppression](qac_sync.md#baseline-diagnostics-suppression)
        - [Setting compiler extra option to specific directories](qac_sync.md#setting-compiler-extra-option-to-specific-directories)

- [Analyzing Helix QAC Project](qac_analyze.md#analyzing-helix-qac-project)
    - [Analyze only one file](qac_analyze.md#analyze-only-one-file)
    - [Analyze list of files](qac_analyze.md#analyze-list-of-files)
        - [Analyze only files populated to Helix QAC project from provided list](qac_analyze.md#analyze-only-files-populated-to-helix-qac-project-from-provided-list)
    - [Analyze all files from Helix QAC Project](qac_analyze.md#analyze-all-files-from-helix-qac-project)
    - [Ignore analysis exit codes](qac_analyze.md#ignore-analysis-exit-codes)
    - [Create baseline diagnostics suppression file](qac_analyze.md#create-baseline-diagnostics-suppression-file)
- [Exporting Helix QAC analysis results](qac_export_analysis.md#exporting-helix-qac-analysis-results)
    - [Generate analysis report with warnings](qac_export_analysis.md#generate-analysis-report-with-warnings)
    - [Generate aggregated summary report](qac_export_analysis.md#generate-aggregated-summary-report)
    - [Generate software quality metrics report](qac_export_analysis.md#generate-software-quality-metrics-report)
    - [Exporting partial analysis results](qac_export_analysis.md#exporting-partial-analysis-results)
    - [Exporting reports in multiple formats](qac_export_analysis.md#exporting-reports-in-multiple-formats)
    - [Exporting reports in natively supported ANNSRC HTML format](qac_export_analysis.md#exporting-reports-in-natively-supported-annsrc-html-format)
    - [Extending report with data from CODEOWNERS file](qac_export_analysis.md#extending-report-with-data-from-codeowners-file)
      - [Mapping components relatively to CODEOWNERS file](qac_export_analysis.md#mapping-components-relatively-to-codeowners-file)
    - [Working with existing state file](qac_export_analysis.md#working-with-existing-state-file)
    - [Ignoring export failures](qac_export_analysis.md#ignoring-export-failures)
- [Analysis results verification against quality acceptance criteria](qac_filter_qaview.md#analysis-results-verification-against-quality-acceptance-criteria)
    - [Setting quality acceptance criteria](qac_filter_qaview.md#setting-quality-acceptance-criteria)
- [Return Codes](return_codes.md#qac)

<a name="coverity"></a>

## Coverity

- [Setting up Coverity Project](coverity_create.md#coverity-create-manual)
    - [Capturing Translation Units](coverity_create.md#populating-coverity-project)
        - [Using build command](coverity_create.md#build-project)
        - [Using JSON compilation database](coverity_create.md#json-file-processing)
            - [Using existing JSON compilation database](coverity_create.md#using-existing-json-compilation-database)
            - [Generating JSON compilation database using specified shell command automatically](coverity_create.md#generating-json-compilation-database-using-specified-shell-command-automatically)
            - [Adaption of JSON compilation database with MSVC specific symbols](coverity_create.md#work-with-msvc-cl-specific-command-format)
            - [Filtering JSON compilation database](coverity_create.md#json-file-filtering)
            - [Using multiple threads to compile units in parallel](coverity_create.md#using-multiple-threads-to-compile-units-in-parallel)
    - [Excluding Translation Units from analysis](coverity_create.md#remove-files-from-coverity-project)
- [Analyzing Coverity Project](coverity_analyze.md#coverity-analyze-manual)
    - [Using cov-analyze API](coverity_analyze.md#analyze-project)
        - [Coverity Analysis procedure](coverity_analyze.md#coverity-analysis-procedure)
    - [Using cov-run-desktop API](coverity_run_desktop.md#analyze-project)
        - [Coverity Run Desktop procedure](coverity_run_desktop.md#coverity-run-desktop-procedure)
- [Exporting Coverity analysis results](coverity_export.md#exporting-coverity-analysis-results)
    - [Generating analysis report](coverity_export.md#generating-analysis-report)
    - [Filtering analysis report](coverity_export.md#filtering-analysis-report)
    - [Generating report with only defect occurrences](coverity_export.md#generating-report-with-only-defect-occurrences)
    - [Extending report with data from CODEOWNERS file](coverity_export.md#extending-report-with-data-from-codeowners-file)
      - [Mapping components relatively to CODEOWNERS file](coverity_export.md#mapping-components-relatively-to-codeowners-file)
    - [Exporting reports in multiple formats](coverity_export.md#exporting-reports-in-multiple-formats)
- [Communication with Coverity Connect](coverity_connect_communication.md#communication-with-coverity-connect)
    - [Authentication configuration](coverity_connect_communication.md#authentication-configuration)
    - [Working with sensitive data](coverity_connect_communication.md#working-with-sensitive-data)
- [Uploading analysis results to Coverity Connect](coverity_upload.md#uploading-analysis-results-to-coverity-connect)
- [Return Codes](return_codes.md#coverity)

<a name="find-includes"></a>

## Find Includes

- [Generating list of compilation units which include specific header files directly or indirectly](find_includes.md#generating-list-of-compilation-units-which-include-specific-header-files-directly-or-indirectly)
    - [Options to specify input value](find_includes.md#options-to-specify-input-value)
        - [Read from standard input stream](find_includes.md#read-from-standard-input-stream)
        - [List of header files as text file](find_includes.md#list-of-header-files-as-text-file)
        - [Use list of changed header files from Version Control System](find_includes.md#use-list-of-changed-header-files-from-version-control-system)
    - [Limiting search paths to provided directories](find_includes.md#limiting-search-paths-to-provided-directories)
    - [Selecting searching strategy](find_includes.md#selecting-searching-strategy)
- [Filtering found compilation units](find_includes.md#filtering-found-compilation-units)
- [Generating report with compilation units which include specific header file directly or indirectly](find_includes.md#generating-report-with-compilation-units-which-include-specific-header-file-directly-or-indirectly)

<a name="compiler-warnings"></a>

## Compiler Warnings

- [Generating compiler warnings report](compiler_warnings.md#generating-compiler-warnings-report)
    - [Generating compiler warnings report](compiler_warnings.md#generating-compiler-warnings-report)
        - [Supported compilers](compiler_warnings.md#supported-compilers)
        - [Records filtering](compiler_warnings.md#records-filtering)
        - [Relative paths in resulting reports](compiler_warnings.md#relative-paths-in-resulting-reports)
- [Assigning severities to warnings](compiler_warnings.md#assigning-severities-to-warnings)
- [Extending report with data from CODEOWNERS file](compiler_warnings.md#extending-report-with-data-from-codeowners-file)
  - [Mapping components relatively to CODEOWNERS file](compiler_warnings.md#mapping-components-relatively-to-codeowners-file)
- [Report verification against quality acceptance criteria](compiler_warnings.md#report-verification-against-quality-acceptance-criteria)
- [Return Codes](return_codes.md#compiler)

<a name="map-teams"></a>

## Map Teams

- [Extending report with CODEOWNERS information](map_teams.md#extending-report-with-codeowners-information)
    - [Custom field delimiter in input CSV report file](map_teams.md#custom-field-delimiter-in-input-csv-report-file)
    - [Specifying column name with filepaths](map_teams.md#specifying-column-name-with-filepaths)
    - [Reducing owner query result to the latest record only from CODEOWNERS file](map_teams.md#reducing-owner-query-result-to-the-latest-record-only-from-codeowners-file)
    - [Mapping components relatively to CODEOWNERS file](map_teams.md#mapping-components-relatively-to-codeowners-file)

<a name="unify-reports"></a>

## Unify Reports

- [Merging multiple QAC reports](unify_reports.md#merging-multiple-qac-reports)
- [Summary report generation out of merged QAC reports](unify_reports.md#summary-report-generation-out-of-merged-qac-reports)

<a name="diff-reports"></a>

## Diff Reports

- [Compiler warnings diff reports](diff_reports.md#compiler-warnings-diff-reports)
  - [Generating diff report](diff_reports.md#generating-diff-report)
  - [Generating diff summary report](diff_reports.md#generating-diff-summary-report)
  - [Filtering out warnings out of diff report](diff_reports.md#filtering-out-warnings-out-of-diff-report)
