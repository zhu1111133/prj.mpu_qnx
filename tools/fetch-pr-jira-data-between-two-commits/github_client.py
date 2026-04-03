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

from typing import Dict, List

import requests
from tqdm import tqdm


class GitHubClient:
    """GitHub Enterprise client focused on compare + commit->PR lookup with pagination & progress."""

    def __init__(self, base_url: str, token: str, logger=None, timeout: int = 30):
        self.base_url = base_url.rstrip("/")
        self.session = requests.Session()
        self.session.headers.update(
            {
                "Authorization": f"token {token}",
                "Accept": "application/vnd.github+json",
            }
        )
        self.logger = logger
        self.timeout = timeout

    # --------------------------------------------------
    # Helper to construct API URLs
    # --------------------------------------------------
    def _url(self, path: str) -> str:
        # Add /api/v3 if not present (GitHub Enterprise compatibility)
        if "/api/" not in self.base_url:
            return f"{self.base_url}/api/v3{path}"
        return f"{self.base_url}{path}"

    # --------------------------------------------------
    # Compare commits between base and head
    # --------------------------------------------------

    def compare_commits(
        self, owner: str, repo: str, base: str, head: str
    ) -> List[Dict]:
        """
        Compare commits between base..head with pagination, progress bar (per commit),
        and fallback to /commits endpoint if Compare API is truncated.
        """
        commits = []
        page = 1
        data = {}

        print("🔄 Starting commit comparison...")

        with tqdm(
            desc="📥 Fetching commits",
            unit=" commits",
            dynamic_ncols=True,
            colour="cyan",
        ) as pbar:
            while True:
                url = self._url(
                    f"/repos/{owner}/{repo}/compare/{base}...{head}?per_page=100&page={page}"
                )
                r = self.session.get(url, timeout=self.timeout)
                if r.status_code == 404 and page == 1:
                    raise Exception(f"Compare API not available for {owner}/{repo}")
                r.raise_for_status()
                data = r.json()
                chunk = data.get("commits", [])
                commits.extend(chunk)

                # Update tqdm by number of commits fetched this page
                pbar.update(len(chunk))
                pbar.set_postfix({"page": page, "total_fetched": len(commits)})

                # Stop if this is the last page
                if len(chunk) < 100:
                    break

                # Handle truncation case
                if data.get("too_large"):
                    if self.logger:
                        self.logger.warning(
                            "Compare API truncated (too_large=True). Falling back to /commits pagination."
                        )
                    commits = self._get_commits_by_pagination(owner, repo, base, head)
                    break

                page += 1

        if self.logger:
            self.logger.info(f"✅ Total commits fetched: {len(commits)}")

        return commits

    # --------------------------------------------------
    # Fallback: manually paginate commits API
    # --------------------------------------------------
    def _get_commits_by_pagination(
        self, owner: str, repo: str, base: str, head: str
    ) -> List[Dict]:
        """Fallback to /commits endpoint pagination if compare API too_large."""
        all_commits = []
        page = 1
        stop = False
        with tqdm(
            desc="📜 Fallback: fetching commits", ncols=100, colour="yellow"
        ) as pbar:
            while not stop:
                url = self._url(
                    f"/repos/{owner}/{repo}/commits?sha={head}&per_page=100&page={page}"
                )
                r = self.session.get(url, timeout=self.timeout)
                if r.status_code != 200:
                    if self.logger:
                        self.logger.error(
                            f"Commits pagination failed ({r.status_code}) on page {page}"
                        )
                    break
                batch = r.json()
                if not batch:
                    break
                all_commits.extend(batch)
                if any(c.get("sha") == base for c in batch):
                    stop = True
                pbar.set_postfix({"page": page, "total": len(all_commits)})
                pbar.update(1)
                page += 1
        if self.logger:
            self.logger.info(
                f"Fetched {len(all_commits)} commits via fallback pagination."
            )
        return all_commits

    # --------------------------------------------------
    # Get PRs associated with a specific commit
    # --------------------------------------------------
    def get_prs_for_commit(self, owner: str, repo: str, sha: str) -> List[Dict]:
        """Return PRs associated with a commit using the commit->pulls endpoint."""
        url = self._url(f"/repos/{owner}/{repo}/commits/{sha}/pulls")
        headers = {"Accept": "application/vnd.github.groot-preview+json"}
        r = self.session.get(url, headers=headers, timeout=self.timeout)
        if r.status_code == 404:
            if self.logger:
                self.logger.debug(f"Commit->PRs endpoint not available for {sha} (404)")
            return []
        r.raise_for_status()
        return r.json() or []

    # --------------------------------------------------
    # Get full PR details
    # --------------------------------------------------
    def get_full_pr(self, owner: str, repo: str, number: int) -> Dict:
        """Fetch full PR object (for complete metadata)."""
        url = self._url(f"/repos/{owner}/{repo}/pulls/{number}")
        r = self.session.get(url, timeout=self.timeout)
        r.raise_for_status()
        return r.json()

    # --------------------------------------------------
    # High-level: get all PRs merged between two commits
    # --------------------------------------------------
    def prs_between_commits(
        self, owner: str, repo: str, base: str, head: str
    ) -> List[Dict]:
        """Returns deduplicated PRs merged between base..head, with progress feedback."""
        commits = self.compare_commits(owner, repo, base, head)
        pr_map = {}

        with tqdm(
            total=len(commits),
            desc="🔍 Fetching PRs for commits",
            ncols=100,
            colour="green",
        ) as pbar:
            for c in commits:
                sha = c.get("sha")
                if not sha:
                    pbar.update(1)
                    continue
                try:
                    commit_prs = self.get_prs_for_commit(owner, repo, sha)
                except Exception as e:
                    if self.logger:
                        self.logger.warning(f"Failed to fetch PRs for {sha[:8]}: {e}")
                    commit_prs = []

                for pr in commit_prs:
                    num = pr.get("number")
                    if not num:
                        continue
                    if num not in pr_map:
                        try:
                            full_pr = self.get_full_pr(owner, repo, num)
                            pr_map[num] = full_pr
                        except Exception as e:
                            if self.logger:
                                self.logger.warning(
                                    f"Failed to fetch full PR #{num}: {e}"
                                )
                            pr_map[num] = pr
                pbar.update(1)

        if self.logger:
            self.logger.info(f"Total unique PRs found: {len(pr_map)}")
        return list(pr_map.values())
