#!/usr/bin/env python3
"""
This script is needed to pretty print the XML output of pytest,
because that is how the xml_create_summary.sh script expects it.
"""

import xml.dom.minidom
import sys


def main(xml_fname):
    """
    Program entrypoint.
    """
    dom = xml.dom.minidom.parse(xml_fname)
    pretty_xml_as_string = dom.toprettyxml()
    print(pretty_xml_as_string)


if __name__ == "__main__":
    main(sys.argv[1])
