"""Script generates HTML anchors based on heading in Markdown files"""
from os import getcwd, walk, path, replace
from sys import exit as sys_exit
import argparse

TMP_FILE_EXTENSION = '.tmp'


def _parse_arguments():
    parser = argparse.ArgumentParser(
        description="Script generates HTML anchors based on heading"
        "in Markdown files")

    parser.add_argument('--dir',
                        default=getcwd(),
                        help='Path to directory with Markdown files')

    parser.add_argument('--apply',
                        default=False,
                        help='Apply changes to files',
                        action='store_true')

    return parser.parse_args()


def _get_md_files(md_dir):
    md_files = []
    for root, _, files in walk(md_dir):
        for filename in files:
            if filename.endswith(".md"):
                md_files.append(path.join(root, filename))

    if not md_files:
        print(f"No Markdown files found in {md_dir}")
        sys_exit(0)

    return md_files


def _replace_original_files(tmp_files):
    for tmp_file in tmp_files:
        original_file = tmp_file.split(TMP_FILE_EXTENSION)[0]

        try:
            replace(tmp_file, original_file)
            print(f"Generated anchors for {original_file}")
        except OSError as exception:
            print(f"Unable to replace original file {original_file}")
            print(exception)
            sys_exit(1)


def _compose_link_from_heading(line):
    # Split line by spaces and remove trailing line separator.
    # Return string in lowercase joined with '-', without leading '#'
    heading_text = line.rstrip().split(' ')

    return '-'.join(heading_text[1:]).lower()


def _create_tmp_files_with_links(files, apply):
    tmp_files = []
    for file in files:
        tmp_file = f"{file}{TMP_FILE_EXTENSION}"
        with open(file, 'r') as read_file:
            with open(tmp_file, 'w') as write_file:
                tmp_files.append(tmp_file)

                line_with_link = False
                headings_in_file = []
                for i, line in enumerate(read_file, 1):
                    if line.startswith('<a'):
                        line_with_link = True
                        continue
                    if line.startswith('#') and i != 1:
                        link_name = _compose_link_from_heading(line)

                        # In case if more then one heading in same file - add
                        # counter to the link
                        link_counter = ''
                        if headings_in_file.count(link_name) > 0:
                            link_counter = '-' + str(
                                headings_in_file.count(link_name))
                        html_link = \
                            f'<a name="{link_name}{link_counter}"></a>\n'

                        lines_to_add = [html_link, '\n', line]
                        write_file.writelines(lines_to_add)
                        headings_in_file.append(link_name)
                    else:
                        if line_with_link:
                            line_with_link = False
                            continue
                        write_file.write(line)

        if not apply:
            print(f"Created {tmp_file}")

    return tmp_files


def run():
    """Main function"""
    args = _parse_arguments()

    tmp_files = _create_tmp_files_with_links(_get_md_files(args.dir),
                                             args.apply)

    if args.apply:
        _replace_original_files(tmp_files)


if __name__ == "__main__":
    run()
