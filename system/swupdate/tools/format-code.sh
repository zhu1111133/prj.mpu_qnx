#!/bin/sh

FORMAT_COMMAND=clang-format
if ! which ${FORMAT_COMMAND} > /dev/null; then
      echo "${FORMAT_COMMAND} not found!"
      sudo apt-get install ${FORMAT_COMMAND}
fi

if [ $# -gt 0 ]; then
    FORMAT_DIR=$1
else
    FORMAT_DIR=../src/
fi

SCRIPT=$(pwd)/$(basename $0)


#if [ $(grep format ~/.bashrc| wc -l) -eq 0 ]; then
#echo "alias format=$SCRIPT" >> ${HOME}/.bashrc
#fi
rm ${FORMAT_DIR}/../.clang-format
cat > ${FORMAT_DIR}/../.clang-format << EOF
---
#####################################################################################################
#
#                    .clang-format
#
#  The clang-format style file for CM C/C++ projects. It helps to apply some style rules from 
#  https://inside-docupedia.bosch.com/confluence/display/cmarchitecture/Style+Rules
#  and offers some further coding style formatting on top of that.
#
#  Created by Nils Klimanis (nils.klimanis@de.bosch.com)
#
#  Copyright Robert Bosch Car Multimedia GmbH 2020. All rights reserved.
#
#####################################################################################################

BasedOnStyle:                     Google
Language:                         Cpp     # Style will be applied to C and C++ files.
Standard:                         Auto    # The C++ standard to be used is detected automatically, based on the input.
NamespaceIndentation:             None    # No indentation after opening a namespace. (Rule S2)
AllowShortFunctionsOnASingleLine: All     # Allow functions, that fit on a single line.
BinPackArguments:                 false   # All function arguments are either on one line, or on one line each.
BinPackParameters:                false   # All function parameters are either on one line, or on one line each.
ColumnLimit:                      0       # No limit for the line length.
IndentWidth:                      4       # General indentation level is 4 spaces. (Rule S2)
AccessModifierOffset:             -4      # Access modifiers like public, private and protected are on the same indentation level as the class keyword. (Rule S2)
DerivePointerAlignment:           false   # Follow the setting in PointerAlignment.
PointerAlignment:                 Left    # In declarations, pointers (*), lvalue references (&) and rvalue references (&&) are aligned to the type, not the variable. (Rule S3)
CommentPragmas:                   ^[^ ]   # To exempt lint pragmas and the like from being formatted.
IndentCaseLabels:                 false   # Do not indent labels in a switch/case statement. (Rule S2)

AlignAfterOpenBracket:	Align
# 大括号换行，只有当BreakBeforeBraces设置为Custom时才有效
BraceWrapping:   
  AfterCaseLabel:  false
  # class定义后面
  AfterClass:	true
  # 控制语句后面
  AfterControlStatement:	false
  # enum定义后面
  AfterEnum:	true
  # 函数定义后面
  AfterFunction:	true
  # 命名空间定义后面
  AfterNamespace:	true
  # ObjC定义后面
  AfterObjCDeclaration:	false
  # struct定义后面
  AfterStruct:	true
  # union定义后面
  AfterUnion:	true
 
  AfterExternBlock: false
  # catch之前
  BeforeCatch:	true
  # else之前
  BeforeElse:	true
  # 缩进大括号
  IndentBraces:	false
  SplitEmptyFunction: true
  SplitEmptyRecord: true
  SplitEmptyNamespace: true

BreakBeforeBraces:	Custom

# 对齐连续的尾随的注释
AlignTrailingComments:	true

# 在构造函数的初始化列表的逗号前换行
BreakConstructorInitializersBeforeComma:	true
BreakConstructorInitializers: BeforeColon

# 允许排序#include
SortIncludes:	false
...
EOF

find "${FORMAT_DIR}" -type f \( -name '*.h' -or -name '*.hpp' -or -name '*.cpp' -or -name '*.c' -or -name '*.cc' \) -print | xargs ${FORMAT_COMMAND} -style=file --verbose -i

