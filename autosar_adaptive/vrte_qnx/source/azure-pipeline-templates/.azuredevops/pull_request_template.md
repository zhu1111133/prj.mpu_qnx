# Scope of this PR
*HINT: REMOVE THE ITALIC STRINGS WHEN FILLING IN THE PR DESCRIPTION WITH CONTENT*
*Add a short description about what has been done here..*

## Verification and validation of changes

### Affected pipelines

*Analyse which pipeline types (using either extends or regular pipeline templates) are using the changed templates and mark them below. Every except the last one (Custom) represents a pipeline using one of the extends templates contained in this repository.*

- [ ] PRP pipeline
- [ ] SWE pipeline
- [ ] Conan packaging pipeline
- [ ] Conan packaging (with variant support) pipeline
- [ ] Python tool test pipeline
- [ ] Python tool Conan packaging pipeline
- [ ] Docker image creation and scanning pipeline
- [ ] Tox/Linting pipeline
- [ ] Architecture doc pipeline
- [ ] Custom pipeline not using extends but regular templates (add a description/link here)

*Analysis hint 1: When searching which pipeline is using the changed templates do not stop after the first found inclusion. Analysis
can stop only at the top level (= the yml file that was used for creating the pipeline instance via UI).*

*Analysis hint 2: Search must be done also in Bosch-Cap Azure organisation*

*Remove the not applicable pipelines from the list*

### Testing

*Provide link to pipeline runs that tested the changes. Do not only test the positive scenarios (pipeline is green) but also test the scenarios when the pipeline could/should fail and check for an understandable error message.
Do not check only that the pipeline was green but also that the correct artefacts were created, e.g. check content of Conan packages.*

**Functionality (positive cases = green pipeline) was verified:**

- *Pipeline run links for functional testing. For every affected pipeline type there must be at least one test run available and listed here!*

**Functionality (negative cases) was verified**

- *Pipeline run links for functional testing of negative cases. If not applicable explain here in detail why and keep the checkbox unchecked.*

**Runtime performance impact was checked**

- *(in small example may be same that was used for functional testing) but also in at least one big example. Impact is written down here per pipeline run*.
- *Pipeline run links including runtime performance impact description(=overall pipeline runtime increase/decrease in secs/mins compared to PR target branch pipeline runtime) testing*
- *If performance tests were not done add an explanation why it is not required in the context of this PR.*
- *HINT: If the changed templates are used in the SWE pipeline development performance tests must be done in DIAG, COM and STM function cluster.*

## Checklist for author of changes

If a criteria cannot be met explain why not

- [ ] PR scope only one WI? If more split up PR.
- [ ] WI linked to PR and in title of PR?
- [ ] Chapter "Scope of this PR" in PR descr. filled in?
- [ ] Changed code linted and resulting findings are resolved/accepted acc. to dev. process?
- [ ] Code autoformated acc. to defined coding style?
- [ ] Naming conventions (file names, vars, params, ...) were followed?
- [ ] Code Coverage >= 80%?
- [ ] Changelog updated?
- [ ] User doc up-to-date?
- [ ] Arch. doc up-to-date?
- [ ] Design doc up-to-date?
- [ ] Chapter "Affected pipelines" in PR descr. filled in?
- [ ] Chapter "Testing" in PR descr. filled in?
- [ ] Deployment of pkgs / ppl artifacts tested?
- [ ] All italic text in the PR descr. removed?

## Pull request workflow

1. Create PR in draft mode
2. Resolve items in check list for author of changes
3. Publish PR
4. Do the review/fix findings until PR approved
   Find good hints [here](https://dzone.com/articles/checklist-for-an-efficient-code-review?edition=706392)
5. Merge PR to target branch
