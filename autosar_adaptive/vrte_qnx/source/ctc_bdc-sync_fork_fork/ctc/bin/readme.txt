Verifysoft Technology GmbH                    Testwell CTC++ Version 9.1.4.1
11 April 2022                                            Linux x86 or x86_64

This readme.txt file contains Linux platform-specific information about
installation of Testwell CTC++, Test Coverage Analyzer for C and C++. 

For general information about Testwell CTC++, see the
Testwell CTC++ Help. You find it in the /Doc folder after installation,
or linked online at 
  https://www.verifysoft.com/download

For a list of changes in this version, see the version.txt file.


Requirements
------------

This distribution of Testwell CTC++ for Linux is available with binaries
for 32-bit or 64-bit. Please check that you are using the package which 
matches your host machine.

A Perl 5 interpreter is required.
If you don't have a Perl interpreter on your system, you can download
the latest version from, for example, http://www.perl.org/.


Installation
------------

In the main directory of the extracted package you can find a makefile to install 
Testwell CTC++.

You have to specify the target directory using "prefix".

Examples:
  sudo make install prefix=/opt/testwell/ctc_v9.1
  make install prefix=$HOME/ctc

After the installation, you have to adjust the following three environment 
variables accordingly:
PATH
    add $prefix/bin to reference to executables of Testwell CTC++
MANPATH
    add $prefix/man to reference to the manpages
CTCHOME
    create this environment variable to point to $prefix/lib/ctc

Maybe you have already received a testwell.lic file from your vendor of Testwell CTC++ 
for evaluation. Simply copy it to the main folder of your extracted package to 
enable your license. 

To specify the usage of licenses managed by Flexlm License Server, the parameter 
"FLEXLICFILE" can be set accordingly:

  sudo make install prefix=/opt/testwell/ctc_v9.1 FLEXLICFILE=27000@flxservermachinename

where in this sample 27000 represents the port followed by an @ and the server's name. 
You can also use this parameter to specify a different location of the testwell.lic, e.g. 
  
  sudo make install prefix=/opt/testwell/ctc_v9.1 FLEXLICFILE=/opt/testwell/ctc_v9.1/lib/ctc/testwell.lic


Uninstalling
------------

Remove manually the files and directories that the installation makefile
created. See the installation makefile what they were.

You might also want to polish PATH, MANPATH and CTCHOME environment
variables from CTC++.

If you have made a copy of the configuration file ctc.ini to the name
.ctc.ini in your home directory or to any working directory, these files
can be removed, too. Remove the $HOME/ctcopts.rsp file, if one exists.



--- end of readme.txt ---
