*******************************************************
Description : How to use the ut_OverviewDisplay_Generator
Author      : vi81hi
Date        : 29.11.2019 
Version     : 1.1
*******************************************************
This python parser is used from scripts that run unit tests to display a overview of all the unit test results in core

Reference Link : https://inside-docupedia.bosch.com/confluence/display/gen3generic/HowTo+get+the+Unit+Tests+Result+Statistics

Input : Google test output in xml format

Input parameters : File path where the .xml files are present

Output : Summary of the test results and also representation as a Pie Chart

Syntax: python \git\dia-aap-diagnostic-manager\libs\core\tools\UnitTests_OverviewGenerator\ut_OverviewDisplay_Generator.py \git\dia-aap-diagnostic-manager\generated

Requirements to run the xml parser:

1) Python 3.6 ( Version used Python 3.6.6.2)

2) A Python IDE - IDLE

3) If you want to view the pie chart as per the script, then please install 'matplotlib' library. 
  Uncomment the lines that are used for the pie chart.This is optional. If the library is not installed, the statistics can still be seen on the console as text output.

Commands to install libraries needed
python -m pip install -U pip
python -m pip install -U matplotlib
