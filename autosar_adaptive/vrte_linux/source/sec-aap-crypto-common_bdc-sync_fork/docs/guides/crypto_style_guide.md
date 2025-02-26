# Crypto FC coding style rules

## Code formatting

Code must be formatted with [clang-format](https://clang.llvm.org/docs/ClangFormat.html) before commiting it.

Formatting is done based on the `.clang-format` config located at the project root.

### Install

On Ubuntu:

`sudo apt install clang-format`

### Usage

#### In your editor/IDE

There are plugins for popular editors/IDEs(ex: `emacs`, `vim`, `VSCode`, `CLion`) that let you run it from your editor.

See the link above or your editor/IDE specific packages/plugins.

Other IDEs/editors may also have plugins, if not see the next options.

#### With `git`

- do some changes to source files
- stage those file(`git add ...`)
- run `git clang-format` to format those staged changes

Run `git-clang-format --help` to see  more options.

#### With `git diff` and `clang-format-diff`

See [here](https://clang.llvm.org/docs/ClangFormat.html#script-for-patch-reformatting).

#### On the command-line

For example, run it for all cpp and hpp files from `source/crypto_daemon_common/`:

``` shell
find source/crypto_daemon_common/ -type f -name "*.[ch]pp" | xargs clang-format -i
```

Run `clang-format --help`/`man clang-format` to see more options.

## Code style enforcing

[clang-tidy](https://clang.llvm.org/extra/clang-tidy/index.html)
is used to enforce the code style described in this document.

It does so based on the `.clang-tidy` config file present in the project root.

### Install
On Ubuntu:
``` shell
sudo apt install clang-tidy
```

### Usage

Before running `clang-tidy`, its recommended to generate a compilation database
for your project(it may work without it).

This can be done by running `cmake`(or `conan build`).

It's also useful to create a symlink for it in the project root to avoid passing `-p _build` everytime you run clang-tidy:

``` shell
# from sec_aap_crypto_common directory
ln -s _build/compile_commands.json .
```

#### In your editor/IDE

There are plugins for major editors/IDEs(`emacs`, `vim`, `VScode` etc.) that allow you
to see the issues as you type them.

If you have your editor/IDE configured to use
[lsp](https://microsoft.github.io/language-server-protocol/)
with [clangd](https://clangd.llvm.org/)
you already have everything set up.

If none of the above apply to you, see next option.

#### On the command-line

For example, if I've added/modified the file `MyFile.cpp`, you can check it by running:

``` shell
clang-tidy MyFile.cpp
```

This will print the issues, if any, and suggest fixes for them.

Run `clang-tidy --help`/`man clang-tidy` to see more options.

## Naming

*Based on the "Naming" section from
[Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html#Naming)
with small adaptations.*

The most important consistency rules are those that govern naming.

The style of a name immediately informs us what sort of thing the named entity is: a type, a variable, a function, a
constant, a macro, etc., without requiring us to search for the declaration of that entity.

The pattern-matching engine in our brains relies a great deal on these naming rules.

Naming rules are pretty arbitrary, but we feel that
consistency is more important than individual preferences in this
area, so regardless of whether you find them sensible or not,
the rules are the rules.

### General Naming Rules

Optimize for readability using names that would be clear even to people on a different team.

Use names that describe the purpose or intent of the object.

Do not worry about saving horizontal space as it is far more important to make your code immediately understandable by a new reader.

Minimize the use of abbreviations that would likely be unknown to someone outside your project (especially acronyms and initialisms).

Do not abbreviate by deleting letters within a word.

As a rule of thumb, an abbreviation is probably OK if it's listed in  Wikipedia.

Generally speaking, descriptiveness should be proportional to the name's scope of visibility.

For example, `n` may be a fine name within a 5-line function, but within the scope of a class, it's likely too vague.

OK:

``` cpp
class MyClass {
 public:
  int CountFooErrors(const std::vector<Foo>& foos) {
    int n = 0;  // Clear meaning given limited scope and context
    for (const auto& foo : foos) {
      ...
      ++n;
    }
    return n;
  }
  void DoSomethingImportant() {
    std::string fqdn = ...;  // Well-known abbreviation for Fully Qualified Domain Name
  }
 private:
  const int kMaxAllowedConnections = ...;  // Clear meaning within context
};
```

BAD:

``` cpp
class MyClass {
 public:
  int CountFooErrors(const std::vector<Foo>& foos) {
    int total_number_of_foo_errors = 0;  // Overly verbose given limited scope and context
    for (int foo_index = 0; foo_index < foos.size(); ++foo_index) {  // Use idiomatic `i`
      ...
      ++total_number_of_foo_errors;
    }
    return total_number_of_foo_errors;
  }
  void DoSomethingImportant() {
    int cstmr_id = ...;  // Deletes internal letters
  }
 private:
  const int kNum = ...;  // Unclear meaning within broad scope
};
```

Note that certain universally-known abbreviations are OK, such as `i` for an iteration variable and `T` for a
template parameter.

For the purposes of the naming rules below, a "word" is anything that you would write in English without internal spaces.

This includes abbreviations, such as acronyms and initialisms.

For names written in mixed case (also sometimes referred to as [camel case](https://en.wikipedia.org/wiki/Camel_case) or [Pascal case](https://en.wiktionary.org/wiki/Pascal_case)),
which the first letter of each word is capitalized, prefer to capitalize abbreviations as single words, e.g., `StartRpc()` rather than `StartRPC()`.

Template parameters should follow the naming style for their category:
type template parameters should follow the rules for [type names](#type-names),
and non-type template parameters should follow the rules for [variable names](#variable-names).

### Namespace Names

Namespace names are all lower-case, with words separated by underscores.

Top-level namespace names are based on the project name.

Avoid collisions between nested namespaces and well-known top-level namespaces.

The name of a top-level namespace should usually be the name of the project or team whose code is contained in that namespace.

The code in that namespace should usually be in a directory whose basename matches the namespace name (or in subdirectories thereof).

Keep in mind that the [rule against abbreviated names](#general-naming-rules) applies to namespaces just as much
as variable names.

Code inside the namespace seldom needs to mention the namespace name, so there's usually no particular need
for abbreviation anyway.

Avoid nested namespaces that match well-known top-level namespaces.

Collisions between namespace names can lead to surprising build breaks because of name lookup rules. In particular, do not
create any nested `std` namespaces.

Prefer unique project identifiers (`websearch::index`, `websearch::index_util`) over collision-prone names like `websearch::util`.

For `internal` namespaces, be wary of other code being
added to the same `internal` namespace causing a collision
(internal helpers within a team tend to be related and may lead to
collisions).

In such a situation, using the filename to make a unique
internal name is helpful(`websearch::index::frobber_internal` for use in `frobber.h`).

### Type Names

Type names start with a capital letter and have a capital letter for each new word, with no underscores:
`MyExcitingClass`, `MyExcitingEnum`.

The names of all types - classes, structs, type aliases, enums, and type template parameters -
have the same naming convention.

Type names should start with a capital letter and have a capital letter for each new word. No underscores.

Don't add any other prefixes or suffixes(for example: `IMyInterface`, `CMyClass`, `EMyEnum`, `MyTypeAlias_t` etc.).

For example:

``` cpp
// classes and structs
class UrlTable { ...
class UrlTableTester { ...
struct UrlTableProperties { ...

// typedefs
typedef hash_map<UrlTableProperties *, std::string> PropertiesMap;

// using aliases
using PropertiesMap = hash_map<UrlTableProperties *, std::string>;

// enums
enum class UrlTableError { ...
```

### File Names

Filenames should follow the [type names](#type-names) rules.

Examples of acceptable file names:

- `MyUsefulClass.cpp`
- `MyUsefulClass.hpp`

C++ files should end in `.cpp` and header files should end in `.hpp`.

A very common case is to have a pair of files called, e.g., `FooBar.hpp` and `FooBar.cpp`, defining a class called `FooBar`.

In general, avoid repeating information in the file name that is already present in the file/folder structure and namespace
(also see the rules for [namespace names](#namespace-names)).

For example:

Let's say you have these files that implement two classes with the same name `MyClass`:
`FooBarMyClass.hpp`, `FooBarMyClass.cpp`, `FooBazMyClass.hpp`, `FooBazMyClass.cpp`.

The two classes are named `FooBarMyClass` and `FooBazMyClass` to avoid conflicts.

This can be done better by putting related hpp/cpp in separate folders and separate namespaces
and adding appropriate header guards to the headers(see below).
And then differentiate between the two classes via folder structure and namespace.

Folder structure:

``` text
/foo
  /bar
    MyClass.hpp
    MyClass.cpp
  /baz
    MyClass.hpp
    MyClass.cpp
```

Namespaces:

``` cpp
// foo/bar/MyClass.hpp
#ifndef FOO_BAR_MYCLASS_HPP
#define FOO_BAR_MYCLASS_HPP

namespace foo {
namespace bar {
    class MyClass {};
}
}

// foo/baz/MyClass.hpp
#ifndef FOO_BAZ_MYCLASS_HPP
#define FOO_BAZ_MYCLASS_HPP

namespace foo {
namespace baz {
    class MyClass {};
}
}
```

And now to use them:

``` cpp
#include "foo/bar/MyClass.hpp"
#include "foo/baz/MyClass.hpp"

foo::bar::MyClass bar;
foo::baz::MyClass baz;
```

### Variable Names

The names of variables (including function parameters) and data members use mixed case
(a.k.a [camel case](https://en.wikipedia.org/wiki/Camel_case)) not
[snake case](https://en.wikipedia.org/wiki/Snake_case).

Data members of classes (but not structs) additionally have a `m` prefix.

For instance:
`aLocalVariable`, `aStructDataMember`, `mAClassDataMember`.

#### Common Variable Names

For example:

``` cpp
std::string tableName;  // OK - camel case.
```

``` cpp
std::string table_name;   // Bad - snake case.
```

#### Class Data Members Names

Data members of classes, both static and non-static, are named like ordinary nonmember variables, but with a `m` prefix.

``` cpp
class TableInfo {
  ...
 private:
  std::string mTableName;  // OK.
  static Pool<TableInfo>* mPool;  // OK.
};
```

#### Struct Data Members Names

Data members of structs, both static and non-static,
are named like ordinary nonmember variables. They do not have
the `m` prefix that data members in classes have.

``` cpp
struct UrlTableProperties {
  std::string name;
  int numEntries;
  static Pool<UrlTableProperties>* pool;
};
```

### Constant Names

Variables declared constexpr or const, and whose value is fixed for the
duration of the program, are named with a leading "k" followed by mixed case.

Underscores can be used as separators in the rare cases
where capitalization cannot be used for separation.

For example:

``` cpp
const int kDaysInAWeek = 7;
const int kAndroid8_0_0 = 24;  // Android 8.0.0
```

All such variables with static storage duration (i.e., statics and globals, see
[Storage Duration](http://en.cppreference.com/w/cpp/language/storage_duration#Storage_duration) for details) should be named this way.

This convention is optional for variables of other storage classes, e.g., automatic variables, otherwise the usual variable naming rules apply.

### Function Names

Regular functions have mixed case; accessors and mutators may be named like variables.

Ordinarily,
public functions should start with a capital letter and
private functions should start with a lowercase letter and
both should have a capital letter for each new word.

``` cpp
// public function
MyPublicFunction()

// private function
myPrivateFunction()
```

(The same naming rule applies to class- and namespace-scope
constants that are exposed as part of an API and that are intended to look
like functions, because the fact that they're objects rather than functions
is an unimportant implementation detail.)

Accessors and mutators (get and set functions) may be named like variables.

These often correspond to actual member variables, but this is not required.

For example, `IntCount()` and `void SetCount(int count)`.

### Enumerator Names

Enumerators (for both scoped and unscoped enums) should be named like
[constants](#constant-names), not like [macros](#nacro-names).
That is, use `kEnumName` not `ENUM_NAME`.

OK:

``` cpp
class UrlTableError {
  kOk = 0,
  kOutOfMemory,
  kMalformedInput,
};
```

BAD:

``` cpp
enum class AlternateUrlTableError {
  OK = 0,
  OUT_OF_MEMORY = 1,
  MALFORMED_INPUT = 2,
};
```

### Macro Names

You're not really going to [define a macro](https://google.github.io/styleguide/cppguide.html#Preprocessor_Macros), are you?
If you do, they're like this: `MY_MACRO_THAT_SCARES_SMALL_CHILDREN_AND_ADULTS_ALIKE`.

Please see the [description of macros](https://google.github.io/styleguide/cppguide.html#Preprocessor_Macros); in general macros should *not* be used.

However, if they are absolutely needed, then they should be named with all capitals and underscores.

``` cpp
#define ROUND(x) ...
#define PI_ROUNDED 3.0
```

## Miscellaneous

### Single return rule(a.k.a. Single Entry/Single Exit(SESE)]) vs. Multiple Returns

It is generally accepted that:
- deeply nested code lowers code readability and maintainability;
- the SESE rule leads to deeply nested code;

Therefore, as a general rule, **don't follow the SESE rule**.

Prefer early returns(for example when checking some error conditions)
and try to keep the levels of indentation to a minimum.

If there is some resource(file descriptor, mutex etc.) that needs to be released at the end of the scope,
use the [RAII idiom](https://en.wikipedia.org/wiki/Resource_acquisition_is_initialization).

Another argument for not using the SESE:
all major open-source projects(Linux kernel, gcc, LLVM, sqlite, nginx etc.) ignore this rule and prefer
to use early/multiple returns.

Some explicitly mention this, see
[here for LLVM](https://llvm.org/docs/CodingStandards.html#use-early-exits-and-continue-to-simplify-code) and
[here for Linux kernel](https://www.kernel.org/doc/html/v4.10/process/coding-style.html#centralized-exiting-of-functions).
For the others, have a look in their code.

Example:

- multiple/early returns(OK):

``` cpp
std::string do_some_work() {
    if (!successCondition) {
        return "error";
    }
    if (!anotherSuccessCondition) {
        return "error";
    }
    return "success";
}
```

- single return(BAD):

``` cpp
std::string do_some_work() {
    std::string toReturn = "";
    if(successCondition) {
        if(anotherSuccessCondition) {
            toReturn = "success";
        } else {
            toReturn = "error";
        }
    } else {
        toReturn = "error";
    }
    return toReturn;
}
```
