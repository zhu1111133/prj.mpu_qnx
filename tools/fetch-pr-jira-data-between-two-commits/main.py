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

"""
CLI entrypoint.

Run:
  python -m pr_fetcher.main <github_url> <owner> <repo> <source_commit> <destination_commit> <output_file> \
    --github-token GHTOKEN [--jira-url JIRA --jira-token TOKEN] [--jira-user USER]

Behavior changes:
 - captures source and destination branches for each PR
 - does not drop PRs when Jira returns 403/401; Jira enrichment will be None
 - writes JSON, CSV and a grouped-by-release-notes Word (.docx) report
"""

import argparse
import concurrent.futures
import os
import sys
from typing import Any, Dict, List, Optional

from custom_logger import get_logger
from github_client import GitHubClient
from jira_client import JiraClient
from utils import dump_json, extract_ticket_id, write_prs_to_csv

# word_report is a small helper to build the .docx grouped-by-release-notes
from word_report import generate_word_report


def build_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(
        description="Fetch PRs between two commits or tags and enrich with JIRA (optimized)"
    )
    p.add_argument(
        "--github-url",
        required=True,
        help="Base URL for GitHub Enterprise (e.g. https://github.example.com)",
    )
    p.add_argument("--owner", required=True, help="Repo owner or organization")
    p.add_argument("--repo", required=True, help="Repository name")
    p.add_argument("--source-commit", help="Source commit SHA (older)")
    p.add_argument("--destination-commit", help="Destination commit SHA (newer)")
    p.add_argument("--source-tag", help="Source tag name (older)")
    p.add_argument("--destination-tag", help="Destination tag name (newer)")
    p.add_argument(
        "--output-file",
        required=True,
        help="Path to write output JSON (also writes CSV at same path with .csv and .docx)",
    )
    p.add_argument("--github-token", help="GitHub token (or set GITHUB_TOKEN env)")
    p.add_argument(
        "--jira-url", help="Base URL for JIRA (e.g. https://jira.example.com)"
    )
    p.add_argument(
        "--jira-token", help="JIRA token (used as Bearer if --jira-user not set)"
    )
    p.add_argument(
        "--jira-user",
        help="JIRA username (if provided, script will use Basic auth with (user, token))",
    )
    p.add_argument("--log-level", default="INFO", help="Logging level")
    return p


def resolve_tag_to_commit(github: GitHubClient, owner: str, repo: str, tag: str) -> str:
    """Resolve a tag name to its commit SHA."""
    url = github._url(f"/repos/{owner}/{repo}/git/refs/tags/{tag}")
    r = github.session.get(url, timeout=github.timeout)
    r.raise_for_status()
    data = r.json()
    obj = data.get("object", {})
    if obj.get("type") == "commit":
        return obj.get("sha")
    elif obj.get("type") == "tag":
        tag_url = github._url(f"/repos/{owner}/{repo}/git/tags/{obj.get('sha')}")
        tag_r = github.session.get(tag_url, timeout=github.timeout)
        tag_r.raise_for_status()
        tag_data = tag_r.json()
        return tag_data.get("object", {}).get("sha")
    else:
        raise Exception(f"Unknown tag object type for tag {tag}: {obj}")


def fetch_prs_for_commits_parallel(github, owner, repo, commits, logger):
    pr_map = {}
    total = len(commits)
    logger.info(f"Starting parallel PR fetch for {total} commits...")

    def fetch_for_commit(sha):
        try:
            logger.debug(f"Fetching PRs for commit {sha[:8]}...")
            prs = github.get_prs_for_commit(owner, repo, sha)
            logger.debug(f"Found {len(prs)} PR(s) for commit {sha[:8]}")
            return sha, prs
        except Exception as e:
            logger.warning(f"Failed to fetch PRs for commit {sha[:8]}: {e}")
            return sha, []

    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as executor:
        future_to_sha = {
            executor.submit(fetch_for_commit, c.get("sha")): c.get("sha")
            for c in commits
            if c.get("sha")
        }
        completed = 0
        for future in concurrent.futures.as_completed(future_to_sha):
            sha, commit_prs = future.result()
            completed += 1
            if completed % 20 == 0 or completed == total:
                logger.info(f"Processed {completed}/{total} commits...")
            for pr in commit_prs:
                num = pr.get("number")
                if num and num not in pr_map:
                    pr_map[num] = pr

    logger.info(f"Parallel PR fetch complete. Found {len(pr_map)} unique PRs.")
    return list(pr_map.values())


