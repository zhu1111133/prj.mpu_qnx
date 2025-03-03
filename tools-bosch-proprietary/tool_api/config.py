#!/usr/bin/env python3
import os
import logging
import subprocess
import sys


mysql_host = '10.161.151.69'
mysql_database = 'gerritmore'
mysql_user = 'gerritmore'
mysql_password = 'gerritmore'
mysql_port = '3306'

if sys.platform == 'win32':
    BASH = 'bash.exe'
else:
    BASH = '/bin/bash'


BASH_OPTIONS = '-c'
def bash_check_output(cmd, cwd=None):
    logging.getLogger().info(' '.join([BASH, BASH_OPTIONS, cmd]))
    try:
        output = subprocess.check_output([BASH, BASH_OPTIONS, cmd], stderr=subprocess.STDOUT, cwd=cwd, universal_newlines=True)
        return output
    except subprocess.CalledProcessError as e:
        logging.getLogger().error(e.output)
        logging.getLogger().error('Error occurred while calling:\n %s' % ' '.join(e.cmd))
        return 'False'

project = 'WAVE3'
domain = 'CCPLEX'

#artifactory
artifactory_user = os.environ.get('ARTIFACTORY_USER')
artifactory_token = os.environ.get('ARTIFACTORY_TOKEN')
if os.environ.get('ARTIFACTORY_URL'):
  artifactory_url = os.environ.get('ARTIFACTORY_URL')
else:
  artifactory_url = 'https://rb-cmbinex-szh-p1.apac.bosch.com'


#bitbucket
bitbucket_user = os.environ.get('BITBUCKET_USER')
bitbucket_password = os.environ.get('BITBUCKET_PASSWORD')
if os.environ.get('BITBUCKET_URL'):
  bitbucket_url = os.environ.get('BITBUCKET_URL')
else:
  bitbucket_url = 'https://sourcecode01.de.bosch.com'
if os.environ.get('BITBUCKET_PROJECT'):
  bitbucket_project = os.environ.get('BITBUCKET_PROJECT')
else:
  bitbucket_project = 'PJW3'
if os.environ.get('BITBUCKET_REPO'):
  bitbucket_repo = os.environ.get('BITBUCKET_REPO')
else:
  bitbucket_repo = 'w3-up1-bsw'


#jira
if os.environ.get('JIRA_USER'):
    jira_user = os.environ.get('JIRA_USER')
else:
    jira_user = os.environ.get('BITBUCKET_USER')
if os.environ.get('JIRA_PASSWORD'):
    jira_password = os.environ.get('JIRA_PASSWORD')
else:
    jira_password = os.environ.get('BITBUCKET_PASSWORD')
if os.environ.get('JIRA_URL'):
  jira_url = os.environ.get('JIRA_URL')
else:
  jira_url = 'https://rb-tracker.bosch.com/tracker08/rest/api/2/'
jira_project_key = 'MTCHJX'
jira_project_id = 57514



TABLE_CSS = """<br><style type='text/css'>
    table {
        table-layout: fixed;
        border: 1px solid #000000;
        border-collapse: collapse;
    }
    th {
        color: #4f6b72;
        border: 1px solid #000000;
        font-size: 13px;
        text-align: center;
        background: #e0f0e9;
    }
    td {
        font-size: 12px;
        border: 1px solid #000000;
        text-align: left;
        word-wrap: break-word;
    }
</style>"""
