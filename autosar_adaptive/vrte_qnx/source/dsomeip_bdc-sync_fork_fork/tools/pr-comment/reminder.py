"""
Taken from SEC repository (https://dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-aap-crypto-common?path=/tools/pr-comment/reminder.py)
"""

#!/usr/bin/env python3

import requests
import argparse
import sys


def main():
    parser = argparse.ArgumentParser(description="Post comment to PR.")
    parser.add_argument("-u", "--user", help="azure user(for local testing, not needed in pipeline)", type=str)
    parser.add_argument("-p", "--pat", help="azure PAT", type=str, required=True)
    parser.add_argument("--collection-uri", help="base uri", type=str, required=True)
    parser.add_argument("--project", help="project", type=str, required=True)
    parser.add_argument("--repo", help="repository", type=str, required=True)
    parser.add_argument("--pr-id", help="PR ID", type=str, required=True)
    parser.add_argument(
        "--content-prefix",
        help="prefix for content of comment",
        type=str,
        required=True,
    )
    parser.add_argument("--content", help="content of comment", type=str, required=True)
    args = parser.parse_args()

    url = f"{args.collection_uri}/{args.project}/_apis/git/repositories/{args.repo}/pullRequests/{args.pr_id}/threads?api-version=7.0"
    if args.user is None:
        r = requests.get(
            url=url,
            headers={
                "Authorization": f"Bearer {args.pat}",
            },
        )
    else:
        r = requests.get(
            url=url,
            auth=(args.user, args.pat),
        )
    print("GET:", url)
    print("GET:", r.text)
    if r.status_code != 200:
        print("GET:", r.status_code)
        sys.exit(1)

    data = r.json()

    thread_id = find_thread(data, args.content_prefix)
    if thread_id is None:
        post_thread(args)
    elif thread_id == 0:
        print("nothing to do, comment already there and is active")
    else:
        patch_thread(args, thread_id)


def patch_thread(args, id: int):
    url = f"{args.collection_uri}/{args.project}/_apis/git/repositories/{args.repo}/pullRequests/{args.pr_id}/threads/{id}?api-version=7.0"
    data = {"status": "active"}
    if args.user is None:
        r = requests.patch(
            url=url,
            headers={
                "Content-Type": "application/json",
                "Authorization": f"Bearer {args.pat}",
            },
            json=data,
        )
    else:
        r = requests.patch(
            url=url,
            auth=(args.user, args.pat),
            headers={
                "Content-Type": "application/json",
            },
            json=data,
        )
    print("PATCH:", url)
    print("PATCH:", r.text)
    if r.status_code != 200:
        print("PATCH:", r.status_code)
        sys.exit(1)


def post_thread(args):
    url = f"{args.collection_uri}/{args.project}/_apis/git/repositories/{args.repo}/pullRequests/{args.pr_id}/threads?api-version=7.0"
    data = {
        "comments": [{"content": f"{args.content_prefix}: {args.content}"}],
        "status": "active",
    }
    if args.user is None:
        r = requests.post(
            url=url,
            headers={
                "Content-Type": "application/json",
                "Authorization": f"Bearer {args.pat}",
            },
            json=data,
        )
    else:
        r = requests.post(
            url=url,
            auth=(args.user, args.pat),
            headers={
                "Content-Type": "application/json",
            },
            json=data,
        )
    print("POST:", url)
    print("POST:", r.text)
    if r.status_code != 200:
        print("POST:", r.status_code)
        sys.exit(1)


# get thread id, returns None=if not found, 0=if found and active, otherwise return the id
def find_thread(data, needle: str) -> int:
    if data["count"] == 0:
        return None
    for thread in data["value"]:
        if thread["isDeleted"] is True:
            continue
        for comment in thread["comments"]:
            if comment.get('isDeleted', False) is True:
                continue
            if comment["content"].startswith(needle):
                if thread["status"] == "active":
                    return 0
                else:
                    return thread["id"]
    return None


if __name__ == "__main__":
    main()
