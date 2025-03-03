# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import re


class TokenReplacer:
    """Utility class to find and replace tokens in a string."""

    def __init__(self, entries: dict = dict()):
        # The entries for replacement
        self.entries = entries
        # Compiled regex for faster replacement
        self.regex = None
        self._update()

    def _update(self):
        """Internal method to update the compiled regex."""
        self.regex = re.compile("|".join(map(re.escape, self.entries.keys())))

    def insertEntry(self, key: str, value: str):
        """Insert a single entry for replacement."""
        self.entries[key] = value

    def insertEntries(self, entries: dict):
        """Insert several entries given by a dict."""
        self.entries.update(entries)

    def replace(self, text):
        """Replace all tokens in the given text and return the resulting string."""
        return self.regex.sub(lambda match: self.entries[match.group(0)], text)

    def replaceInDict(self, dictionary: dict):
        """Replace all tokens in the given dict recursively."""
        for entry in dictionary:
            value = dictionary[entry]
            if (isinstance(value, str)):
                dictionary[entry] = self.replace(value)
            elif (isinstance(value, dict)):
                self.replaceInDict(value)
            elif (isinstance(value, list)):
                self.replaceInList(value)

    def replaceInList(self, values: list):
        """Replace all tokens in the given list recursively."""
        for i, value in enumerate(values):
            if (isinstance(value, str)):
                values[i] = self.replace(value)
            elif (isinstance(value, dict)):
                self.replaceInDict(value)
            elif (isinstance(value, list)):
                self.replaceInList(value)


# Test code, delete me
if __name__ == "__main__":
    replacer = TokenReplacer(
        {"${testName}": "MyTestName", "${testDir}": "My/Test/Folder"})
    test = {"val1": "${testName}", "val2": "${testDir}"}
    test["val3"] = {"val4": "${testName}"}
    test["val5"] = ["${testName}", "${testDir}"]
    #print(replacer.replace("My test name: ${testName} in folder: ${testDir}"))
    replacer.replaceInDict(test)
    print(test)
