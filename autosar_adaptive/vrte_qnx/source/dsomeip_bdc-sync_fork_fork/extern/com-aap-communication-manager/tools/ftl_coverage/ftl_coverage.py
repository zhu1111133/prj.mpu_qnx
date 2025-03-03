# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation, 2024. All rights reserved.                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import json
import logging
import sys
from typing import List
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent

logging.basicConfig(
    level=logging.INFO,
    format="%(asctime)s [%(levelname)s] %(message)s",
    handlers=[logging.FileHandler(SCRIPT_DIR / "debug.log"), logging.StreamHandler(sys.stdout)],
)

class FtlCoverage:
    """Class for ftl coverage measurement."""

    def verify(self):
        """This method checks whether the files inside the "generated_cpp" folder contain all ftl elements (if statements,
        switch statements and lists) and prints the missing elements. The number of expected ftl elements is read from
        config.json."""

        with open(SCRIPT_DIR / "config.json") as f:
            data = json.load(f)

        ifs: int = data["ifs"]
        switches: int = data["switches"]
        lists: int = data["lists"]

        missing_ifs: List[int] = list(range(ifs))
        missing_switches: List[int] = list(range(switches))
        missing_lists: List[int] = list(range(lists))

        for file in (f for f in (SCRIPT_DIR / "generated_cpp").rglob("*") if f.is_file()):
            with open(file) as f:
                content: str = f.read()
                for i in missing_ifs:
                    if "if_" + str(i) + "_" in content:
                        missing_ifs[i] = -1
                for i in missing_switches:
                    if "switch_" + str(i) + "_" in content:
                        missing_switches[i] = -1
                for i in missing_lists:
                    if "list_" + str(i) + "_" in content:
                        missing_lists[i] = -1

        missing_ifs: List[int] = list(filter(lambda a: a != -1, missing_ifs))
        missing_switches: List[int] = list(filter(lambda a: a != -1, missing_switches))
        missing_lists: List[int] = list(filter(lambda a: a != -1, missing_lists))

        logging.info(
            "Missing if statement id´s %s, total: %d", missing_ifs, len(missing_ifs)
        )
        logging.info(
            "Missing switch statement id´s %s, total: %d",
            missing_switches,
            len(missing_switches),
        )
        logging.info(
            "Missing list id´s %s, total: %d", missing_lists, len(missing_lists)
        )


if __name__ == "__main__":
    FtlCoverage().verify()
