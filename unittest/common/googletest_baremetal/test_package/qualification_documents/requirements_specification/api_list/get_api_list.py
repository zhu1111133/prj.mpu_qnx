# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	get_api_list.py
# Author(s): 	Nguyen Minh Duc (RBVH/EDA15)
# ----------------------------------------------------------------------------

import os
import re
import pandas as pd

regex = r"\b[A-Z_0-9]{2,}(?=\()"
doc_path = "../../../lib/googletest_baremetal/gtest/docs"
md_file_list = [
    "advanced.md",
    "faq.md",
    "gmock_cheat_sheet.md",
    "gmock_cook_book.md",
    "gmock_faq.md",
    "gmock_for_dummies.md",
    "primer.md",
    "quickstart-bazel.md",
    "quickstart-cmake.md",
    "reference/actions.md",
    "reference/assertions.md",
    "reference/matchers.md",
    "reference/mocking.md",
    "reference/testing.md",
]


def getApiFromMd(md_path):
    with open(md_path, "r", encoding="utf8") as md_file:
        tmp = md_file.read()
        api = re.findall(regex, tmp)
    return api


def getApiList(md_list):
    lst = []
    for md in md_list:
        md_path = os.path.join(doc_path, md)
        lst.append(getApiFromMd(md_path))

    flat_list = [item for sublist in lst for item in sublist]
    # remove duplicate APIs
    lst = list(set(flat_list))

    # remove ASSERT_XX and EXPECT_XX
    return filter(lambda api: api.find("_XX") < 0, lst)


def saveApiToCsv(md_list, getFunc, filename="api_file.csv"):
    api_list = getFunc(md_list)
    df = pd.DataFrame(api_list, columns=["Api list"])
    df.to_csv(filename, index=False)


def main():
    saveApiToCsv(md_file_list, getApiList)


if __name__ == "__main__":
    main()
