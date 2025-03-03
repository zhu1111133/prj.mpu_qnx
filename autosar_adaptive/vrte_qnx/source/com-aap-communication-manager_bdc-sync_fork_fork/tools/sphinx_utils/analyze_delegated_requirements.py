from pathlib import Path
import re
import os

RepoPath = os.getcwd()
ScriptFilePath = Path(__file__)
TestsPath = Path(RepoPath, "tests")
# Extensions to be considered for requirement links
exts = [".cpp", ".c", ".hpp", ".h", ".rst", ".py"]

DocumentMapping = {
    "PRS_SOMEIP_" : Path(RepoPath, "docs/requirements/AUTOSAR_PRS_SOMEIPProtocol/AUTOSAR_PRS_SOMEIPProtocol.rst"),
    "PRS_SOMEIPSD_" : Path(RepoPath, "docs/requirements/AUTOSAR_PRS_SOMEIPServiceDiscoveryProtocol/AUTOSAR_PRS_SOMEIPServiceDiscoveryProtocol.rst")
}

def get_linked_requirements(folder: str, pattern: str):
    findings = set()
    pathlist = [p for p in Path(folder).rglob('*') if p.suffix in exts]
    for path in pathlist:
        if path.is_file():
            with open(path) as inputFile:
                for line in inputFile:
                    items =  re.findall(pattern, line)
                    findings.update(items)
    return findings


# Get statistics for in-house requirements

sws_cm_in_com = get_linked_requirements(Path(TestsPath, "VRTE_BT"), r"SWS_CM_\d+")
sws_cm_in_com.update(get_linked_requirements(Path(TestsPath, "VRTE_UT"), r"SWS_CM_\d+"))
sws_cm_in_com.update(get_linked_requirements(Path(TestsPath, "VRTE_CT"), r"SWS_CM_\d+"))

prs_someip_in_someip = get_linked_requirements(Path(TestsPath, "BTs_DSOMEIP"), r"PRS_SOMEIPSD_\d+|PRS_SOMEIP_\d+")


# Candidates for delegates requirements

sws_cm_in_someip = get_linked_requirements(Path(TestsPath, "BTs_DSOMEIP"), r"SWS_CM_\d+")
print("SWS_CM_* in SOMEIP: " + str(len(sws_cm_in_someip)))
print(sorted(sws_cm_in_someip))
print()
prs_someip_in_com = get_linked_requirements(Path(TestsPath, "VRTE_BT"), r"PRS_SOMEIPSD_\d+|PRS_SOMEIP_\d+")
prs_someip_in_com.update(get_linked_requirements(Path(TestsPath, "VRTE_UT"), r"PRS_SOMEIPSD_\d+|PRS_SOMEIP_\d+"))
prs_someip_in_com.update(get_linked_requirements(Path(TestsPath, "VRTE_CT"), r"PRS_SOMEIPSD_\d+|PRS_SOMEIP_\d+"))

print("PRS_SOMEIP* in COM: " + str(len(prs_someip_in_com)))
print(sorted(prs_someip_in_com))
print()


# Candidates for cleanup

sws_cm_intersection = sws_cm_in_com.intersection(sws_cm_in_someip)
print("Linked SWS_CM_* already mentioned in COM: " + str(len(sws_cm_intersection)))
print(sorted(sws_cm_intersection))
print()

prs_someip_intersection = prs_someip_in_someip.intersection(prs_someip_in_com)
print("Linked PRS_SOMEIP* already mentioned in SOMEIP: " + str(len(prs_someip_intersection)))
print(sorted(prs_someip_intersection))
print()
