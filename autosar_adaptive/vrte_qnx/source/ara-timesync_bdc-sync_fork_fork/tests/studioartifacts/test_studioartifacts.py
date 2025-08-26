#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

import os
import re
import shutil
import subprocess
import sys
import typing
from pathlib import Path


def vrte_fs_dsl_test(
    fc: str,
    dslpath: Path,
    expectedresults: Path,
    arxmls: typing.List[Path],
    overwrite: bool = False,
):
    print(f"INFO ** Run function cluster dsl file {str(dslpath)}")
    lcfc = dslpath.stem.lower()
    vrte_fs = Path(os.environ["VRTEB_FS_PROCESSOR_CLI_HOME"]) / "vrte_fs"
    working_dir = Path() / "_studioartifacts" / lcfc

    outfolder = working_dir

    if not outfolder.exists():
        outfolder.mkdir(parents=True)

    arxml_options = []
    for arxml in arxmls:
        arxml_options.append("-i")
        arxml_options.append(arxml)

    exec = (
        [
            vrte_fs,
            "-nocache",
            "-d",
        ]
        + arxml_options
        + [
            "-vl",
            outfolder / f"{lcfc}.log",
            "flatbuffers",
            "-dsl",
            dslpath,
            "-o",
            outfolder,
        ]
    )

    subprocess.run(exec)

    # overwrite expected results folder
    if overwrite:
        _overwrite(outfolder, expectedresults)

    # compare result and expected folder
    return _compareFolder(outfolder, expectedresults)


def _compareFolder(outfolder: Path, expectedresults: Path):
    offiles = [
        os.path.relpath(f, outfolder) for f in outfolder.glob("**/*") if f.is_file()
    ]
    erfiles = [
        os.path.relpath(f, expectedresults)
        for f in expectedresults.glob("**/*")
        if f.is_file()
    ]

    errcnt = 0

    for off in offiles:
        if off not in erfiles:
            print(f"ERROR ** file {off} generated but not expected", file=sys.stderr)
            errcnt += 1
    for erf in erfiles:
        if erf not in offiles:
            print(f"ERROR ** file {erf} expected but not generated", file=sys.stderr)
            errcnt += 1
    for off in offiles:
        if off in erfiles:
            if not _compareFile(
                os.path.join(outfolder, off), os.path.join(expectedresults, off)
            ):
                errcnt += 1

    return errcnt == 0


def _overwrite(outfolder: Path, expectedresults: Path):
    if outfolder.exists():
        if expectedresults.exists():
            try:
                shutil.rmtree(expectedresults)
            except OSError as e:
                print(
                    "ERROR ** rm tree %s - %s." % (e.filename, e.strerror),
                    file=sys.stderr,
                )
        print(f"INFO ** overwrite expected {expectedresults} by {outfolder}")
        try:
            shutil.copytree(outfolder, expectedresults)
        except OSError as e:
            if e.strerror != None:
                print(
                    "ERROR ** copy tree %s - %s." % (e.filename, e.strerror),
                    file=sys.stderr,
                )


def _compareFile(offp: str, erfp: str):
    if offp.endswith("_coverage.json"):
        return True

    errcnt = 0

    offile = open(offp, "r", encoding="utf-8")
    oflines = [_filter(l) for l in offile.readlines() if (not (l.strip().__eq__("")))]
    erfile = open(erfp, "r", encoding="utf-8")
    erlines = [_filter(l) for l in erfile.readlines() if (not (l.strip().__eq__("")))]
    if offp.endswith(".log"):
        ofunorderedresultlines = set(oflines) - set(erlines)
        erunorderedresultlines = set(erlines) - set(oflines)
        if (len(ofunorderedresultlines) > 0) or (len(erunorderedresultlines) > 0):
            print(f"INFO ** result   : {offp}")
            print(f"INFO ** expected : {erfp}")
            for l in ofunorderedresultlines:
                print(f"ERROR ** unexpeced log line {l}", file=sys.stderr)
                errcnt += 1
            for l in erunorderedresultlines:
                print(f"ERROR ** missing log line {l}", file=sys.stderr)
                errcnt += 1
    else:
        lof = len(oflines)
        ler = len(erlines)
        l = max(lof, ler)
        for linenr in range(l):
            oftext = oflines[linenr] if linenr < lof else ""
            ertext = erlines[linenr] if linenr < ler else ""
            if not oftext.__eq__(ertext):
                if errcnt < 5:
                    print(f"ERROR ** difference in file {offp}")
                    print(f"ERROR ** > line {ertext} ", file=sys.stderr)
                    print(f"ERROR ** < line {oftext} ", file=sys.stderr)
                errcnt += 1

    return errcnt == 0


def _filter(line):
    stripped = line.strip()
    stripped = re.sub(
        r"\d\d\d\d-\d\d-\d\d\s+\d\d:\d\d:\d\d", "1970-01-01 00:00:00", stripped
    )
    return stripped
