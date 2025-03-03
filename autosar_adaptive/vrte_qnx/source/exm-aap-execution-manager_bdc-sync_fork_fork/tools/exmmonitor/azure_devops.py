#!/usr/bin/env python3
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, ETAS GmbH, 2023. All rights reserved.                                                        *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

"""AzureDevOps Module

This module provides the functionalities to work with AzureDevOps.
"""

import base64
import datetime
import json
import logging
import os
import typing

import requests

from exceptions import AzureRequestFailure


class AzureDevOps:  # pylint: disable=too-many-instance-attributes
    """
    AzureDevOps Class
    Provides utilities to work with Azure DevOps.
    """

    _logger: logging.Logger
    _tfs_collection_uri: str
    _project_id: str
    _project_name: str
    _repo_name: str
    _pr_id: str
    _access_token: str
    _definition_name: str

    def __init__(self):
        """
        Set default values for AzureDevOps process.
        """

        self._logger = logging.getLogger("AzureDevOps")
        self._tfs_collection_uri = os.environ["SYSTEM_TEAMFOUNDATIONCOLLECTIONURI"]
        self._project_id = os.environ["SYSTEM_TEAMPROJECTID"]
        self._project_name = os.environ["SYSTEM_TEAMPROJECT"]
        self._repo_name = os.environ["BUILD_REPOSITORY_NAME"]
        self._pr_id = os.environ["SYSTEM_PULLREQUEST_PULLREQUESTID"]
        self._access_token = os.environ["SYSTEM_ACCESSTOKEN"]
        self._definition_name = os.environ["BUILD_DEFINITIONNAME"]

    @staticmethod
    def _has_access_to_delete_pr(
        latest_published_data: str,
        curr_published_data: str,
        author_name: str,
        curr_author_name: str,
    ):
        """
        Check if the author has access to delete a comment.

        :param latest_published_data: Published data of the latest comment by author.
        :param curr_published_data: Published data of a comment by author.
        :param author_name: Author name who has access.
        :param curr_author_name: Author of a comment.

        :return: True if the author has access to delete a comment, False otherwise.
        """

        return (
            latest_published_data not in curr_published_data
            and author_name in curr_author_name
        )

    def get_access_token(self):
        """
        Get system access token.

        :return: The system access token.
        """

        return self._access_token

    @staticmethod
    def convert_to_base64(string: str):
        """
        Convert a string to base64.

        :param string: A string.

        :return: The base64 format of the string.
        """
        return str(
            base64.b64encode(bytes(":" + string, "ascii")),
            "ascii",
        )

    def post_comment(self, json_data: typing.Dict[str, typing.Any] = None):
        """
        Post a comment to Azure Pull Request.

        :param json_data: JSON body with comment status and content available for Azure requests.

        :return: None
        """

        if json_data is None:
            json_data = {}

        self._logger.info(120 * "-")
        self._logger.info("-------->@post_comment")
        self._logger.info("Posting comment to PR")

        url = f"{self._tfs_collection_uri}{self._project_id}\
            /_apis/git/repositories/{self._repo_name}/pullRequests/{self._pr_id}/threads?api-version=5.1"
        response = requests.post(
            url=url,
            json=json_data,
            headers={"Authorization": f"Bearer {self._access_token}"},
        )
        if response.status_code == 200:
            self._logger.info(
                "Successfully posted PR comment. Response: %s", response.text
            )
        else:
            self._logger.error(
                "Posting PR comment failed with status code: %d and respone: %s",
                response.status_code,
                response.text,
            )

        self._logger.info(120 * "-")

    def get_request(self, url: str = "", identifier: str = None):
        """
        Request data from Azure DevOps.

        :param: url: URL for Azure Requests
        :param: identifier: message for logging a specific request

        :return: json information from azure request response
        """

        authorization = self.convert_to_base64(self._access_token)
        headers = {
            "Accept": "application/json",
            "Authorization": "Basic " + authorization,
        }
        response = requests.get(url=url, headers=headers)
        if response.status_code == 200:
            self._logger.info("Obtaining %s is successful. URL: %s", identifier, url)
        else:
            self._logger.error(
                "Obtaining %s is failed with status code: %d and respone: %s. URL: %s",
                identifier,
                response.status_code,
                response.text,
                url,
            )
            raise AzureRequestFailure()

        return json.loads(response.text)

    def get_build_id(self, branch: str):
        """
        Get the latest build id of a branch.

        :param: branch: name of the branch

        :return: id of the latest build
        """

        url = f"{self._tfs_collection_uri}{self._project_id}\
            /_apis/build/latest/{self._definition_name}?branchName={branch}&api-version=5.0-preview.1"
        build_info = self.get_request(url=url, identifier="build_info")
        return build_info["id"]

    def get_artifact_info(self, build_id: int, name: str):
        """
        Get the artifact info for a specific build.

        :param: build_id: id of the azure build
        :param: name: artifact name

        :return: zure artifact information in json format
        """

        url = f"{self._tfs_collection_uri}{self._project_id}\
            /_apis/build/builds/{build_id}/artifacts?artifactName={name}&api-version=5.1"
        return self.get_request(url=url, identifier="artifact_info")

    def _get_comments_info(self, user_full_name: str):
        """
        Get the list of comments published data and their thread ids
        and all the comment threads.

        :param: user_full_name: author full name

        :return: List[threads], List[thread_ids], List[comments_published_data]
        """

        self._logger.info(
            "Getting the information of comments posted by author: %s...",
            user_full_name,
        )

        url = f"{self._tfs_collection_uri}{self._project_id}\
            /_apis/git/repositories/{self._repo_name}/pullRequests/{self._pr_id}/threads?api-version=5.1"
        pr_info = self.get_request(url=url, identifier="pr_info_to_get_comments")

        threads = pr_info["value"]
        thread_ids = []
        comments_published_data = []
        for thread in threads:
            thread_comments = thread["comments"]
            for comment in thread_comments:
                if user_full_name in comment["author"]["displayName"]:
                    thread_ids.append(thread["id"])
                    comments_published_data.append(comment["publishedDate"])

        self._logger.info(
            "Getting the information of comments posted by author: %s is successful",
            user_full_name,
        )

        return threads, thread_ids, comments_published_data

    def _delete_specific_pr_comment(
        self, thread_id: int, comment_id: int, user_full_name: str
    ):
        """
        Delete a comment on a PR with given comment thread id.

        :param: thread_id: id of the comment thread
        :param: comment_id: id of the comment
        :param: user_full_name: author full name

        :return: None
        """

        authorization = self.convert_to_base64(self._access_token)
        headers = {
            "Accept": "application/json",
            "Authorization": "Basic " + authorization,
        }
        url = f"{self._tfs_collection_uri}{self._project_id}\
            /_apis/git/repositories/{self._repo_name}/pullRequests/{self._pr_id}/threads/{thread_id}/comments/{comment_id}?api-version=7.0"
        response = requests.delete(url=url, headers=headers)
        if response.status_code == 200:
            self._logger.info(
                "Successfully deleted the comments posted by \
                    author: %s with thread_id: %d",
                user_full_name,
                thread_id,
            )
        else:
            self._logger.warning(
                "Deleteing a comment with thread_id: %d is failed \
                    with status code: %d and respone: %s.",
                thread_id,
                response.status_code,
                response.text,
            )

    def delete_pr_comments(self, user_full_name: str):
        """
        Delete all the PR comments by a author except the latest one.

        :param: user_full_name: author full name

        :return: None
        """

        self._logger.info("Delete the comments posted by author: %s...", user_full_name)
        threads, thread_ids, comments_published_data = self._get_comments_info(
            user_full_name=user_full_name
        )

        if len(thread_ids) <= 1:
            self._logger.info(
                "The author: %s has posted only one comment. Skipping the comment deletion",
                user_full_name,
            )
            return

        # sort thread_ids based on published data in reverse order
        comments_published_data = sorted(
            comments_published_data,
            key=lambda published_data: datetime.datetime.strptime(
                published_data, "%Y-%m-%dT%H:%M:%S.%fZ"
            ),
            reverse=True,
        )
        latest_comment_published_data = comments_published_data[0]
        for thread in threads:
            thread_comments = thread["comments"]
            for comment in thread_comments:
                if self._has_access_to_delete_pr(
                    latest_comment_published_data,
                    comment["publishedDate"],
                    user_full_name,
                    comment["author"]["displayName"],
                ):
                    self._delete_specific_pr_comment(
                        thread_id=thread["id"],
                        comment_id=comment["id"],
                        user_full_name=user_full_name,
                    )
