##############
Compiler Flags
##############

These are the compiler options that are recommended for VRTE and can be activated without further investigation:

**-Wall** : This enables all the warnings about constructions that some users consider questionable, and that are easy to avoid (or modify to prevent the warning), even in conjunction with macros.

**Note**: Some warning flags are not implied by -Wall. Some of them warn about constructions that users generally do not consider questionable, but which occasionally you might wish to check for; others warn about constructions that are necessary or hard to avoid in some cases, and there is no simple way to modify the code to suppress the warning. Some of them are enabled by -Wextra but many of them must be enabled individually

**-Wextra** : enables some extra warning flags that are not enabled by -Wall

**-Wconversion, -Wsign-conversion**  : Warn on unsign/sign conversions.

**-Wformat-security**  : Warn about uses of format functions that represent possible security problems.

**-Werror**  : Turns all warnings into errors.

**-pedantic** : Issue all the warnings demanded by strict ISO C and ISO C++; reject all programs that use forbidden extensions, and some other programs that do not follow ISO C and ISO C++. For ISO C, follows the version of the ISO C standard specified by any -std option used.

**-fpie -Wl,-pie**  : Address space layout randomization for executables (ASLR) (QCC might enable it by default).

**-fpic, -shared**  : (-shared is c only option) To enable address space layout randomization (ASLR) for the main program (executable), -fpie -Wl,-pie has to be used. However, while the code produced this way is position-independent, it uses some relocations which cannot be used in shared libraries (dynamic shared objects). For those, use -fpic, and link with -shared (to avoid text relocations on architectures which support position-dependent shared libraries). Dynamic shared objects are always position-independent and therefore support ASLR.

In ara-log we currently have the following compiler flags which are as per the guidelines from safety manual:

**-pedantic**

**-Wall, -Wextra**

**-Wconversion**

**-Wuninitialized** : Issues a warning when a value is used that was not previously initialized in the function.

The following compiler flags being used are not recommended for VRTE and requires further investigation:

**-Wnon-virtual-dtor, -Wvariadic-macros, -Wold-style-cast, -Wuseless-cast**

The following compiler flags are recommended to be used by security team and needs to be introduced:

**-Werror, -Wformat-security, -Wsign-conversion, -fpie -Wl, -pie, -fpic, -shared**

**References** :

`GCC-security <https://gist.github.com/jrelo/f5c976fdc602688a0fd40288fde6d886#file-gcc-security-txt-L39>`_

`Compiler Recommendation <https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_wiki/wikis/VRTE-Infrastructure.wiki/2726/Compiler-recommendations>`_

`GCC-Options <https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html>`_
