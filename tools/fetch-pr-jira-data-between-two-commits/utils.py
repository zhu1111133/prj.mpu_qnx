"""
=============================================================================
                           C O P Y R I G H T
-----------------------------------------------------------------------------
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
-----------------------------------------------------------------------------
               I N I T I A L   A U T H O R   I D E N T I T Y
-----------------------------------------------------------------------------
   Name: Bhushan Pathak
   Department: MS/EDX31-XC
=============================================================================
"""

import csv
import json
import re
from typing import Any, Dict, List, Optional

# Ticket regex: matches PROJ-123 or AB12-345 etc.
TICKET_RE = re.compile(r"([A-Z][A-Z0-9]+-\d+)", re.IGNORECASE)


def extract_ticket_id(branch_name: Optional[str]) -> Optional[str]:
    """
    Extract JIRA ticket id from branch name.
    Returns uppercase ticket id if found AND contains 'MPCGIV', otherwise None.
    """
    if not branch_name:
        return None
    m = TICKET_RE.search(branch_name)
    if not m:
        return None
    ticket_id = m.group(1).upper()

    # Filter: Only return MPCGIV tickets
    if "MPCGIV" in ticket_id:
        return ticket_id
    return None


def dump_json(obj: Dict[Any, Any], path: str) -> None:
    with open(path, "w", encoding="utf-8") as f:
        json.dump(obj, f, indent=2, ensure_ascii=False)


def write_prs_to_csv(path: str, prs: List[Dict[str, Any]]) -> None:
    """Write a list of PR summaries (dicts) to CSV. Keys will be derived from first item."""
    if not prs:
        # write an empty file with no rows
        with open(path, "w", newline="", encoding="utf-8") as f:
            pass
        return
    keys = list(prs[0].keys())
    with open(path, "w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, fieldnames=keys)
        writer.writeheader()
        for row in prs:
            # normalize values to strings where necessary
            flat = {k: ("" if v is None else v) for k, v in row.items()}
            writer.writerow(flat)
