#!/bin/python3.8
'''
copyright (c) 2023 Robert Bosch GmbH. All rights reserved.

This script generates gmock files for given c++ header files.
It takes a specific file or folder as input.
'''
import os
import sys
import copy
import datetime
import re
import glob
from argparse import ArgumentParser
from clang.cindex import Index
from clang.cindex import TranslationUnit
from clang.cindex import CursorKind
from clang.cindex import AccessSpecifier
from clang.cindex import Config

if sys.version_info < (3, 0):
    import __builtin__
    def str(object, unused = None):
        return __builtin__.str(object)

    def bytes(object, unused = None):
        return __builtin__.bytes(object)

class Constructor:
    '''Handles generation of mocks for constructor declarations'''
    def __init__(self, name, args, var_name) -> None:
        self.name = name
        self.args = args
        self.var_name = var_name

    def to_string(self, class_name = "", gap = '    '):
        '''generates mock string for a constructor declarations'''
        mock = []
        mock.append(gap)
        mock.append(
            "Mock%(name)s(%(args)s) : %(name)s( %(var)s )\n%(gap)s{\n%(gap)s}" % {
            'name' : self.name,
            'args' : self.args,
            'var' : self.var_name,
            'gap' : gap
        })

        return ''.join(mock)

class Destructor:
    '''Handles generation of mocks for destructor declarations'''
    def __init__(self, name, args, var_name) -> None:
        self.name = name.replace('~', '')
        self.args = args
        self.var_name = var_name

    def to_string(self, class_name = "", gap = '    '):
        '''generates mock string for a destructor declarations'''
        mock = []
        mock.append(gap)
        mock.append(
            "virtual ~Mock%(name)s(%(args)s)\n%(gap)s{\n%(gap)s}" % {
            'name' : self.name,
            'args' : self.args,
            'gap' : gap
        })

        return ''.join(mock)

class Func:
    '''Handles generation of mocks for macro declarations'''
    def __init__(self, result_type, name, args, var_name) -> None:
        self.name = name
        self.args = args
        self.var_name = var_name
        self.result_type = result_type
        self.args_prefix = 'arg'

    def to_string(self, class_name = "", gap = '    '):
        '''generates mock string for a function declarations'''
        mock = []
        mock.append(
            "//%(result_type)s UT%(name)s(%(args)s);\n" % {
            'name' : self.name,
            'args' : self.args,
            'result_type' : self.result_type
        })

        return ''.join(mock)

class Macro:
    '''Handles generation of mocks for macro instantiations'''
    def __init__(self, name, args, var_name) -> None:
        self.name = name
        self.args = args
        self.var_name = var_name

    def to_string(self, class_name, gap = '    '):
        '''generates mock string for a macro instantiations'''
        mock = []
        mock.append(gap)
        mock.append(
            "%(name)s(Mock%(class)s);" % {
            'name' : self.name,
            'class': class_name.split("::")[-1]
        })

        return ''.join(mock)

