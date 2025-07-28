#!/usr/bin/env python
# Copyright 2022 DENSO Corporation. All rights reserved.

import logging
import os
import shutil
import sys
import re
from pathlib import Path
import subprocess
from typing import List
from xml.etree.ElementInclude import include


logger = logging.getLogger(__name__)


def vrte_fs_dsl_test(
    dslpath: Path,
    arxmls: List[Path],
    working_dir = None,
    expectedresults: Path = None,
    overwrite: bool = False,
    check_output: bool = True,
    include_pattern = [ 'someip*flatcfg.json' ]):

    logger.info(f"Run function cluster dsl file {str(dslpath)}")
    lcfc = dslpath.stem.lower()
    vrte_fs = Path(os.environ["TB_VRTE_FS_PROCESSOR_CLI_HOME"])/"vrte_fs"
    if working_dir is None:
        working_dir = Path()/"tests/studioartifacts/dsls/_studioartifacts"/lcfc

    shutil.rmtree(working_dir, ignore_errors=True)
    outfolder = working_dir
    outfolder.mkdir(parents=True)

    arxml_options = []
    for arxml in arxmls:
        arxml_options.append("-i")
        arxml_options.append(arxml)
        logger.info(arxml)

    exec = [
        vrte_fs, "-d",
        ]+arxml_options+[
        "-vl", outfolder/f"{lcfc}.log",
        "flatbuffers",
            "-dsl", dslpath,
            "-o", outfolder,
    ]

    subprocess.check_output(exec)

    # overwrite expected results folder
    if overwrite:
        _overwrite(outfolder, expectedresults)

    if check_output:
        # compare result and expected folder
        return _compareFolder(outfolder, expectedresults, include_pattern)

    return True


def _compareFolder(outfolder: Path, expectedresults: Path, include_pattern):
    out_files = []
    exp_files = []
    for pat in include_pattern:
        out_files += [os.path.relpath(f,outfolder) for f in outfolder.glob(pat) if f.is_file()]
        exp_files += [os.path.relpath(f,expectedresults) for f in expectedresults.glob(pat) if f.is_file()]
    errcnt = 0
    for off in out_files:
        assert off in exp_files
        if off not in exp_files:
            logger.warning(f"file {off} generated but not expected",file=sys.stderr)
    for erf in exp_files:
        assert erf in out_files
    for off in out_files:
        if off in exp_files:
            assert _compareFile(os.path.join(outfolder,off),os.path.join(expectedresults,off))
    return True


def _overwrite(outfolder : Path, expectedresults : Path):
    if outfolder.exists():
        if expectedresults.exists():
            try:
                shutil.rmtree(expectedresults)
            except OSError as e:
                print("ERROR ** rm tree %s - %s." % (e.filename, e.strerror),file=sys.stderr)
        print(f"INFO ** overwrite expected {expectedresults} by {outfolder}")
        try:
            shutil.copytree(outfolder, expectedresults)
        except OSError as e:
            if e.strerror != None:
                print("ERROR ** copy tree %s - %s." % (e.filename, e.strerror),file=sys.stderr)


def _compareFile(offp:str, erfp:str):
    exp_file_stat = os.stat(erfp)
    if exp_file_stat.st_size == 0:
        return True
    errcnt = 0
    offile = open(offp, 'r',encoding='utf-8')
    oflines = [_filter(l) for l in offile.readlines() if (not (l.strip().__eq__("")))]
    erfile = open(erfp, 'r',encoding='utf-8')
    erlines = [_filter(l) for l in erfile.readlines() if (not (l.strip().__eq__("")))]
    if offp.endswith(".log"):
        ofunorderedresultlines =  set(oflines) - set(erlines)
        erunorderedresultlines =  set(erlines) - set(oflines)
        if ((len(ofunorderedresultlines) > 0) or (len(erunorderedresultlines) > 0)):
            print(f"INFO ** result   : {offp}")
            print(f"INFO ** expected : {erfp}")
            for l in ofunorderedresultlines:
                print(f"ERROR ** unexpected log line {l}",file=sys.stderr)
                errcnt += 1
            for l in erunorderedresultlines:
                print(f"ERROR ** missing log line {l}",file=sys.stderr)
                errcnt += 1
    else:
        lof = len(oflines)
        ler = len(erlines)
        l = max(lof,ler)
        for linenr in range(l):
            oftext = oflines[linenr] if linenr < lof else ""
            ertext = erlines[linenr] if linenr < ler else ""
            if not oftext.__eq__(ertext):
                if errcnt < 5 :
                    print(f"ERROR ** difference in file {offp}")
                    print(f"ERROR ** > line {ertext} ",file=sys.stderr)
                    print(f"ERROR ** < line {oftext} ",file=sys.stderr)
                errcnt += 1

    return errcnt == 0


def _filter(line):
    stripped = line.strip()
    stripped = re.sub(r'\d{4}-\d{2}-\d{2}\s+\d{2}:\d{2}:\d{2}','1970-01-01 00:00:00',stripped)
    return stripped
