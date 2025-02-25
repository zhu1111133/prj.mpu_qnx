# Purpose of this analysis

The purpose of this analysis is to evaluate if issues from the official GoogleTest version are affecting our use cases. Possible malfunctions / constrains will be documented in the [safety manual](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_package/browse/safety_manual.md).



# Getting the list of GoogleTest test issues

## Collecting date

The issue list is changing everyday, therefore the date below is the base line for the current issues status.
Date: 28.07.2021
Number of issues: 188

## Issue url

https://github.com/google/googletest/issues

## Issue collecting 

GoogleTest github repo supports extracting the issue list using REST API.
Due to the limiation of the API (maximum 100 records / 1 request), at the time of issue collecting, there are less than 200 open issues, therefore we need 2 requests:
 * https://api.github.com/repos/google/googletest/issues?state=open;per_page=100;page=1
 * https://api.github.com/repos/google/googletest/issues?state=open;per_page=100;page=2

Note: the above requests will collect all issues with state 'open'

## Issue processing

To process the multiple files in the json output format the "power query" functionality is uesed to parse them into table.

Power query also support to direct retrieve the data directly from the request. Due to limitation of anonymous request from googletest github, the request should also be authenticated using the username and password.

The parsing process from 2 requests could be seen in issue_list.xlsx by following:

* Open issue_list.xlsx
* In the menu, click 'Data' > 'Queries and Connections'
* You can see 2 first queries (1) (2) which are two requests mention above. The last one (3) is the appending of 2 queries into one table.
* You can double click into the query to view the detail steps of processing

![enter image description here](images/power_queries.jpg)

* After double clicking on the query Detail steps of processing on a query could be found on the right side:

![enter image description here](images/query_steps.jpg)


The content of issue_list.csv is extracted from the processing from issue_list.xlsx.

## Review the issue list

We add 2 more column into issue_list.csv which are 'relevant' and 'comment'

* 'relevant': with one of these values 'y' and 'n'. If 'y' the issue is affect to the GoogleTest qualification, otherwise it is not relating.
* 'comment': reviewer comment during reviewing the issue list.