class MockMethod:
    '''stores all relevant information for one mock method'''
    operators = {
        'operator,'   : 'comma_operator',
        'operator!'   : 'logical_not_operator',
        'operator!='  : 'inequality_operator',
        'operator%'   : 'modulus_operator',
        'operator%='  : 'modulus_assignment_operator',
        'operator&'   : 'address_of_or_bitwise_and_operator',
        'operator&&'  : 'logical_and_operator',
        'operator&='  : 'bitwise_and_assignment_operator',
        'operator()'  : 'function_call_or_cast_operator',
        'operator*'   : 'multiplication_or_dereference_operator',
        'operator*='  : 'multiplication_assignment_operator',
        'operator+'   : 'addition_or_unary_plus_operator',
        'operator++'  : 'increment1_operator',
        'operator+='  : 'addition_assignment_operator',
        'operator-'   : 'subtraction_or_unary_negation_operator',
        'operator--'  : 'decrement1_operator',
        'operator-='  : 'subtraction_assignment_operator',
        'operator->'  : 'member_selection_operator',
        'operator->*' : 'pointer_to_member_selection_operator',
        'operator/'   : 'division_operator',
        'operator/='  : 'division_assignment_operator',
        'operator<'   : 'less_than_operator',
        'operator<<'  : 'left_shift_operator',
        'operator<<=' : 'left_shift_assignment_operator',
        'operator<='  : 'less_than_or_equal_to_operator',
        'operator='   : 'assignment_operator',
        'operator=='  : 'equality_operator',
        'operator>'   : 'greater_than_operator',
        'operator>='  : 'greater_than_or_equal_to_operator',
        'operator>>'  : 'right_shift_operator',
        'operator>>=' : 'right_shift_assignment_operator',
        'operator[]'  : 'array_subscript_operator',
        'operator^'   : 'exclusive_or_operator',
        'operator^='  : 'exclusive_or_assignment_operator',
        'operator|'   : 'bitwise_inclusive_or_operator',
        'operator|='  : 'bitwise_inclusive_or_assignment_operator',
        'operator||'  : 'logical_or_operator',
        'operator~'   : 'complement_operator'
    }

    def __init__(self, result_type, name, syntax, is_const, is_template,
                    args_size, args, args_prefix = 'arg'):
        self.result_type = result_type.replace("static", '').replace("constexpr", '')
        self.name = name
        self.is_const = is_const
        self.syntax = syntax
        self.is_template = is_template
        self.args_size = args_size
        self.args = args
        self.args_prefix = args_prefix

    def __named_args(self):
        result = []
        for i in range(self.args_size):
            result.append(self.args_prefix + str(i))
        return ', '.join(result)

    def __named_args_with_types(self):
        if self.args == '':
            return ''
        result = []
        in_type = False
        i = 0
        for arg in self.args:
            if arg in ['<', '(']:
                in_type = True
            elif arg in ['>', ')']:
                in_type = False
            if not in_type and arg == ',':
                result.append(' ' + self.args_prefix + str(i))
                i+=1
            result.append(arg)
        result.append(' ' + self.args_prefix + str(i))
        return ''.join(result)

    def to_string(self, class_name = "", gap = '    '):
        '''Generates the mock function for a given class function'''
        mock = []
        name = self.name
        if self.name in self.operators:
            mock.append(gap)
            mock.append(
                "virtual %(result_type)s %(name)s(%(args)s) %(const)s{ %(return)s %(body)s; }\n" % {
                    'result_type' : self.result_type,
                    'name' : self.name,
                    'args' : self.__named_args_with_types(),
                    'const' : self.is_const and 'const ' or '',
                    'return' : self.result_type.strip() != 'void' and 'return' or '',
                    'body' : self.operators[self.name] + "(" + self.__named_args() + ")"
                }
            )
            name = self.operators[self.name]

        mock.append(gap)
        # use old gmock syntax
        if self.syntax == "old":
            mock.append(
                "MOCK_%(const)sMETHOD%(nr)s%(template)s(%(name)s, %(result_type)s(%(args)s));" % {
                'const' : self.is_const and 'CONST_' or '',
                'nr' : self.args_size,
                'template' : self.is_template and '_T' or '',
                'name' : name,
                'result_type' : self.result_type,
                'args' : ", ".join(self.args)
            })

        # use new gmock syntax
        elif self.syntax == "new":
            args = [a if not "," in a else "(" + a + ")" for a in self.args ]
            mock.append(
                "MOCK_METHOD(%(result_type)s, %(name)s, (%(args)s)%(const)s);" % {
                'const' : self.is_const and ', (const)' or '',
                'name' : name,
                'result_type' : self.result_type if not "," in self.result_type else "(" + self.result_type + ")",
                'args' : ", ".join(args)
            })

        return ''.join(mock)

