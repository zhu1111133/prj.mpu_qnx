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

from collections import defaultdict
from typing import Any, Dict, List

from docx import Document
from docx.oxml import OxmlElement
from docx.oxml.ns import qn


def _add_hyperlink(paragraph, text, url):
    """
    Add a hyperlink to a paragraph. Returns the hyperlink element.
    Based on patterns for python-docx since it doesn't expose hyperlink API directly.
    """
    part = paragraph.part
    r_id = part.relate_to(
        url,
        reltype="http://schemas.openxmlformats.org/officeDocument/2006/relationships/hyperlink",
        is_external=True,
    )
    hyperlink = OxmlElement("w:hyperlink")
    hyperlink.set(qn("r:id"), r_id)

    new_run = OxmlElement("w:r")
    rPr = OxmlElement("w:rPr")
    rStyle = OxmlElement("w:rStyle")
    rStyle.set(qn("w:val"), "Hyperlink")
    rPr.append(rStyle)
    new_run.append(rPr)

    text_elem = OxmlElement("w:t")
    text_elem.text = text
    new_run.append(text_elem)

    hyperlink.append(new_run)
    paragraph._p.append(hyperlink)
    return hyperlink


def generate_word_report(prs: List[Dict[str, Any]], output_path: str) -> None:
    """
    Generate a .docx grouped by release_notes.
    Each group will have a 2-column table: Ticket ID (hyperlink) | Title.
    prs: list of pr_summary dicts (as produced by main.py) where pr['jira'] may be None.
    """
    doc = Document()
    doc.add_heading("JIRA Tickets grouped by Release Notes", level=1)

    # Build groups
    groups = defaultdict(list)
    for item in prs:
        jira = item.get("jira")
        if jira:
            key = jira.get("release_notes") or "No Release Notes"
            groups[key].append(jira)
        else:
            # Tickets without jira enrichment - group under 'No Release Notes' with ticket from PR
            ticket = item.get("ticket")
            if ticket:
                groups["No Release Notes"].append(
                    {"key": ticket, "summary": item.get("title"), "url": None}
                )

    # Write each group as table
    for release, tickets in groups.items():
        doc.add_heading(release, level=2)
        table = doc.add_table(rows=1, cols=2)
        hdr = table.rows[0].cells
        hdr[0].text = "Ticket ID"
        hdr[1].text = "Title"

        for t in tickets:
            row = table.add_row().cells
            p = row[0].paragraphs[0]
            ticket_key = t.get("key") or ""
            ticket_url = t.get("url")
            if ticket_url:
                _add_hyperlink(p, ticket_key, ticket_url)
            else:
                p.add_run(ticket_key)
            row[1].text = t.get("summary") or ""
        doc.add_paragraph("")  # spacing

    doc.save(output_path)
