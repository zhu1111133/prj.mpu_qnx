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

from typing import Any, Dict, Optional

import requests
from custom_logger import get_logger

logger = get_logger(__name__)


class JiraClient:
    """JIRA client that supports either:
    - Bearer token only: pass token and omit user (preferred), or
    - Basic auth: pass user and token (username + token used as basic auth).
    """

    def __init__(
        self,
        base_url: str,
        token: str,
        user: Optional[str] = None,
        logger=None,
        timeout: int = 30,
    ):
        self.base_url = base_url.rstrip("/")
        self.token = token
        self.user = user
        self.timeout = timeout
        self.logger = logger or logger
        self.session = requests.Session()
        # Use Bearer token if user is not provided
        if not user:
            self.session.headers.update(
                {"Authorization": f"Bearer {self.token}", "Accept": "application/json"}
            )
        else:
            # requests will do Basic auth header for us
            self.session.auth = (user, token)
            self.session.headers.update({"Accept": "application/json"})

    def get_issue(self, ticket_id: str) -> Optional[Dict[str, Any]]:
        """
        Fetch the JIRA issue and return a compact dict.
        Only processes tickets containing 'MPCGIV' in the ticket ID.
        IMPORTANT: On 401/403/404 we return None (do not raise) so caller can include PRs even if Jira info
        isn't available or permitted. Non-MPCGIV tickets also return None.
        """
        # Filter: Only process MPCGIV tickets
        if "MPCGIV" not in ticket_id:
            if self.logger:
                self.logger.info(f"Filtering out non-MPCGIV ticket: {ticket_id}")
            return None

        url = f"{self.base_url}/rest/api/2/issue/{ticket_id}"
        if self.logger:
            self.logger.debug(
                f"Requesting JIRA issue at {url} (user provided: {'yes' if self.user else 'no'})"
            )
        try:
            r = self.session.get(url, timeout=self.timeout)
        except Exception as e:
            if self.logger:
                self.logger.error(
                    "Error while requesting JIRA issue %s: %s", ticket_id, e
                )
            return None

        # Not found -> treat as absent
        if r.status_code == 404:
            if self.logger:
                self.logger.debug("JIRA issue %s not found (404).", ticket_id)
            return None

        # Unauthorized / Forbidden -> log and return None (user asked to skip 403 but keep PRs)
        if r.status_code in (401, 403):
            if self.logger:
                self.logger.warning(
                    "JIRA issue %s returned %s (auth/permission). Skipping enrichment for this ticket.",
                    ticket_id,
                    r.status_code,
                )
            return None

        # Any other non-success -> log and return None to avoid throwing in main loop
        if r.status_code != 200:
            if self.logger:
                self.logger.error(
                    "Unexpected JIRA response %s for %s: %s",
                    r.status_code,
                    ticket_id,
                    r.text[:300],
                )
            return None

        data = r.json()
        fields = data.get("fields", {}) or {}

        # Release notes field may vary across installations. We try a few common patterns:
        # - If it's a customfield that returns an array with objects containing 'value'
        # - If it's a plain string field such as 'release_notes'
        release_notes_val = None
        # Example: customfield stored as list of dicts [{ "value": "Release A" }, ...]
        # Many instances use a specific customfield id — keep your current customfield_27520 mapping too.
        for candidate in (
            fields.get("customfield_27520"),
            fields.get("customfield_12345"),
            fields.get("release_notes"),
            fields.get("customfield_release_notes"),
        ):
            if candidate:
                if isinstance(candidate, list):
                    # try to extract first 'value' or string
                    first = candidate[0]
                    if isinstance(first, dict):
                        release_notes_val = (
                            first.get("value") or first.get("name") or str(first)
                        )
                    else:
                        release_notes_val = str(first)
                else:
                    release_notes_val = str(candidate)
                if release_notes_val:
                    break

        extracted: Dict[str, Any] = {
            "key": data.get("key"),
            "summary": fields.get("summary"),
            "issuetype": (fields.get("issuetype") or {}).get("name"),
            "status": (fields.get("status") or {}).get("name"),
            "assignee": (fields.get("assignee") or {}).get("displayName")
            if fields.get("assignee")
            else None,
            "labels": fields.get("labels"),
            "components": [c.get("name") for c in (fields.get("components") or [])],
            "fixVersions": [v.get("name") for v in (fields.get("fixVersions") or [])],
            "created": fields.get("created"),
            "updated": fields.get("updated"),
            "description": fields.get("description"),
            # normalized release notes
            "release_notes": release_notes_val,
            # URL to open the issue in browser
            "url": f"{self.base_url}/browse/{data.get('key')}"
            if data.get("key")
            else None,
        }
        # Include a small subset of raw fields for debugging if needed
        extracted["raw_fields_subset"] = {
            k: fields.get(k) for k in list(fields.keys())[:10]
        }
        return extracted