class MockGenerator:
    '''Parses ast of the c++ header file and extracts all relevant information'''
    def __is_template_class(self, expr):
        return '<' in expr

    def __get_result_type(self, tokens, name):
        result_type = []
        for token in tokens:
            if token in [name, 'operator']:
                break
            if token not in ['virtual', 'inline', 'volatile']:
                result_type.append(token)
            if token in ['const', 'volatile']:
                result_type.append(' ')
        return ''.join(result_type)

    def __pretty_template(self, expr):
        first = False
        typename = []
        typenames = []
        for token in expr.split("::")[-1]:
            if token == '<':
                first = True
            elif token == ',':
                typenames.append(''.join(typename))
                typename = []
            elif token == '>':
                typenames.append(''.join(typename))
                typename = []
            elif token == ' ':
                continue
            elif first:
                typename.append(token)

        result = []
        template_string = ""
        if len(typenames) > 0:
            for type_name in typenames:
                result.append("typename " + str(type_name))
            template_string = "template<" + ', '.join(result) + ">\n"

        return template_string

    def __pretty_mock_methods(self, mock_methods, expr):
        result = []
        for mock in mock_methods:
            result.append(mock.to_string(expr))
        return '\n'.join(result)

    def __pretty_namespaces_begin(self, expr):
        result = []
        for namespace in expr.split("::")[0 : -1]:
            result.append("namespace " + namespace + " {")
        return '\n'.join(result)

    def __pretty_namespaces_end(self, expr):
        result = []
        for namespace in expr.split("::")[0 : -1]:
            result.append("} // namespace " + namespace)
        result.reverse()
        return '\n'.join(result)

    def __get_interface(self, expr):
        result = []
        ignore = False
        for token in expr.split("::")[-1]:
            if token == '<':
                ignore = True
            if not ignore:
                result.append(token)
            if token == '>':
                ignore = False
        return ''.join(result)

    def __get_mock_methods(self, node, mock_methods, expr = ""):
        '''go recursively through all child nodes to recieve all functions etc. of each class'''
        name = str(node.displayname)
        # get macros within a class
        if (node.kind == CursorKind.MACRO_INSTANTIATION and
            hasattr(node, 'location') and
            hasattr(node.location, 'file')
            and hasattr(node.location.file, 'name')):

            file = str(node.location.file.name)
            spelling = str(node.spelling)
            self.macro_line.append(node.location.line)
            arguments = []
            argument_str = []

            # possible future extention in order to get the macro arguments
            #for a in node.get_arguments():
            #    arguments.append(a.displayname)
            #    argument_str.append(a.type.spelling + " " + a.displayname)


            if (os.path.realpath(node.location.file.name) in
                (os.path.realpath(p) for p in self.files)):
                spelling = str(node.spelling)
                tokens = [str(token.spelling) for token in node.get_tokens()]
                mock = Macro(
                    spelling,
                    ', '.join(argument_str),
                    ', '.join(arguments)
                )
                self.tmp_macro.setdefault(expr, [file]).append(mock)

                # check if the macro is a singleton
                if re.match(".*SINGLETON.*", spelling):
                    self.is_singleton = True

        # get class method
        if node.kind == CursorKind.CXX_METHOD:
            spelling = str(node.spelling)
            tokens = [str(token.spelling) for token in node.get_tokens()]
            file = str(node.location.file.name)

            if len(tokens) > 0:
                mock = MockMethod(
                             self.__get_result_type(tokens, spelling),
                             spelling,
                             self.syntax,
                             node.is_const_method(),
                             self.__is_template_class(expr),
                             len(list(node.get_arguments())),
                             [n.type.spelling for n in node.get_arguments()]
                        )

                # add mock method to the public, protected or private dictionary
                if node.access_specifier == AccessSpecifier.PUBLIC:
                    self.mock_methods_public.setdefault(expr, [file]).append(mock)
                elif node.access_specifier == AccessSpecifier.PROTECTED:
                    self.mock_methods_protected.setdefault(expr, [file]).append(mock)
                elif node.access_specifier == AccessSpecifier.PRIVATE:
                    self.mock_methods_private.setdefault(expr, [file]).append(mock)

        # get functions that are not included in the class
        elif node.kind == CursorKind.FUNCTION_DECL:
            spelling = str(node.spelling)
            tokens = [str(token.spelling) for token in node.get_tokens()]
            file = str(node.location.file.name)

            # get argument list
            arguments = []
            argument_str = []
            for argument in  node.get_arguments():
                arguments.append(argument.displayname)
                argument_str.append(argument.type.spelling + " " + argument.displayname)

            mock = Func(
                self.__get_result_type(tokens, spelling),
                spelling,
                ', '.join(argument_str),
                ', '.join(arguments)
            )

            self.mock_functions.setdefault(expr + "::" + self.class_name, [file]).append(mock)

        elif node.kind in [CursorKind.CONSTRUCTOR, CursorKind.DESTRUCTOR]:
            spelling = str(node.spelling)
            file = str(node.location.file.name)

            #get argument list
            arguments = []
            argument_str = []
            for argument in  node.get_arguments():
                arguments.append(argument.displayname)
                argument_str.append(argument.type.spelling + " " + argument.displayname)

            constructor = None
            if node.kind == CursorKind.CONSTRUCTOR:
                constructor = Constructor(
                         spelling,
                         ', '.join(argument_str),
                         ', '.join(arguments)
                    )
            elif node.kind == CursorKind.DESTRUCTOR:
                constructor = Destructor(
                         spelling,
                         ', '.join(argument_str),
                         ', '.join(arguments)
                    )

            # add constructor to the corresponding public, private or protected dictionary
            if node.access_specifier == AccessSpecifier.PUBLIC:
                self.mock_methods_public.setdefault(expr, [file]).append(constructor)
            elif node.access_specifier == AccessSpecifier.PRIVATE:
                self.mock_methods_private.setdefault(expr, [file]).append(constructor)
            elif node.access_specifier == AccessSpecifier.PROTECTED:
                self.mock_methods_protected.setdefault(expr, [file]).append(constructor)

        elif node.kind in [CursorKind.CLASS_TEMPLATE, CursorKind.STRUCT_DECL, CursorKind.CLASS_DECL, CursorKind.NAMESPACE]:
            # generate namspace + class string to uniquely identify
            # for each generated mock the correct class (key for the dict)
            expr = expr == "" and name or expr + (name == "" and "" or "::") + name
            if node.kind == CursorKind.CLASS_DECL:
                self.class_name = name

                # assign macro to correct class via the line number
                for key in self.tmp_macro.keys():
                    for i, m in enumerate(self.tmp_macro[key][1:]):
                        if node.location.line < self.macro_line[i]:
                            for e in self.mock_method_macro.keys():
                                if m in self.mock_method_macro[e]:
                                    self.mock_method_macro[e].remove(m)
                            if not expr in self.mock_method_macro.keys():
                                self.mock_method_macro[expr] = [m]
                            else:
                                self.mock_method_macro[expr].append(m)
            if expr.startswith(self.expr):
                for child in node.get_children():
                    self.__get_mock_methods(child, mock_methods, expr)

        else:
            for child in node.get_children():
                # get include guard
                if child.kind == CursorKind.MACRO_DEFINITION:
                    if (hasattr(child, 'location') and hasattr(child.location, 'file') and
                        hasattr(child.location.file, 'name') and
                        os.path.realpath(child.location.file.name) in
                        (os.path.realpath(p) for p in self.files)):
                        self.include = child.displayname.split("_")
                    else:
                        continue
                # skip if the function/macro/class etc. is not in the parsed file
                elif (hasattr(child, 'location') and hasattr(child.location, 'file') and
                        hasattr(child.location.file, 'name') and
                        not os.path.realpath(child.location.file.name) in
                        (os.path.realpath(p) for p in self.files)):
                    continue
                else:
                    self.__get_mock_methods(child, mock_methods, expr)



    def __generate_file(self, expr, mock_methods_public, mock_methods_private,
                            mock_methods_protected, mock_method_macro, mock_functions,
                            file_type, file_template_type):
        interface = self.__get_interface(expr)
        mock_file = {
            'hpp' : self.mock_file_hpp % { 'interface' : interface},
            'cpp' : self.mock_file_cpp % { 'interface' : interface},
        }
        path = self.path + "/" + mock_file[file_type]
        if not os.path.exists(os.path.dirname(path)):
            os.makedirs(os.path.dirname(path))

        # modify include guard (insert DIA_MOCK)
        tmp_incl =  copy.deepcopy(self.include)
        for i, class_name in enumerate(tmp_incl):
            if re.match(r'.*' + class_name + r'.*', self.class_name, re.IGNORECASE):
                self.include.insert(i, "DIA_MOCK")
                break
        # generate gmock file
        singleton_string = ""
        if self.is_singleton:
            singleton_string = "//public:\n//    "\
                                "static bool preventSingletonCreation;\n//    "\
                                "static bool useMockSingleton;"

        with open(path, 'w', encoding="utf-8") as file:
            file.write(file_template_type % {
                'class_name' : expr.split("::")[-1],
                'year' : datetime.date.today().year,
                'singleton' : singleton_string,
                'mock_file_hpp' : mock_file['hpp'],
                'mock_file_cpp' : mock_file['cpp'],
                'generated_dir' : self.path,
                'guard' : "_".join(self.include),
                'file' : os.path.basename(path),
                'namespaces_begin' : self.__pretty_namespaces_begin(expr),
                'interface' : interface,
                'template_interface' : expr.split("::")[-1],
                'template' : self.__pretty_template(expr),
                'mock_methods_private' : self.__pretty_mock_methods(mock_methods_private[1:], expr),
                'mock_methods_public' : self.__pretty_mock_methods(mock_methods_public[1:], expr),
                'mock_methods_protected' : self.__pretty_mock_methods(mock_methods_protected[1:], expr),
                'mock_methods_macro': self.__pretty_mock_methods(mock_method_macro, expr),
                'functions' : self.__pretty_mock_methods(mock_functions[1:], expr),
                'namespaces_end' : self.__pretty_namespaces_end(expr)
            })

    def __parse(self, files, args):
        tmp_file = b"~.hpp"
        def generate_includes(includes):
            result = []
            for include in includes:
                result.append(f"#include \"{include}\"\n")
            return ''.join(result)

        # create ast for the given file (PARSE_DETAILED_PROCESSING_RECORD also includes macros)
        ast = Index.create(excludeDecls = True).parse(
            path = tmp_file
          , args = args
          , unsaved_files = [(tmp_file, bytes(generate_includes(files), self.encode))]
          , options = TranslationUnit.PARSE_SKIP_FUNCTION_BODIES |
                        TranslationUnit.PARSE_INCOMPLETE |
                        TranslationUnit.PARSE_DETAILED_PROCESSING_RECORD
        )

        # prints warning if there are clang errors
        for diag in ast.diagnostics:
            if diag.severity == diag.Fatal:
                print("The following compile errors might lead to incomplete or" \
                            "erroneous generation of the gmock file")
                print(diag.location)
                print(diag.spelling)
                print(diag.option)

        return ast

    def __init__(self, files, args, expr, path, syntax,
                    mock_file_hpp, file_template_hpp, mock_file_cpp,
                    file_template_cpp, encode = "utf-8"):
        self.expr = expr
        self.files = files
        self.path = path
        self.syntax = syntax
        self.mock_file_hpp = mock_file_hpp
        self.file_template_hpp = file_template_hpp
        self.mock_file_cpp = mock_file_cpp
        self.file_template_cpp = file_template_cpp
        self.encode = encode
        self.cursor = self.__parse(files, args).cursor
        self.mock_method_macro = {}
        self.mock_methods_public = {}
        self.mock_methods_private = {}
        self.mock_methods_protected = {}
        self.mock_functions = {}
        self.tmp_macro = {}
        self.class_name = ""
        self.include = ""
        self.is_singleton = False
        self.macro_line = []
        self.class_line = []

    def generate(self):
        '''Generate gmock file from the given public, private and protected functions'''
        mock_methods = {}
        self.__get_mock_methods(self.cursor, mock_methods)
        classes = list(set(self.mock_methods_public.keys()) | set(self.mock_methods_private.keys())|
                    set(self.mock_methods_protected.keys()) | set(self.mock_method_macro.keys()))

        # generate for each class one gmock file
        for expr in classes:
            mock_methods_public = []
            mock_methods_private = []
            mock_methods_protected = []
            mock_method_macro = []
            mock_func = []
            if expr in self.mock_methods_public:
                mock_methods_public = self.mock_methods_public[expr]
            if expr in self.mock_methods_private:
                mock_methods_private = self.mock_methods_private[expr]
            if expr in self.mock_methods_protected:
                mock_methods_protected = self.mock_methods_protected[expr]
            if expr in self.mock_method_macro:
                mock_method_macro = self.mock_method_macro[expr]
            if expr in self.mock_functions:
                mock_func = self.mock_functions[expr]

            if (len(mock_methods_public) > 0 or len(mock_methods_protected) > 0
                    or len(mock_methods_private) > 0):
                if self.file_template_hpp != "":
                    self.__generate_file(expr, mock_methods_public, mock_methods_private,
                            mock_methods_protected, mock_method_macro, mock_func,
                            "hpp", self.file_template_hpp)
                if self.file_template_cpp != "":
                    self.__generate_file(expr, mock_methods_public, mock_methods_private,
                            mock_methods_protected, mock_method_macro, mock_func,
                            "cpp", self.file_template_cpp)
        return 0

