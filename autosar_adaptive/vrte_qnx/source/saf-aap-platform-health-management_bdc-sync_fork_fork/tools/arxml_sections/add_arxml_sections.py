import xml.etree.ElementTree as ET
from pathlib import Path
import argparse

def add_section_comments(input_file : Path, output_file : Path):
    ns='http://autosar.org/schema/r4.0'
    ET.register_namespace('', ns) # Avoids that namespace is printed in saved arxml
    tree = ET.parse(input_file)

    # Fetch parent-child links to add comments to parent elements
    parent_map = {c:p for p in tree.iter() for c in p}

    # Collect all names where section comments shall be added
    commentedElementNames = ['GLOBAL-SUPERVISION', "ALIVE-SUPERVISION", "DEADLINE-SUPERVISION", "LOGICAL-SUPERVISION", \
                             "NO-SUPERVISION", "SUPERVISION-MODE-CONDITION", "SUPERVISION-MODE", "RECOVERY-NOTIFICATION", \
                             "MACHINE"]
    elements = []
    for name in commentedElementNames:
        for elem in tree.iter('{'+ns+'}'+name):
            elements.append(elem)

    # Add section comments before and after the element
    for elem in elements:
        shortName=list(elem)[0].text
        parent = parent_map[elem]
        index = list(parent).index(elem)

        begin_comment=ET.Comment('begin_'+shortName)
        end_comment=ET.Comment('end_'+shortName)

        # Figure out correct indentation for new comment elements
        if index == 0:
            begin_comment.tail = parent.text
        if index == len(list(parent))-1:
            begin_comment.tail = parent.text
            end_comment.tail = elem.tail
            elem.tail = parent.text
        else:
            begin_comment.tail = elem.tail
            end_comment.tail = elem.tail

        parent.insert(index, begin_comment)
        parent.insert(index+2, end_comment)

    # Save as new file
    output_file.parent.mkdir(parents=True, exist_ok=True)
    tree.write(output_file)

    # Prepend comment pointing to the original file, adding comment before root node is not
    # possible via xml.etree classes
    with open(output_file, 'r+') as file:
        lines = file.readlines()
        lines.insert(0, f'<!-- DO NOT MODIFY: THIS FILE IS GENERATED FROM {input_file} -->\n')
        file.seek(0)
        file.writelines(lines)

if __name__ == '__main__':
    my_parser = argparse.ArgumentParser()
    my_parser.add_argument('-i', "--input", action='store',type=Path, required=True, help="Input ARXML file")
    my_parser.add_argument('-o', "--output", action='store',type=Path, required=True, help="Output ARXML file")
    args=my_parser.parse_args()

    add_section_comments(args.input, args.output)