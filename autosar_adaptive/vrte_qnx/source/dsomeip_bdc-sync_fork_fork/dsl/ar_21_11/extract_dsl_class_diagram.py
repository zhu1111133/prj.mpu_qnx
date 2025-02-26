#!/usr/bin/env python3

import re
from typing import Dict


def filter_comments(line):
    line = line.strip()
    if '//' in line:
        line = line[:line.index('//')]
    return line.strip()


def filter_class_name(class_name: str):
    return class_name[len('ZZ_cl_'):]


def filter_at_name(at_name: str):
    return at_name[len('ZZ_at_'):]


def extract_classes(SOMEIP_ecucfgdsl: str):
    classes = {}
    pat = re.compile('do\s*defineClass\s*\(\s*(\w+)\s*,' # class name
                     '\s*\[([\w\s,]*)\]\s*,'             # superclasses
                     '\s*\[([\w\s,]*)\]\s*\)'            # attributes
                     )
    with open(SOMEIP_ecucfgdsl, 'r') as f:
        content = "".join([filter_comments(line) for line in f.readlines()])
        content = re.search('function\s*initClasses\s*\((.*?)\{(.*?)\}', content).group(2)
        results = re.finditer(pat, content)
        for result in results:
            class_name = filter_class_name(result.group(1).strip())
            superclasses, attributes = ([name.strip() for name in result.group(i).split(',') if name.strip()] for i in range(2,4))
            classes[class_name] = ([filter_class_name(clz) for clz in superclasses],
                                   [filter_at_name(attr) for attr in attributes])
    return classes


def class_attr_puml(clz, attrs):
    result = f'\nclass {clz}' + ' {\n'
    indent = ' ' * 2
    for attr in attrs:
        result += indent + '{field} ' + attr + '\n'
    result += '}\n'
    return result


def class_super_puml(clz, superclasses):
    result = ''
    for superclz in superclasses:
        result += f'{superclz} <|-- {clz}\n'
    return result


def create_puml(classes: Dict):
    result = '@startuml\nleft to right direction\n'
    for (clz, (superclasses, attributes)) in classes.items():
        result += class_attr_puml(clz, attributes)
        result += class_super_puml(clz, superclasses)
    result += '\n@enduml\n'
    return result


def main():
    classes = extract_classes('SOMEIP.ecucfgdsl')
    puml = create_puml(classes)
    print(puml)


if __name__ == "__main__":
    main()