def main(args):
    '''Main function which initializes parsing process'''
    clang_args = ""
    args_split = [i for i, arg in enumerate(args) if arg == "--"]
    if args_split:
        args, clang_args = args[:args_split[0]], args[args_split[0] + 1:]

    default_config = os.path.dirname(args[0]) + "/gmock.conf"

    clang_args = ["-ferror-limit=0"]

    parser = ArgumentParser(prog="GMock generator",
                            description="Generates GMock files for given c++ header files")
    parser.add_argument('path')
    parser.add_argument("-c", "--config", dest="config", default=default_config,
                            help="config FILE (default='gmock.conf')", metavar="FILE")
    parser.add_argument("-d", "--dir", dest="dir", default=".",
                            help="dir for generated mocks (default='.')", metavar="DIR")
    parser.add_argument("-e", "--expr", dest="expr", default="",
                            help="limit to interfaces within expression (default='')",
                            metavar="LIMIT")
    parser.add_argument("-l", "--libclang", dest="libclang",
                            default='/lib/x86_64-linux-gnu/libclang-10.so',
                            help="path to libclang.so (default=None)", metavar="LIBCLANG")
    parser.add_argument("-s", "--syntax", dest="syntax", default="old",
                            help="set syntax to old or new")
    options = parser.parse_args()

    if len(args) == 1:
        parser.error("at least one file has to be given")

    config = {}
    with open(options.config, 'r', encoding="utf-8") as file:
        exec(file.read(), config)

    if options.libclang:
        Config.set_library_file(options.libclang)
    else:
        print("Missing libclang .so path. Abort")
        sys.exit()

    if os.path.isfile(options.path):
        files = [options.path]
    else:
        files = glob.glob(os.path.join(options.path, "*.h"))

    for current_file in files:
        MockGenerator(
            files = [current_file],
            args = clang_args,
            expr = options.expr,
            path = options.dir,
            syntax = options.syntax,
            mock_file_hpp = config['mock_file_hpp'],
            file_template_hpp = config['file_template_hpp'],
            mock_file_cpp = config['mock_file_cpp'],
            file_template_cpp = config['file_template_cpp']
        ).generate()


if __name__ == "__main__":
    sys.exit(main(sys.argv))
