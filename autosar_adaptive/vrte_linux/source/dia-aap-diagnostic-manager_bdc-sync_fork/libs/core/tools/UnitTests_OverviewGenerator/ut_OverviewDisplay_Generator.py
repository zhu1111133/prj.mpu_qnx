import xml.etree.ElementTree as ET
import glob
import os
import sys


#files = glob.glob('C:\\Users\\vi81hi\\Desktop\\Project\\Diagnosis\\Python_parser_UTDisplay\\ut_test_results\\*.xml')

print (sys.argv[1])
files = glob.glob (sys.argv[1]+'\\*_UT.xml')

totalTests = 0
totalFailedTests = 0
totalPassedTests = 0
totalDisabledTests = 0
totalErrorTests = 0
testSuiteCount = 0

print ("\n Overview of Unit Test Results in Diagnosis Core")

for file in files:

    tree = ET.parse(file)
    root = tree.getroot()
    testSuiteCount +=1
    
    noOfTestsInSuite = root.attrib['tests']
    noOfFailedTestsInSuite = root.attrib['failures']
    noOfDisabledTestsInSuite = root.attrib['disabled']
    noOfErrorTestsInSuite = root.attrib['errors']
    
    noOfPassedTests = int(noOfTestsInSuite) - ( int(noOfFailedTestsInSuite) + int(noOfDisabledTestsInSuite) + int(noOfErrorTestsInSuite))
    print ("\nTestSuiteName: {}".format(os.path.basename(file)))
    print ("NO:{} PASSED:{} FAILED:{}  DISABLED:{} ERROR:{}".format(noOfTestsInSuite, noOfPassedTests, noOfFailedTestsInSuite, noOfDisabledTestsInSuite, noOfErrorTestsInSuite))

    #print (noOfTestsInSuite , noOfPassedTests, noOfFailedTestsInSuite , noOfDisabledTestsInSuite, noOfErrorTestsInSuite )
    totalTests += int(noOfTestsInSuite)
    totalFailedTests += int(noOfFailedTestsInSuite)
    totalPassedTests += int(noOfPassedTests)
    totalDisabledTests += int(noOfDisabledTestsInSuite)
    totalErrorTests += int(noOfErrorTestsInSuite)

print ("\n \nTotalNoTests: {}".format(totalTests))
print ("TotalFailedTests : {}".format(totalFailedTests))
print ("TotalPassedTests : {}".format(totalPassedTests))
print ("TotalDisabledTests : {}".format(totalDisabledTests))
print ("TotalErrorTests : {}".format(totalErrorTests ))


#The below code gives a pie chart representation of the results 
#uncomment it when needed. It requires the matplotlib library

#import matplotlib.pyplot as plt

#slices_results = [int(totalPassedTests), int(totalFailedTests),int(totalDisabledTests), int(totalErrorTests) ]
#categories = ['Passed', 'Failed','Disabled','Error']
#colors = ['g', 'r', 'b', 'y']
#actfigure = plt.figure()
#actfigure.suptitle('Unit Test Results: Diagnostic Core',fontsize = 17)
#patches,text = plt.pie(slices_results, colors=colors, startangle=90)
#plt.legend(loc = 'best', labels=['%s, %d' % (l, s) for l, s in zip(categories, slices_results)])
#plt.axis('equal')
#plt.tight_layout()
#plt.show()

