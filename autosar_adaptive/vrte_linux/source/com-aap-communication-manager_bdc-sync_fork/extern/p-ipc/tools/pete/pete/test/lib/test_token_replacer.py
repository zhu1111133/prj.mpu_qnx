
from pete.lib.token_replacer import TokenReplacer

def test_raii():
    """Initialize TokenReplacer with constructor params and do some replacements."""

    replacer = TokenReplacer({
        "${testName}": "MyTestName",
        "${testDir}": "My/Test/Folder"})

    test = {"val1": "${testName}", "val2": "${testDir}"}
    test["val3"] = {"val4": "${testName}"}
    test["val5"] = ["${testName}", "${testDir}"]

    replacer.replace(test)

    assert test["val1"] == "MyTestName"
    assert test["val2"] == "My/Test/Folder"
    assert test["val3"]["val4"] == "MyTestName"
    assert test["val5"] == ["MyTestName", "My/Test/Folder"]


def test_insertions():
    """Insert entries after construction and do some replacements."""

    replacer = TokenReplacer()
    replacer.insertEntry("${testName}", "MyTestName")
    replacer.insertEntry("${testDir}", "My/Test/Folder")

    test = {"val1": "${testName}", "val2": "${testDir}"}
    test["val3"] = {"val4": "${testName}"}
    test["val5"] = ["${testName}", "${testDir}"]

    replacer.replace(test)

    assert test["val1"] == "MyTestName"
    assert test["val2"] == "My/Test/Folder"
    assert test["val3"]["val4"] == "MyTestName"
    assert test["val5"] == ["MyTestName", "My/Test/Folder"]


def test_list():
    """Replace some items in a list."""

    replacer = TokenReplacer({
        "${testName}": "MyTestName",
        "${testDir}": "My/Test/Folder"})

    test = ["${testName}", "${testDir}"]
    replacer.replace(test)

    assert test[0] == "MyTestName"
    assert test[1] == "My/Test/Folder"


def test_multiple_tokens():
    """Replacing multiple tokens in one line."""

    replacer = TokenReplacer({
        "${testName}": "MyTestName",
        "${testDir}": "My/Test/Folder"})

    test = "${testDir}/${testName}"
    out = replacer.replaceInString(test)

    assert out == "My/Test/Folder/MyTestName"


def test_unknown_token():
    """Unknown token."""

    replacer = TokenReplacer({
        "${testName}": "MyTestName",
        "${testDir}": "My/Test/Folder"})

    exception_raised = False
    try:
        replacer.replaceInString("${unknown}/abc")
    except ValueError:
        exception_raised = True

    assert exception_raised