def main(argv: Optional[List[str]] = None):
    args = build_parser().parse_args(argv)
    logger = get_logger("pr_fetcher")
    logger.setLevel(args.log_level.upper())

    gh_token = args.github_token or os.environ.get("GITHUB_TOKEN")
    if not gh_token:
        logger.error(
            "GitHub token must be provided via --github-token or GITHUB_TOKEN env"
        )
        sys.exit(1)

    github = GitHubClient(args.github_url, gh_token, logger=logger)

    # Prefer tags if both tags and commits are given
    if args.source_tag and args.destination_tag:
        try:
            source_commit = resolve_tag_to_commit(
                github, args.owner, args.repo, args.source_tag
            )
            destination_commit = resolve_tag_to_commit(
                github, args.owner, args.repo, args.destination_tag
            )
            logger.info(
                f"Resolved tags: {args.source_tag} -> {source_commit}, {args.destination_tag} -> {destination_commit}"
            )
        except Exception as e:
            logger.error(f"Failed to resolve tags to commits: {e}")
            sys.exit(2)
    elif args.source_commit and args.destination_commit:
        source_commit = args.source_commit
        destination_commit = args.destination_commit
    else:
        logger.error(
            "You must provide either both --source-tag and --destination-tag, or both --source-commit and --destination-commit."
        )
        sys.exit(2)

    try:
        commits = github.compare_commits(
            args.owner, args.repo, source_commit, destination_commit
        )
        prs = fetch_prs_for_commits_parallel(
            github, args.owner, args.repo, commits, logger
        )
    except Exception as e:
        logger.exception("Failed to identify PRs between commits: %s", e)
        sys.exit(2)

    logger.info("Identified %d PRs", len(prs))

    # Setup JIRA client if token provided (can be bearer if user omitted)
    jira_client: Optional[JiraClient] = None
    jira_token = args.jira_token or os.environ.get("JIRA_TOKEN")
    if args.jira_url and jira_token:
        jira_client = JiraClient(
            args.jira_url, jira_token, user=args.jira_user, logger=logger
        )
    elif any([args.jira_url, args.jira_user, jira_token]):
        logger.warning("Incomplete JIRA credentials provided; skipping JIRA enrichment")

    results: List[Dict[str, Any]] = []
    for pr in sorted(prs, key=lambda x: x.get("number", 0)):
        head = pr.get("head") or {}
        base = pr.get("base") or {}
        source_branch = head.get("ref")
        destination_branch = base.get("ref")
        ticket = extract_ticket_id(source_branch or "")

        # Skip PRs without MPCGIV tickets
        if not ticket:
            logger.debug(
                f"Skipping PR #{pr.get('number')} - no MPCGIV ticket in branch: {source_branch}"
            )
            continue

        pr_summary: Dict[str, Any] = {
            "number": pr.get("number"),
            "title": pr.get("title"),
            "merge_commit_sha": pr.get("merge_commit_sha"),
            "merged_at": pr.get("merged_at"),
            "url": pr.get("html_url") or pr.get("url"),
            "source_branch": source_branch,
            "destination_branch": destination_branch,
            "ticket": ticket,
            "jira": None,
        }
        if ticket and jira_client:
            try:
                issue = jira_client.get_issue(ticket)
                pr_summary["jira"] = issue
            except Exception as e:
                logger.exception("Failed fetching JIRA %s: %s", ticket, e)
                pr_summary["jira_error"] = str(e)
        results.append(pr_summary)

    out = {
        "github": {
            "owner": args.owner,
            "repo": args.repo,
            "source_commit": source_commit,
            "destination_commit": destination_commit,
        },
        "prs": results,
    }
    dump_json(out, args.output_file)
    logger.info("Wrote JSON to %s", args.output_file)

    csv_rows: List[Dict[str, Any]] = []
    for item in results:
        jira = item.get("jira") or {}
        csv_rows.append(
            {
                "number": item.get("number"),
                "title": item.get("title"),
                "merge_commit_sha": item.get("merge_commit_sha"),
                "merged_at": item.get("merged_at"),
                "url": item.get("url"),
                "source_branch": item.get("source_branch"),
                "destination_branch": item.get("destination_branch"),
                "ticket": item.get("ticket"),
                "jira_summary": jira.get("summary") if jira else None,
                "jira_status": jira.get("status") if jira else None,
                "jira_assignee": jira.get("assignee") if jira else None,
                "release_notes": jira.get("release_notes") if jira else None,
            }
        )
    csv_path = args.output_file.rsplit(".", 1)[0] + ".csv"
    write_prs_to_csv(csv_path, csv_rows)
    logger.info("Wrote CSV to %s", csv_path)

    try:
        docx_path = args.output_file.rsplit(".", 1)[0] + ".docx"
        generate_word_report(results, docx_path)
        logger.info("Wrote Word report to %s", docx_path)
    except Exception as e:
        logger.exception("Failed to generate Word report: %s", e)


if __name__ == "__main__":
    main()
