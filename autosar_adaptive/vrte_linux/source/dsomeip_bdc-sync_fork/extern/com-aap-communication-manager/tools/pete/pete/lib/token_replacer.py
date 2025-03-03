# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import re
from typing import Union


class TokenReplacer:
    """
    Utility class to find and replace tokens in a string.

    TODO: Check out pyparsing module
    """

    def __init__(self, entries: dict = dict()):
        # The entries for replacement
        self.entries = entries
        # Compiled regex for faster replacement
        self.regex = None
        # Compiled regex for unknown tokens
        self.regex_unknown_token = re.compile("\${.*}")
        self._update()

    def _update(self):
        """Internal method to update the compiled regex."""
        self.regex = re.compile("|".join(map(re.escape, self.entries.keys())))

    def insertEntry(self, key: str, value: str):
        """Insert a single entry for replacement."""
        self.entries[key] = value
        self._update()

    def insertEntries(self, entries: dict):
        """Insert several entries given by a dict."""
        self.entries.update(entries)
        self._update()

    def replace(self, value: Union[dict, list]):
        """Replace all tokens in the given value."""
        if (isinstance(value, dict)):
            self._replaceInDict(value)
        elif (isinstance(value, list)):
            self._replaceInList(value)

    def replaceInString(self, string):
        """Replace all tokens in the given text and return the resulting string."""
        replaced_string = self.regex.sub(lambda match: self.entries[match.group(0)], string)
        unknown_match = self.regex_unknown_token.search(replaced_string)
        if unknown_match:
            raise ValueError(f"Unknown token: {unknown_match.group(0)}")
        return replaced_string

    def _replaceInDict(self, dictionary: dict):
        """Replace all tokens in the given dict recursively."""
        for entry in dictionary:
            value = dictionary[entry]
            if (isinstance(value, str)):
                dictionary[entry] = self.replaceInString(value)
            elif (isinstance(value, dict)):
                self._replaceInDict(value)
            elif (isinstance(value, list)):
                self._replaceInList(value)

    def _replaceInList(self, values: list):
        """Replace all tokens in the given list recursively."""
        for i, value in enumerate(values):
            if (isinstance(value, str)):
                values[i] = self.replaceInString(value)
            elif (isinstance(value, dict)):
                self._replaceInDict(value)
            elif (isinstance(value, list)):
                self._replaceInList(value)
