from lxml import etree
from json import dumps
from typing import Optional
import os


def get_test_reports() -> list:
    return [
        f"_test_reports/_bt_reports/{file}"
        for file in os.listdir("_test_reports/_bt_reports/")
        if file.endswith("xml") and file.startswith("IT_")
    ]


def extract_timing(file: str) -> Optional[float]:
    tree = etree.parse(file)
    result = tree.xpath("/testsuites/testsuite/@time")
    return float(result[0]) if len(result) > 0 else None  # should not happen!


def sorted_by_values(dict1: dict) -> dict:
    return dict(sorted(dict1.items(), key=lambda item: item[1], reverse=True))


def print_result() -> None:
    reports = get_test_reports()
    timings = [extract_timing(file) for file in reports]
    d = {
        "xfailed": 
            sorted_by_values({
                key.split("/")[2]: value
                for key, value in zip(reports, timings)
                if key.endswith("xfailxml")
            }),
        "others": 
            sorted_by_values({
                key.split("/")[2]: value
                for key, value in zip(reports, timings)
                if not key.endswith("xfailxml")
            })
    }
    d["summary"] =  {
            "total time elapsed": sum(timings),
            "xfail tests": len(d["xfailed"].keys()),
            "regular tests": len(d["others"].keys())
        }
    json_content = dumps(d, indent=7)
    print(json_content)


if __name__ == "__main__":
    print_result()
