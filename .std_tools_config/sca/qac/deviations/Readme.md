Suppressions and Deviation Records
Suppresions can made for severity level 4 warnings and below. Make a comment as per the example below. A justification must be made by adding # <justification> after the suppression comment.

int x; // PRQA S 4117 # Message is fine
int y = x;
Severity level 5 through 9 can also be suppressed, but they also require a deviation record. 
A template .std_tools_config/sca/qac/deviations/qac_deviation_template.md exists and can be used to create a deviation record. It shall be stored in .std_tools_config/sca/qac/deviations with the name MPC4_###.md, e.g., MPC4_001.md.

To support automation, .std_tools_config/sca/qac/deviations/qac_deviations.csv must also be updated with some minimal information from the QAC finding. Copy the corresponding columns from the QAC report exactly into a new row, and specify your .std_tools_config/sca/qac/deviations/MPC4_###.md in the column Deviation Record Path. If the same warning appears in the same file and has the same message and justification, then only one deviation record needs to be created.

Use suppression in the code and reference the deviation record in the comment.
 eg: # PRQA S 410 #Deviation Record MPC4_001.md

These are absolutely required, and missing a suppression justification will cause the warning to not be suppressed when it is evaluated on pipelines. The same goes for L5-L9 warnings without a deviation record.

See more information about suppressions and deviation records in the prolib.