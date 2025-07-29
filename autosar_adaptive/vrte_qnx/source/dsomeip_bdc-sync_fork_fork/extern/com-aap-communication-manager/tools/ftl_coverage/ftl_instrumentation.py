# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation, 2024. All rights reserved.                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

from io import TextIOWrapper
import os
import argparse
import json
import re
import logging
import sys
from typing import List
from typing import Dict

SCRIPT_DIR = os.path.dirname(os.path.realpath(__file__))

logging.basicConfig(
    level=logging.INFO,
    format="%(asctime)s [%(levelname)s] %(message)s",
    handlers=[logging.FileHandler(SCRIPT_DIR + "/debug.log"), logging.StreamHandler(sys.stdout)],
)


class FtlInstrumentation:
    """Class for ftl files update."""

    # Relative path for updated ftl files
    FTL_DIR: str = SCRIPT_DIR + "/updated_ftls"

    def __replace_last_occurrence(self, s: str, old: str, new: str) -> str:
        """Helper function to replace the last occurrence of a substring in a string.

        Args:
            s (string): string to be changed
            old (string): substring to be replaced
            new (string): new substring that replaces the old

        Returns:
            string: a new string with the replaced last occurrence of the substring
        """
        li: List[str] = s.rsplit(old, 1)
        return new.join(li)

    def __create_duplicate_macro(self, functions: str) -> (List[str], List[str]):
        """Creates macros from functions. The macros created have the same name as the function with the
            postfix "_macro". The macros have the same functionality, but no return values.

        Args:
            functions (string): string with ftl functions

        Returns:
            list: list of created ftl macros
            list: list of ftl function names
        """
        macros: List[str] = []
        names: List[str] = []
        functions: List[str] = functions.replace("</#function>", "</#function>§").split(
            "§"
        )
        for function in functions:
            if "</#function>" in function:
                name: str = function.strip().split(" ")[1].strip().replace(">", "")
                names.append(name)
                macro: str = (
                    function.replace("<#function", "<#macro")
                    .replace("</#function", "</#macro")
                    .replace(name, name + "_macro", 1)
                )
                macro = re.sub(r"<#return .*>", "<#return>", macro)
                macros.append(macro)
        return macros, names

    def __get_functions(self, filename: str) -> str:
        """Extracts ftl functions from a file.

        Args:
            filename (string): filename

        Returns:
            string: extracted functions
        """
        with open(filename, "r") as file:
            data: str = file.read()
            splitted: List[str] = data.replace("</#function>", "</#function>\n§").split(
                "§"
            )
            for index, i in enumerate(splitted):
                if "</#function>" in i:
                    splitted[index] = i.replace("<#function", "§<#function").split("§")[
                        1
                    ]
                else:
                    splitted.remove(i)
            functions: str = "".join(splitted)
            file.close()
        return functions

    def __add_macro_call(self, names: List[str], line: str) -> str:
        """Extends a line with a function call with a corresponding macro call if the line
            contains a function call. Function calls are identified by the function name.

        Args:
            names (list): list with function names
            line (string): string to be extended (if function call)

        Returns:
            string: the (extended) line
        """
        for name in names:
            if (
                (name + "(" in line)
                and ("." + name not in line)
                and ("<#function" not in line)
                and ("<#macro" not in line)
            ):
                # check if same function is called with different arguments
                occ: int = line.count(name + "(")
                for i in range(occ):
                    argument_line: str = line.split(name + "(", i + 1)[i + 1]
                    argument_line = argument_line.replace("()", "§")
                    argument_line = argument_line.split(")")[0]
                    argument_line = argument_line.replace("§", "()")
                    arguments: List[str] = argument_line.split(",")
                    macro_call: str = "<@" + name + "_macro "
                    for argument in arguments:
                        macro_call += argument.strip() + " "
                    macro_call += "/>"
                    line = macro_call + line
        return line

    def __manipulate_file(
        self,
        path: str,
        macros: List[str],
        helper_names: List[str],
        names: List[str] = None,
    ):
        """Helper function for file manipulation.

        Args:
            path (string): path to file that will be manipulated
            macros (list): marcos that will be added at the end of the file
            helper_names (list): list of all function names in HelperMacros.ftl
            names (list): list of all function names in the file from the given path
        """
        updated_lines: List[str] = []
        # append new macros
        with open(path, "a") as file:
            file.write("".join(macros))
            file.close()
        # get and extend function calls
        with open(path, "r") as file:
            lines: List[str] = file.readlines()
            for line in lines:
                line = self.__add_macro_call(helper_names, line)
                if names is not None:
                    line = self.__add_macro_call(names, line)
                updated_lines.append(line)
            file.close()
        # save extended function calls
        with open(path, "w") as file:
            file.write("".join(updated_lines))
            file.close()

    def __add_macros_to_files(self):
        """Adds macro definitions and calls to all ftl files. Macro definitions are
        added at the end of the file, macro calls are added before the corresponding
        function call.
        """
        # HelperMacros.ftl is a special usecase as functions are used in different files and functions are not called
        helper_path: str = self.FTL_DIR + "/HelperMacros.ftl"
        helper_functions: str = self.__get_functions(helper_path)
        helper_macros: List[str]
        helper_names: List[str]
        helper_macros, helper_names = self.__create_duplicate_macro(helper_functions)
        self.__manipulate_file(helper_path, helper_macros, helper_names)

        for file in os.listdir(self.FTL_DIR):
            filename: str = os.fsdecode(file)
            if "HelperMacros" not in filename:
                path: str = self.FTL_DIR + "/" + filename
                functions: str = self.__get_functions(self.FTL_DIR + "/" + filename)
                macros: List[str]
                names: List[str]
                macros, names = self.__create_duplicate_macro(functions)
                self.__manipulate_file(path, macros, helper_names, names)

    def __remove_comments(self, lines: List[str]) -> List[str]:
        """Removes comments from a list of code lines

        Args:
            lines (list): list with code lines

        Returns:
            list: code lines with removed comments
        """
        lines_without_comments: List[str] = []
        comment: bool = False

        for line in lines:
            if "<#--" in line:
                comment = True
                if "-->" in line:
                    comment = False
                continue
            if comment is True:
                if "-->" in line:
                    comment = False
                continue
            lines_without_comments.append(line)

        return lines_without_comments

    def update(self):
        """Updates the ftl files from the "com-aap-generator-templates" folder by adding id´s for each ftl element.
        Currently, if statements, switch statements and lists are included. The id is a unique and sequential
        number that is added to the ftl file as a string comment. Updated ftl files will be saved in a new
        folder "updated_ftls". The number of elements is printed and saved in a config.json file. By default,
        error paths are excluded; if the -e flag is set, error paths are included. Ftl functions are additionally
        translated into macros so that output can be written."""

        parser: argparse.ArgumentParser = argparse.ArgumentParser()
        parser.add_argument(
            "-e", "--errors", type=bool, nargs="?", const=True, default=False
        )
        args: argparse.Namespace = parser.parse_args()

        # Relative path with original ftl files
        TEMPLATE_DIR: str = SCRIPT_DIR + "/../../com-aap-generator-templates"

        # Relative path for generated cpp files (insert manually after code generation)
        CPP_DIR: str = SCRIPT_DIR + "/generated_cpp"

        if not os.path.exists(self.FTL_DIR):
            os.makedirs(self.FTL_DIR)

        if not os.path.exists(CPP_DIR):
            os.makedirs(CPP_DIR)

        if_counter: int = -1
        list_counter: int = -1
        switch_counter: int = -1

        for file in os.listdir(TEMPLATE_DIR):
            filename: str = os.fsdecode(file)
            if ".ftl" in filename:
                current_file: TextIOWrapper = open(TEMPLATE_DIR + "/" + filename, "r")
                string: str = ""
                lines: List[str] = current_file.readlines()
                lines: List[str] = self.__remove_comments(lines)
                for index, line in enumerate(lines):
                    if index != (len(lines) - 1):
                        next_line: str = lines[index + 1]
                        if args.errors is False:
                            if "<#stop" in next_line:
                                string += line
                                continue
                    # we need to check if there is more than one opening tag in the line (consider updating ftl files so that there will be only one tag per line)
                    occ: int = line.count("<#")
                    if occ == 1:
                        if (
                            ("<#if" in line)
                            or ("<#elseif" in line)
                            or ("<#else>" in line)
                        ):
                            if_counter += 1
                            line = self.__replace_last_occurrence(
                                line, ">", ">/*if_" + str(if_counter) + "_*/"
                            )
                        if "<#list" in line:
                            list_counter += 1
                            line = self.__replace_last_occurrence(
                                line, ">", ">/*list_" + str(list_counter) + "_*/"
                            )
                        string += line
                    else:
                        new_line: str = ""
                        splitted: List[str] = line.replace(">", ">§").split("§")
                        for i in splitted:
                            if ("<#if" in i) or ("<#elseif" in i) or ("<#else>" in i):
                                if_counter += 1
                                i = self.__replace_last_occurrence(
                                    i, ">", ">/*if_" + str(if_counter) + "_*/"
                                )
                            if "<#list" in i:
                                list_counter += 1
                                i = self.__replace_last_occurrence(
                                    i, ">", ">/*list_" + str(list_counter) + "_*/"
                                )
                            if ("<#case" in i) or ("<#default>" in i):
                                switch_counter += 1
                                i = self.__replace_last_occurrence(
                                    i, ">", ">/*switch_" + str(switch_counter) + "_*/"
                                )
                            new_line += i
                        string += new_line
                new_path: str = self.FTL_DIR + "/" + filename
                if os.path.isfile(new_path):
                    os.remove(new_path)
                new_file = open(new_path, "x")
                new_file.write(string)
                new_file.close()
                current_file.close()

        self.__add_macros_to_files()

        if args.errors is False:
            logging.info("Error paths excluded!")
        logging.info(
            "If statement paths: %d, ID range from 0 to %d", if_counter + 1, if_counter
        )
        logging.info(
            "Switch statement paths: %d, ID range from 0 to %d",
            switch_counter + 1,
            switch_counter,
        )
        logging.info(
            "List paths: %d, ID range from 0 to %d", list_counter + 1, list_counter
        )

        data: Dict[str, int] = {}
        data["ifs"] = if_counter
        data["switches"] = switch_counter
        data["lists"] = list_counter
        with open(SCRIPT_DIR + "/config.json", "w") as f:
            json.dump(data, f)


if __name__ == "__main__":
    FtlInstrumentation().update()
