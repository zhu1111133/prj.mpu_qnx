"""Script validates Markdown links based on heading files"""
from os import path, getcwd, walk
from sys import exit as sys_exit
from collections import Counter
import argparse
import re

HEADERS_RE = re.compile(r'^#.*', re.M)
# INLINE_LINK_RE - regular expression that matches all markdown links
# excluding all type of protocols (external links) and remote shares.
# Matching pattern examples:
# ](filename.md)
# ](filename.md#anchor)
# ](#anchor)
# Excluding pattern examples:
# ](https://somelink)
# ](\\shared\folder\path)
INLINE_LINK_RE = re.compile(r'\]\(((?!.*:|\\\\)[^)]*\.md)?(#([^)]*))?\)')


def _parse_arguments():
    parser = argparse.ArgumentParser(
        description="Script validates Markdown links based on heading files")

    parser.add_argument('--dir',
                        default=getcwd(),
                        help='Path to directory with Markdown files')

    return parser.parse_args()


def _heading_as_link(heading):
    return '-'.join(heading.rstrip().split(' ')[1:]).lower()


def _add_broken_link_to_dict(file, link, broken_links):
    if file in broken_links.keys():
        broken_links[file].append(link)
    else:
        broken_links[file] = [link]


def _get_md_files(md_dir):
    md_files = []
    for root, _, files in walk(md_dir):
        for filename in files:
            if filename.endswith(".md"):
                md_files.append(path.join(root, filename))

    return md_files


def _enumerate_duplicated_headings(headings):
    counter = Counter(headings)

    for elt, count in counter.items():
        if count == 1:
            yield elt
        else:
            yield elt
            i = count - 1
            while i:
                yield f'{elt}-{i}'
                i = i - 1


def _get_anchors_from_markdown(context):
    headings_in_file = HEADERS_RE.findall(context)
    transformed_headings = [_heading_as_link(h) for h in headings_in_file]

    return list(_enumerate_duplicated_headings(transformed_headings))


def _get_links_from_markdown(md_text):
    return [match.groups() for match in re.finditer(INLINE_LINK_RE, md_text)]


def _asseble_link(filename, anchor):
    return "{}{}".format(filename if filename else '',
                         anchor if anchor else '')


def _get_broken_links(all_links, all_anchors):
    broken_links = {}
    for file, links in all_links.items():
        for filename_in_link, anchor, heading_in_link in links:
            link = _asseble_link(filename_in_link, anchor)
            if filename_in_link:
                if filename_in_link not in all_anchors.keys():
                    _add_broken_link_to_dict(file, link, broken_links)
                    continue
                if heading_in_link and (heading_in_link
                                        not in all_anchors[filename_in_link]):
                    _add_broken_link_to_dict(file, link, broken_links)
            elif heading_in_link and heading_in_link not in all_anchors[file]:
                _add_broken_link_to_dict(file, link, broken_links)

    return broken_links


def _print_broken_links_and_exit(broken_links):
    exit_code = 0

    if broken_links:
        exit_code = 1
        for file, links in broken_links.items():
            for link in links:
                print(
                    f"{file} - '{link}' target file or anchor does not exist")

    sys_exit(exit_code)


def run():
    """Main function"""
    args = _parse_arguments()

    all_anchors = {}
    all_links = {}

    md_dir = path.normpath(path.abspath(args.dir))

    md_files = _get_md_files(md_dir)

    for md_file in md_files:
        with open(md_file, 'r') as read_file:
            md_text = read_file.read()

        md_filepath = path.relpath(md_file, md_dir)
        all_anchors[md_filepath] = _get_anchors_from_markdown(md_text)

        all_links[md_filepath] = []
        all_links[md_filepath] = _get_links_from_markdown(md_text)

    _print_broken_links_and_exit(_get_broken_links(all_links, all_anchors))


if __name__ == "__main__":
    run()
