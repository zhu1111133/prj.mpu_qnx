
# **Test Specification for Validation Tests**

The specification and requirement linkage is performed via doxygen comments in the test source code. Run the generator script to generate the specification as html (see "index.html") locally. Additional a "xml" folder containing "_req.xml" will be generated. This xml-file contains all linkage information (test case/test to requirement(s)).

To ensure the traceability (*after changing tests only*) the "_req.xml" can be used. Make sure all relevant requirements are listed in the xml and the [requirements list](./../requirements_specification/requirements_gtest_validation.csv).


# **Files in this folder:**

[Doxyfile](./Doxyfile)

[generate_testspecification.bat](./generate_testspecification.bat)

# **Notes:**
*   Version of doxygen: 1.9.1_WIN64
*   Version of MikTex: MiKTeX 2.9, this package should be installed via [IT Service Portal](https://rb-servicecatalog.apps.intranet.bosch.com/RequestCenter/website/Grunt/application/index.html), after install successfully, Windows variable [**path**] adds "**C:\\Program Files\\MiKTeX 2.9\\miktex\\bin\\x64**" automatically, please check this availability before running **Step 2** in next part.
*   Value of **GENERATE_LATEX** must be **YES** in file \\googletest_baremetal_qualification\\qualification_documents\\testspecification\\Doxyfile

# **Steps to run:**
*   **Step 1**: run [generate_testspecification.bat](./generate_testspecification.bat) file, if it's successful, output: **html\\latex\\** folder.
*   **Step 2**: go to html\\latex\\, run **make.bat**, if it's successful, output: **.pdf file** (refman.pdf) in the same location with make.bat.

# **Test case description**
The below template has to be applied for all test cases:

---

 * @brief
 *
 * \Author <span style="color:blue">_User ID_ </span>
 * \Status <span style="color:blue">_done/not done_ </span>
 * \Req <span style="color:blue">__________ _pass/fail_ </span>
 * \Req <span style="color:blue">_Requirement ID_ </span>
 * \Reviewer <span style="color:blue">_User ID_ </span>
 * \Origin <span style="color:blue">_Seneo/Google/Bosch_ </span>
 *
 * \hideinitializer

 | Testobject  | <span style="color:blue">_Testcase name_ </span>          |
 | :---------- | :-------------------------------------------------------- |
 | Author      | <span style="color:blue">_Author name_ </span>            |
 | Last Change | <span style="color:blue">_Date_ </span>                   |
 | Review      | <span style="color:blue">_User ID_, _Review Date_ </span> |

 * <span style="color:blue">_Author describes the testcase_ </span>
 *
 * <b>Assumptions:</b>
 * <span style="color:blue">...........	
 * <b>Test-Preconditions:</b>
 * <span style="color:blue">...........
 * <b>Test-Goal:</b>
 * <span style="color:blue">...........
 * <b>Test-Steps:</b>
 * <span style="color:blue">...........
 * <b>Expected Result:</b>
 * <span style="color:blue">...........
 *  \latexonly \newpage \endlatexonly

 ---