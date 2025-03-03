#!/usr/bin/env python3
#https://developer.atlassian.com/server/bitbucket/rest/v803
# -*- coding: utf-8 -*-
import os
import time as time_obj
import sys
import json
import base64
import requests
import logging
import argparse
import config
import fnmatch
import urllib3
from urllib.parse import urlparse

os.environ.setdefault('REQUESTS_CA_BUNDLE', '')
os.environ.setdefault('CURL_CA_BUNDLE', '')
urllib3.disable_warnings(urllib3.exceptions.InsecureRequestWarning)

logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)s] %(filename)s:[%(lineno)d] - %(message)s', datefmt='%d-%b-%y %H:%M:%S')

def check_size(input):
    if len(str(input)) >= 65535:
        output = r'have to reset as too long to load into groovy'
        logging.info(output)
    else:
        output = input
    return output

def write_subchange(changes):
    subchangelog_json = dict()
    all_tickets = list()
    try:
        TABLE = """<table>
    <tr>
        <th> MODULE </th>
        <th> URL </th>
        <th> TYPE </th>
        <th> TICKET </th>
        <th> ID </th>
        <th> AUTHOR </th>
        <th> TIME </th>
        <th> MESSAGE </th>
    </tr>"""
        for change in changes:
            repository = change.split('/')[-1][:-4]
            all_tickets.extend(changes[change]['tickets'])
            if changes[change]['changelog_detail']:
                rowspan = str(len(changes[change]['changelog_detail']))
            else:
                rowspan = 1
            TABLE += """\n<tr><td rowspan={}>{}</td><td rowspan={}>{}</td><td rowspan={}>{}</td><td rowspan={}>{}</td>\n""".format(rowspan,changes[change]['module'],rowspan,change,rowspan,changes[change]['type'],rowspan,','.join(changes[change]['tickets']))
            if changes[change]['changelog_detail']:
                for c in changes[change]['changelog_detail']:
                    TABLE +="""<td>{}</td><td>{}</td><td>{}</td><td>{}</td></tr>\n""".format(c['id'],c['author'],c['time'],c['message'])
                    subchangelog_json[repository + "-" + c['id']] = {'repository':repository,'id':c['id'],'author':c['author'],'time':c['time'],'message':c['message'].replace("'","").replace('"','').replace(u'\xa0','').replace('$',''),'ticket':c['ticket']}
            else:
                TABLE +="""<td></td><td></td><td></td><td></td></tr>"""
        TABLE += """</table><br>"""
        output= open('subchangelog.html', "w")
        output.write(config.TABLE_CSS)
        output.write(TABLE)
        output.close()
        output= open('subticket.groovy', "w")
        if len(all_tickets) > 0 :
            output.write("env.SUBTICKET=\'\'\'{}\'\'\'".format(check_size(','.join(set(all_tickets)))))
        else:
            output.write("env.SUBTICKET=\'\'\'null\'\'\'")
        output.close()
        output= open('subchangelog.groovy', "w")
        output.write("env.SUBCHANGELOG=\'\'\'{}\'\'\'".format(check_size(TABLE)))
        output.close()
        output= open('subchangelog_json.groovy', "w")
        output.write("env.SUBCHANGELOG_JSON=\'\'\'{}\'\'\'".format(check_size(subchangelog_json)))
        output.close()
        return True
    except Exception as ex:
        logging.error(ex)
        return False

def write_change(changes,tickets,repository):
    changelog_json = dict()
    try:
        if len(changes) > 0 :
            TABLE = """<table>
    <tr>
        <th> ID </th>
        <th> AUTHOR </th>
        <th> TIME </th>
        <th> MESSAGE </th>
        <th> TICKET </th>
    </tr>"""
            for change in changes:
                changelog_json[repository + "-" + change['id']] = {'repository':repository,'id':change['id'],'author':change['author'],'time':change['time'],'message':change['message'].replace("'","").replace('"','').replace('$',''),'ticket':change['ticket']}
                TABLE += """<tr>
                        <td>{}</td>
                        <td>{}</td>
                        <td>{}</td>
                        <td>{}</td>
                        <td>{}</td>
                    </tr>""".format(change['id'],change['author'],change['time'],change['message'],change['ticket'])
            TABLE += """</table><br>"""
        else:
            changelog_json = 'null'
            TABLE = """<br>NO COMMIT FOUND<br>"""
        output= open('changelog.html', "w")
        output.write(config.TABLE_CSS)
        output.write(TABLE)
        output.close()
        output= open('ticket.groovy', "w")
        if len(tickets) > 0:
            output.write("env.TICKET=\'\'\'{}\'\'\'".format(check_size(','.join(tickets))))
        else:
            output.write("env.TICKET=\'\'\'null\'\'\'")
        output.close()
        output= open('changelog.groovy', "w")
        output.write("env.CHANGELOG=\'\'\'{}\'\'\'".format(check_size(TABLE)))
        output.close()
        output= open('changelog_json.groovy', "w")
        output.write("env.CHANGELOG_JSON=\'\'\'{}\'\'\'".format(check_size(changelog_json)))
        output.close()
        return True
    except Exception as ex:
        logging.error(ex)
        return False

class BitbucketClient(object):
    def __init__(self,bitbucket_url,bitbucket_project,bitbucket_repo,bitbucket_user,bitbucket_password):
        self.url = bitbucket_url + '/rest/api/1.0/projects/' + bitbucket_project + '/repos/' + bitbucket_repo
        self.prj_url = bitbucket_url + '/rest/api/1.0/projects/' + bitbucket_project
        self.auth = bitbucket_user + ':' + bitbucket_password
        self.auth_basic = "Basic " + str(base64.b64encode(bytes(self.auth,'utf-8' )),'utf-8' )
        self.headers = {"Accept": "application/json","Content-Type": "application/json","Authorization": self.auth_basic }
        self.bitbucket_url = bitbucket_url
        self.bitbucket_project = bitbucket_project
        self.bitbucket_repo = bitbucket_repo

    def get_build_status(self,url,commitid):
        #url_pr = 'https://sourcecode01.de.bosch.com/rest/api/latest/projects/PJW3/repos/pj_w3_mcu/commits/%s/builds'%(commitid)
        #url_pr = 'https://sourcecode01.de.bosch.com/rest/required-builds/latest/projects/PJW3/repos/pj_w3_mcu/conditions'
        url_build_status = '%s/rest/build-status/latest/commits/stats/%s'%(url,commitid)
        try:
            response = requests.request("GET", url_build_status, headers=self.headers)
            logging.info(response.text)
            logging.info(response.status_code)
        except Exception as ex:
            logging.error(ex)

    def add_comment(self,url,project,repo,id,comment):
        try:
            rtn = False
            url_pr = "%s/rest/api/latest/projects/%s/repos/%s/pull-requests/%s/comments"%(url,project,repo,id)
            data = json.dumps({"text":comment})
            response = requests.request("POST", url_pr, data=data, headers=self.headers)
            logging.info(response.text)
            if response.status_code == 201:
                rtn = True
        except Exception as ex:
            logging.error(ex)
        finally:
            return rtn

    def task_context(self):

        text = ['"1. Code Review -- R: Peer developer"',
                '"2. SW Detailed Design Review -- R: Code owner"',
                '"3. SW ARC Design Review -- R: SW arch"'
            ]
        return text


    def add_tasks(self,prid):
        try:
            rtn = False
            url_pr = "%s/rest/api/latest/projects/%s/repos/%s/pull-requests/%s/comments"%(self.bitbucket_url,self.bitbucket_project,self.bitbucket_repo,prid)
            logging.info("start add tasks")
            text = self.task_context()
            for task in text:
                data = '{"version": 1,"id": 1,"state": "OPEN","text": %s,"severity": "BLOCKER","threadResolved": true,"properties": {}}'%(task)
                logging.info(data)
                response = requests.request("POST", url_pr, data=data, headers=self.headers)
                logging.info(response.text)
                if response.status_code == 201:
                    rtn = True
        except Exception as ex:
            logging.error(ex)
        finally:
            return rtn

    def push_tag(self,msg,tag,commit):
        try:
            rtn = False
            url_tag = self.url + '/tags'
            data = json.dumps({"message":msg,"name":tag, "startPoint":commit})
            response = requests.request("POST", url_tag, data=data, headers=self.headers)
            logging.info(response.text)
            if response.status_code == 200:
                rtn = True
        except Exception as ex:
            logging.error(ex)
        finally:
            return rtn
        

    def find_latest_tag(self,branch=None,match=None):
        try:
            rtn = False
            url_tag = self.url + '/tags?orderBy=MODIFICATION&limit=300'
            response = requests.request("GET", url_tag, headers=self.headers)
            if response.status_code == 200:
                data = json.loads(response.text)
                if branch:
                    branch_commits = self.list_commits(branch)
                    for value in data["values"]:
                        if value["latestCommit"] in branch_commits:
                            if match:
                                if fnmatch.fnmatch(value["displayId"], match):
                                    rtn = value["displayId"]
                                    break
                                else: 
                                    continue
                            else:
                                rtn = value["displayId"]
                                break
                        else:
                            continue
                else:
                    for value in data["values"]:
                        if match:
                            if fnmatch.fnmatch(value["displayId"], match):
                                rtn = value["displayId"]
                                break
                            else: 
                                continue
                        else:
                            rtn = value["displayId"]
                            break
        except Exception as ex: 
            logging.error(ex)
        finally:
            return rtn

    def get_tag_info(self,tag):
        try:
            rtn = False
            url_tag = self.url + '/tags/{}'.format(tag)
            response = requests.request("GET", url_tag, headers=self.headers)
            if response.status_code == 200:
                data = json.loads(response.text)
                rtn = data
        except Exception as ex: 
            logging.error(ex)
        finally:
            return rtn

    def get_branches(self,branches_info,start):
        try:
            url_branch = self.url + '/branches?orderBy=MODIFICATION&start={}&limit=300'.format(start)
            logging.info(url_branch)
            response = requests.request("GET", url_branch, headers=self.headers)
            if response.status_code == 200:
                rep = json.loads(response.text)
                branches_info.extend(rep['values'])
                if not rep['isLastPage']:
                    self.get_branches(branches_info,rep['nextPageStart'])
        except Exception as ex:
            logging.error(ex)
        finally:
            return branches_info

    def get_branch_info(self,branch):
        try:
            rtn = False
            branches = self.get_branches([],0)
            for b in branches:
                displayid = b['displayId']
                if (displayid == branch):
                    rtn = b['latestCommit']
        except Exception as ex:
            logging.error(ex)
        finally:
            return rtn

    def list_commits(self, branch):
        try:
            rtn = False
            url_commits = self.url + "/commits?until=%s&limit=300" % branch
            response = requests.request("GET", url_commits, headers=self.headers)
            #logging.info(response.text)
            if response.status_code == 200:
                data = json.loads(response.text)
                commits = [ value["id"] for value in data["values"] ]
                rtn=commits
        except Exception as ex:
            logging.error(ex)
        finally:
            return rtn
    

    def _parse_time(self,time):
        try:
            return time_obj.strftime("%Y-%m-%d %H:%M:%S", time_obj.localtime(int(time/1000)))
        except Exception as ex:
            logging.error(ex)
            return 'null'

    def _parse_message(self,message):
        try:
            return message.split('\n')[0]
        except Exception as ex:
            logging.error(ex)
            return 'null'

    def _parse_ticket(self,ticket):
        try:
            return ','.join(ticket)
        except Exception as ex:
            logging.error(ex)
            return 'null'

    def _parse_commit(self,commit):
        commit_dict = dict()
        try:
            if commit.get('displayId'):
                id = commit.get('displayId')
            else:
                id = 'null'
            if commit.get('committer'):
                if commit.get('committer').get('displayName'):
                    author = commit.get('committer').get('displayName')
                elif commit.get('committer').get('name'):
                    author = commit.get('committer').get('name')
                else:
                    author = 'null'
            else:
                author = 'null'
            if commit.get('committerTimestamp'):
                time = self._parse_time(commit.get('committerTimestamp'))
            else:
                time = 'null'
            if commit.get('message'):
                message = self._parse_message(commit.get('message'))
            else:
                message = 'null'
            if commit.get('properties'):
                if commit.get('properties').get('jira-key'):
                    ticket = self._parse_ticket(commit.get('properties').get('jira-key'))
                else:
                    ticket = 'null'
            else:
                ticket = 'null'
            commit_dict = {'id':id,'author':author,'time':time,'message':message,'ticket':ticket}
        except Exception as ex:
            logging.error(ex)
        finally:
            return commit_dict

    def _parse_tickets(self,commit,tickets):
        try:
            if commit.get('properties'):
                if commit.get('properties').get('jira-key'):
                    for t in commit.get('properties').get('jira-key'):
                        if t not in tickets:
                            tickets.append(t)
            pass
        except Exception as ex:
            logging.error(ex)
        finally:
            return tickets

    def _get_changelog(self,since,until,start,changes,tickets):
        try:
            url_changes = '{}/compare/commits?from={}&to={}&start={}&limit=25'.format(self.url,until,since,start)
            logging.info(url_changes)
            response = requests.request("GET", url_changes, headers=self.headers)
            if response.status_code == 200:
                rep = json.loads(response.text)
                for commit in rep['values']:
                    changes.append(self._parse_commit(commit))
                    tickets = self._parse_tickets(commit,tickets)
                if not rep['isLastPage']:
                    self._get_changelog(since,until,rep['nextPageStart'],changes,tickets)
        except Exception as ex:
            logging.error(ex)
        finally:
            return changes,tickets

    def _get_pr(self,prid):
        try:
            url_pr = '{}/pull-requests/{}'.format(self.url, prid)
            logging.info(url_pr)
            response = requests.request("GET", url_pr, headers=self.headers)
            if response.status_code == 200:
                rep = json.loads(response.text)
        except Exception as ex:
            logging.error(ex)
        finally:
            return rep

    def _get_pr_diff(self,prid):
        try:
            url_prdiff = '{}/pull-requests/{}/diff'.format(self.url, prid)
            logging.info(url_prdiff)
            response = requests.request("GET", url_prdiff, headers=self.headers)
            if response.status_code == 200:
                rep = response.text
        except Exception as ex:
            logging.error(ex)
        finally:
            return rep

    def _get_pr_activities(self,prid):
        try:
            url_prdiff = '{}/pull-requests/{}/activities'.format(self.url, prid)
            logging.info(url_prdiff)
            response = requests.request("GET", url_prdiff, headers=self.headers)
            if response.status_code == 200:
                rep = json.loads(response.text)
        except Exception as ex:
            logging.error(ex)
        finally:
            return rep

    def _get_pr_comments(self,prid):
        try:
            rep = []
            activities = self._get_pr_activities(prid)
            if "values" in activities.keys():
                for v in activities["values"]:
                    if "action" in v.keys():
                        action = v["action"]
                        if action == "COMMENTED":
                            comment = v["comment"]["text"]
                            rep.append(comment)
        except Exception as ex:
            logging.error(ex)
        finally:
            return rep

    def _get_pr_submdl_cmt(self,prid):
        try:
            info = {}
            prdiff_info = self._get_pr_diff(prid)
            if '"line":"Subproject commit ' in prdiff_info:
                rep = json.loads(prdiff_info)
                for df in rep['diffs']:
                    df_string = str(df)
                    if 'Subproject commit ' in df_string:
                        if df['destination']:
                            sbmdl = df['destination']['toString']
                        elif df['source']:
                            sbmdl = df['source']['toString']
                        sbmdl_cmt = {}
                        for hunk in df['hunks']:
                            for seg in hunk['segments']:
                                typ = seg['type']
                                for ln in seg['lines']:
                                    cmtp_line = ln['line']
                                    if cmtp_line.startswith('Subproject commit '):
                                        cmt = cmtp_line.split("Subproject commit ")[-1]
                                        if typ not in sbmdl_cmt.keys():
                                            sbmdl_cmt[typ] = cmt
                        if sbmdl not in info.keys():
                            info[sbmdl] = {'types': sbmdl_cmt}
            else:
                logging.info('There is no submodule changes in this PR, exit.')
                sys.exit(0)
        except Exception as ex:
            logging.error(ex)
        finally:
            return info

    def get_hook_settings(self, hookkey):
        try:
            url_hooks = '{}/settings/hooks/{}/settings'.format(self.url, hookkey)
            logging.info(url_hooks)
            response = requests.request("GET", url_hooks, headers=self.headers)
            logging.info(response.status_code)
            if response.status_code == 200:
                rep = json.loads(response.text)
        except Exception as ex:
            logging.error(ex)
        finally:
            print(rep)
            return rep

    def enable_hook(self, hookkey):
        try:
            url_hooks = '{}/settings/hooks/{}/enabled'.format(self.url, hookkey)
            logging.info(url_hooks)
            response = requests.request("PUT", url_hooks, headers=self.headers)
            logging.info(response.status_code)
            if response.status_code == 200:
                rep = json.loads(response.text)
        except Exception as ex:
            logging.error(ex)
        finally:
            return rep

    def update_hook_settings(self, hookkey, hook_data):
        try:
            url_hooks = '{}/settings/hooks/{}/settings'.format(self.url, hookkey)
            logging.info(url_hooks)
            payload = json.dumps(hook_data)
            response = requests.request("PUT", url_hooks, headers=self.headers, data=payload)
            logging.info(response.status_code)
            if response.status_code == 200:
                rep = json.loads(response.text)
        except Exception as ex:
            logging.error(ex)
        finally:
            return rep

    def get_file_content(self,file_name, refs):
        try:
            url_file = '{}/raw/{}'.format(self.url, file_name)
            params = {"at": refs}
            logging.info(url_file)
            response = requests.request("GET", url_file, headers=self.headers, params=params)
            if response.status_code == 200:
                rep = response.text
        except Exception as ex:
            logging.error(ex)
        finally:
            return rep

    def get_submodule_diff(self, prid):
        try:
            comments = {}
            sbmdl_diffs = self._get_pr_submdl_cmt(prid)
            pr_info = self._get_pr(prid)
            refs = pr_info['fromRef']['id']
            gitmodules_content = self.get_file_content(".gitmodules", refs)
            gitmodules = parse_git_cfg(gitmodules_content, isString=True)
            for sbmdl in sbmdl_diffs:
                added = ""
                removed = ""
                sbmdl_url = ""
                comment = ""
                if "ADDED" in sbmdl_diffs[sbmdl]['types']:
                    added = sbmdl_diffs[sbmdl]['types']['ADDED']
                if "REMOVED" in sbmdl_diffs[sbmdl]['types']:
                    removed = sbmdl_diffs[sbmdl]['types']['REMOVED']
                for value in gitmodules.values():
                    if value['path'] == sbmdl:
                        sbmdl_url = value['url']
                if sbmdl_url:
                    if sbmdl_url.startswith("ssh://"):
                        url_details = sbmdl_url.split("ssh://")[-1]
                        domain = (url_details).split(":")[0].split('git@')[-1]
                        port = ((url_details).split(":")[-1]).split("/")[0]
                        project = ((url_details).split("/")[1]).split("/")[0]
                        repo = ((url_details).split("{}:{}/{}/".format(domain, port, project))[1]).split(".git")[0]
                    elif sbmdl_url.startswith("https://"):
                        url_details = urlparse(sbmdl_url)
                        domain = url_details.netloc
                        port = url_details.port
                        project = url_details.path.split("/")[2]
                        repo = url_details.path.split("/")[3].split(".")[0]
                    if added and removed:
                        category = "DIFF"
                        comment = "[{}]: https://{}/projects/{}/repos/{}/compare/diff?targetBranch={}&sourceBranch={}".format(sbmdl, domain, project, repo, removed, added)
                    elif added and not removed:
                        category = "ADDED"
                        comment = "[{}]: https://{}/projects/{}/repos/{}/browse?at={}".format(sbmdl, domain, project, repo, added)
                else:
                    if removed and not added:
                        category = "REMOVED"
                        comment = "[{}]".format(sbmdl)
                if comment:
                    if category not in comments.keys():
                        comments[category] = {}
                    comments[category][sbmdl] = comment

            comments_line = ""
            if comments:
                for k, v in comments.items():
                    comments_line += "{}:\n".format(k)
                    for cmnt in v.values():
                        comments_line += "{}\n".format(cmnt)
            if comments_line:
                original_comments = self._get_pr_comments(prid)
                if comments_line not in original_comments:
                    self.add_comment(self.bitbucket_url, self.bitbucket_project, self.bitbucket_repo, prid, comments_line)
        except Exception as ex:
            logging.error(ex)
        finally:
            return comments

    def get_changelog(self,since,until):
        try:
            changes = list()
            tickets = list()
            url_changes = '{}/compare/commits?from={}&to={}&start=0&limit=25'.format(self.url,until,since)
            logging.info(url_changes)
            response = requests.request("GET", url_changes, headers=self.headers)
            if response.status_code == 200:
                rep = json.loads(response.text)
                for commit in rep['values']:
                    changes.append(self._parse_commit(commit))
                    tickets = self._parse_tickets(commit,tickets)
                if not rep['isLastPage']:
                    self._get_changelog(since,until,rep['nextPageStart'],changes,tickets)
        except Exception as ex:
            logging.error(ex)
        finally:
            return changes,tickets

    def get_commit(self,commit):
        try:
            changes = list()
            tickets = list()
            url_changes = '{}/commits/{}'.format(self.url,commit)
            logging.info(url_changes)
            response = requests.request("GET", url_changes, headers=self.headers)
            if response.status_code == 200:
                rep = json.loads(response.text)
                logging.info(rep)
                changes.append(self._parse_commit(rep))
                tickets = self._parse_tickets(rep,tickets)
        except Exception as ex:
            logging.error(ex)
        finally:
            return changes,tickets
    
    def get_prj_permissions(self, key):
        try:
            #url_permissions = '{}/permissions/PROJECT_READ/all?limit=1000'.format(self.prj_url)
            url_permissions = '{}/permissions/{}?limit=1000'.format(self.prj_url, key)
            logging.info(url_permissions)
            response = requests.request("GET", url_permissions, headers=self.headers)
            logging.info(response.status_code)
            if response.status_code == 200:
                rep = json.loads(response.text)
        except Exception as ex:
            logging.error(ex)
        finally:
            return rep

    def get_repo_permissions(self, key):
        try:
            url_permissions = '{}/permissions/{}?limit=1000'.format(self.url, key)
            logging.info(url_permissions)
            response = requests.request("GET", url_permissions, headers=self.headers)
            logging.info(response.status_code)
            if response.status_code == 200:
                rep = json.loads(response.text)
        except Exception as ex:
            logging.error(ex)
        finally:
            return rep

def parse_swbom(swbom):
    try:
        with open(swbom, 'r', encoding='utf-8', errors='ignore') as jsonfile:
            detail = eval(jsonfile.readlines()[0])
            return detail
    except Exception as ex:
        logging.error(ex)
        return False

def parse_git_cfg(path=None, isString=False):
    try:
        info = []
        ret = {}
        if isString:
            f = (path).split("\n")
        else:
            if not os.path.exists(path):
                #revert firstly for swupdate maybe request
                print(">> \033[91m{} Not exists, Exit\033[0m".format(path))
                sys.exit(1)
            else:
                with open(path, 'r', encoding='utf-8', errors='ignore') as cfgfile:
                    f = cfgfile.readlines()
        for line in f:
            l = line.strip()
            if not l.startswith("#"):
                info.append(l)
        for line in info:
            if line.startswith("[") and line.endswith("]"):
                if line not in ret.keys():
                    section = line[1:-1]
                    ret[section] = {}
            else:
                attribute = (line.split("=")[0]).strip()
                value = (line.split("=")[-1]).strip()
                ret[section][attribute] = value
    except Exception as ex:
        logging.error(ex)
    finally:
        return ret

def gen_build_time():
    import pytz
    from datetime import datetime
    current_time = datetime.now()
    cst_timezone = pytz.timezone('Asia/Shanghai')
    current_time_cst = current_time.astimezone(cst_timezone)
    formatted_time = current_time_cst.strftime("%Y%m%d%H%M%Z")
    return formatted_time

def write_to_file(info, output):
    out = ""
    for k, v in info.items():
        out += "env.{}='{}'\n".format(k, v)
    with open(output,'w+') as f:
        f.write(out)
    f.close()

def main(args):
    if not os.path.exists(args.ws) or not os.path.isdir(args.ws):
        logging.error('repo ws directory: {} not found or not directory'.format(args.ws))
        sys.exit(1)
    if args.msg == 'null':
        args.msg = "tag on: {}".format(args.commit)
    try:
        if args.command == 'apply_server_tag':
            if not args.tag:
                logging.error('tag variable is necessary for apply_server_tag')
                sys.exit(1)
            if not args.commit:
                logging.error('commit variable is necessary for apply_server_tag')
                sys.exit(1)
            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
            if bitbucketObj.push_tag(args.msg,args.tag,args.commit):
                logging.info('apply_server_tag success')
                sys.exit(0)
            else:
                logging.error('apply_server_tag failed')
                sys.exit(1)
        elif args.command == 'apply_local_tag':
            if not args.tag:
                logging.error('tag variable is necessary for apply_local_tag')
                sys.exit(1)
            if not args.commit:
                logging.error('commit variable is necessary for apply_local_tag')
                sys.exit(1)
            cmd = ' git tag -a -m "{}" "{}" {} '.format(args.msg, args.tag, args.commit)
            if config.bash_check_output(cmd, args.ws) != 'False':
                logging.info('apply_local_tag success')
                sys.exit(0)
            else:
                logging.error('apply_local_tag failed')
                sys.exit(0)
        elif args.command == 'get_server_tag':
            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
            latest_matched_tag = bitbucketObj.find_latest_tag(args.branch, args.match)
            if latest_matched_tag:
                #force to useing print to replace logging.info as in swupdate getVersion request
                print(latest_matched_tag)
                sys.exit(0)
            else:
                logging.error('find_latest_tag failed')
                sys.exit(1)
        elif args.command == 'get_changelog':
            if not args.since:
                logging.error('since variable is necessary for get_changelog')
                sys.exit(1)
            if not args.until:
                logging.error('until variable is necessary for get_changelog')
                sys.exit(1)
            if args.since == args.until:
                TABLE = '''<br>WORK ON SAME COMMIT ID LIKE PREVIOUS BUILD, JUST REBUILD<br>'''
                output= open('changelog.html', "w")
                output.write(config.TABLE_CSS)
                output.write(TABLE)
                output.close()
                output= open('ticket.groovy', "w")
                output.write("env.TICKET=\'\'\'null\'\'\'")
                output.close()
                output= open('changelog.groovy', "w")
                output.write("env.CHANGELOG=\'\'\'{}\'\'\'".format(TABLE))
                output.close()
                output= open('changelog_json.groovy', "w")
                output.write("env.CHANGELOG_JSON=\'\'\'null\'\'\'")
                output.close()
                sys.exit(0)
            else:
                bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
                changes,tickets = bitbucketObj.get_changelog(args.since,args.until)
                logging.info(changes)
                logging.info(tickets)
                if write_change(changes,tickets,args.bitbucket_repo):
                    logging.info('get_changes success')
                    sys.exit(0)
                else:
                    logging.error('get_changes failed')
                    TABLE = '''<br>no change list due to call bitbucket_api failed and skip this step<br>'''
                    output= open('changelog.html', "w")
                    output.write(config.TABLE_CSS)
                    output.write(TABLE)
                    output.close()
                    output= open('ticket.groovy', "w")
                    output.write("env.TICKET=\'\'\'null\'\'\'")
                    output.close()
                    output= open('changelog.groovy', "w")
                    output.write("env.CHANGELOG=\'\'\'{}\'\'\'".format(TABLE))
                    output.close()
                    output= open('changelog_json.groovy', "w")
                    output.write("env.CHANGELOG_JSON=\'\'\'null\'\'\'")
                    output.close()
                    sys.exit(0)
        elif args.command == 'get_submodule_changelog':
            if not args.since_swbom:
                logging.error('since_swbom variable is necessary for get_submodule_changelog')
                sys.exit(1)
            if not args.until_swbom:
                logging.error('until_swbom variable is necessary for get_submodule_changelog')
                sys.exit(1)
            if not os.path.exists(os.path.join(args.ws, args.since_swbom)):
                logging.error('the swbom.json file not found: {}'.format(args.since_swbom))
                sys.exit(1)
            if not os.path.exists(os.path.join(args.ws, args.until_swbom)):
                logging.error('the swbom.json file not found: {}'.format(args.until_swbom))
                sys.exit(1)
            since_swbom_details = parse_swbom(os.path.join(args.ws, args.since_swbom))
            until_swbom_details = parse_swbom(os.path.join(args.ws, args.until_swbom))
            changelog = dict()
            changelog_type = '''<br>NO COMMIT FOUND IN SUBMODULES<br>'''
            for m in until_swbom_details:
                win_m = m.replace("/", "\\")
                if m in since_swbom_details:
                    url = until_swbom_details[m]['url']
                    if url not in changelog:
                        since_commit = since_swbom_details[m]['version']
                        until_commit = until_swbom_details[m]['version']
                        module = until_swbom_details[m]['module']
                        if since_commit == until_commit:
                            type = "no update"
                            changelog_detail = []
                            tickets = []
                        else:
                            type = "update"
                            changelog_type = "update"
                            repository = os.path.basename(url)[0:-4]
                            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,repository,args.bitbucket_user,args.bitbucket_password)
                            changelog_detail,tickets = bitbucketObj.get_changelog(since_commit,until_commit)
                        changelog[url] = dict(since_commit=since_commit, until_commit=until_commit, module=module, type=type, changelog_detail=changelog_detail, tickets=tickets)
                elif win_m in since_swbom_details:
                    url = until_swbom_details[m]['url']
                    if url not in changelog:
                        since_commit = since_swbom_details[win_m]['version']
                        until_commit = until_swbom_details[m]['version']
                        module = until_swbom_details[m]['module']
                        if since_commit == until_commit:
                            type = "no update"
                            changelog_detail = []
                            tickets = []
                        else:
                            type = "update"
                            changelog_type = "update"
                            repository = os.path.basename(url)[0:-4]
                            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,repository,args.bitbucket_user,args.bitbucket_password)
                            changelog_detail,tickets = bitbucketObj.get_changelog(since_commit,until_commit)
                        changelog[url] = dict(since_commit=since_commit, until_commit=until_commit, module=module, type=type, changelog_detail=changelog_detail, tickets=tickets)
                else:
                    url = until_swbom_details[m]['url']
                    if url not in changelog:
                        since_commit = '0000000000000000000000000000000000000000'
                        until_commit = until_swbom_details[m]['version']
                        module = until_swbom_details[m]['module']
                        type = "add module"
                        changelog_type = "update"
                        repository = os.path.basename(url)[0:-4]
                        bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,repository,args.bitbucket_user,args.bitbucket_password)
                        changelog_detail,tickets = bitbucketObj.get_commit(until_commit)
                        changelog[url] = dict(since_commit=since_commit, until_commit=until_commit, module=module, type=type, changelog_detail=changelog_detail, tickets=tickets)
            for m in since_swbom_details:
                if m not in until_swbom_details:
                    url = since_swbom_details[m]['url']
                    if url not in changelog:
                        since_commit = since_swbom_details[m]['version']
                        until_commit = '0000000000000000000000000000000000000000'
                        module = since_swbom_details[m]['module']
                        type = "delete module"
                        changelog_type = "update"
                        changelog_detail = []
                        tickets = []
                        changelog[url] = dict(since_commit=since_commit, until_commit=until_commit, module=module, type=type, changelog_detail=changelog_detail, tickets=tickets)
            if changelog_type == "update":
                if write_subchange(changelog):
                    logging.info('get_submodule_changelog success')
                    sys.exit(0)
                else:
                    logging.error('get_submodule_changelog failed')
                    output= open('subchangelog.html', "w")
                    output.write(config.TABLE_CSS)
                    output.write(changelog_type)
                    output.close()
                    output= open('subticket.groovy', "w")
                    output.write("env.SUBTICKET=\'\'\'null\'\'\'")
                    output.close()
                    output= open('subchangelog.groovy', "w")
                    output.write("env.SUBCHANGELOG=\'\'\'{}\'\'\'".format(check_size(changelog_type)))
                    output.close()
                    output= open('subchangelog_json.groovy', "w")
                    output.write("env.SUBCHANGELOG_JSON=\'\'\'null\'\'\'")
                    output.close()
                    sys.exit(0)
            else:
                output= open('subchangelog.html', "w")
                output.write(config.TABLE_CSS)
                output.write(changelog_type)
                output.close()
                output= open('subticket.groovy', "w")
                output.write("env.SUBTICKET=\'\'\'null\'\'\'")
                output.close()
                output= open('subchangelog.groovy', "w")
                output.write("env.SUBCHANGELOG=\'\'\'{}\'\'\'".format(check_size(changelog_type)))
                output.close()
                output= open('subchangelog_json.groovy', "w")
                output.write("env.SUBCHANGELOG_JSON=\'\'\'null\'\'\'")
                output.close()
                sys.exit(0)
        elif args.command == 'add_comment':
            if not args.prid:
                logging.error('prid variable is necessary for add_comment')
                sys.exit(1)
            if not args.prcomment:
                logging.error('prcomment variable is necessary for add_comment')
                sys.exit(1)
            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
            if bitbucketObj.add_comment(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.prid,args.prcomment):
                logging.info('add_comment success')
                sys.exit(0)
            else:
                logging.error('add_comment failed')
                sys.exit(0)
        elif args.command == 'add_tasks':
            if not args.prid:
                logging.error('prid variable is necessary for add_tasks')
                sys.exit(1)
            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
            if bitbucketObj.add_tasks(args.prid):
                logging.info('add_tasks success')
                sys.exit(0)
            else:
                logging.error('add_tasks failed')
                sys.exit(1)
        elif args.command == 'get_build_status':
            if not args.commitid:
                logging.error('commitid variable is necessary for get_build_status')
                sys.exit(1)
            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
            bitbucketObj.get_build_status(args.bitbucket_url,args.commitid)
            sys.exit(0)
        elif args.command == 'get_submodule_diff':
            if not args.prid:
                logging.error('prid variable is necessary for get_submodule_diff')
                sys.exit(1)
            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
            bitbucketObj.get_submodule_diff(args.prid)
            sys.exit(0)
        elif args.command == 'update_hooks':
            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
            hook_data = eval(args.hook_data)
            bitbucketObj.update_hook_settings(args.hook_key, hook_data)
            bitbucketObj.enable_hook(args.hook_key)
            bitbucketObj.get_hook_settings(args.hook_key)
        elif args.command == 'format_patch':
            if not args.since_swbom:
                logging.error('since_swbom variable is necessary for format_patch')
                sys.exit(1)
            if not args.until_swbom:
                logging.error('until_swbom variable is necessary for format_patch')
                sys.exit(1)
            if not os.path.exists(os.path.join(args.ws, args.since_swbom)):
                logging.error('the swbom.json file not found: {}'.format(args.since_swbom))
                sys.exit(1)
            if not os.path.exists(os.path.join(args.ws, args.until_swbom)):
                logging.error('the swbom.json file not found: {}'.format(args.until_swbom))
                sys.exit(1)
            if not args.submodule_path:
                logging.error('submodule_path variable is necessary for format_patch')
                sys.exit(1)
            if not os.path.isdir(os.path.join(args.ws, args.submodule_path)):
                logging.error('submodule_path variable is not existed for format_patch')
                sys.exit(1)
            since_swbom_details = parse_swbom(os.path.join(args.ws, args.since_swbom))
            until_swbom_details = parse_swbom(os.path.join(args.ws, args.until_swbom))
            if since_swbom_details.get(args.submodule_path) and until_swbom_details.get(args.submodule_path):
                os.mkdir(os.path.join(args.ws, args.submodule_path, 'patches_to_nv'))
                os.system(''' echo 'Repository: {}' > {}/README  '''.format(args.submodule_path,os.path.join(args.ws, args.submodule_path, 'patches_to_nv')))
                if since_swbom_details[args.submodule_path]['version'] == until_swbom_details[args.submodule_path]['version']:
                    os.system(''' echo 'commitid {} is the same as previous release' >> {}/README  '''.format(since_swbom_details[args.submodule_path]['version'], os.path.join(args.ws, args.submodule_path, 'patches_to_nv')))
                else:
                    os.system(''' echo 'commitid from {} to {}' >> {}/README  '''.format(since_swbom_details[args.submodule_path]['version'], until_swbom_details[args.submodule_path]['version'], os.path.join(args.ws, args.submodule_path, 'patches_to_nv')))
                    format_patch_cmd = ''' git format-patch {}..{} -o {} '''.format(since_swbom_details[args.submodule_path]['version'], until_swbom_details[args.submodule_path]['version'], 'patches_to_nv')
                    logging.info(format_patch_cmd)
                    if config.bash_check_output(format_patch_cmd, os.path.join(args.ws, args.submodule_path)) != 'False':
                        logging.info('format_patch success')
                        sys.exit(0)
                    else:
                        logging.error('format_patch failed')
                        sys.exit(1)
            else:
                logging.error('the submodule_path is not existed in the swbom.json')
                sys.exit(1)
        elif args.command == 'get_prj_permissions':
            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
            prj_permissions = bitbucketObj.get_prj_permissions(args.permission_key)
            ret_permission = {}
            if args.permission_key == 'groups':
                for i in prj_permissions['values']:
                    name = i['group']['name']
                    pmsn = i['permission']
                    if pmsn not in ret_permission.keys():
                        ret_permission[pmsn] = []
                    ret_permission[pmsn].append(name)
            elif args.permission_key == 'users':
                for i in prj_permissions['values']:
                    name = i['user']['displayName']
                    pmsn = i['permission']
                    if pmsn not in ret_permission.keys():
                        ret_permission[pmsn] = []
                    ret_permission[pmsn].append(name)
            print(ret_permission)
        elif args.command == 'get_repo_permissions':
            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
            repo_permissions = bitbucketObj.get_repo_permissions(args.permission_key)
            ret_permission = {}
            if args.permission_key == 'groups':
                for i in repo_permissions['values']:
                    name = i['group']['name']
                    pmsn = i['permission']
                    if pmsn not in ret_permission.keys():
                        ret_permission[pmsn] = []
                    ret_permission[pmsn].append(name)
            elif args.permission_key == 'users':
                for i in repo_permissions['values']:
                    name = i['user']['displayName']
                    pmsn = i['permission']
                    if pmsn not in ret_permission.keys():
                        ret_permission[pmsn] = []
                    ret_permission[pmsn].append(name)
            print(ret_permission)
        elif args.command == 'gen_buildinfo':
            if not args.branch:
                logging.error('branch variable is necessary for gen_buildinfo')
                sys.exit(1)
            bitbucketObj = BitbucketClient(args.bitbucket_url,args.bitbucket_project,args.bitbucket_repo,args.bitbucket_user,args.bitbucket_password)
            REPO_BRANCH = args.branch
            INTERNAL_BUILD_ID_PREFIX_PATTERN = '{}-{}-{}-*'.format(args.project, args.domain, REPO_BRANCH)
            PREVIOUS_INTERNAL_BUILD_ID = bitbucketObj.find_latest_tag(REPO_BRANCH, INTERNAL_BUILD_ID_PREFIX_PATTERN)
            if PREVIOUS_INTERNAL_BUILD_ID:
                print("Latest Matched Tag:" + PREVIOUS_INTERNAL_BUILD_ID)
                tag_info = bitbucketObj.get_tag_info(PREVIOUS_INTERNAL_BUILD_ID)
                PREVIOUS_REPO_COMMITID = tag_info['latestCommit']
                print("Latest Tag Info:" + PREVIOUS_REPO_COMMITID)
                REPO_COMMITID = bitbucketObj.get_branch_info(REPO_BRANCH)
                print("Current Commitid:" + REPO_COMMITID)
                BUILD_TIMESTAMP = gen_build_time()
                print("Current Build Time: " + BUILD_TIMESTAMP)
                matched_sections = PREVIOUS_INTERNAL_BUILD_ID.split("-")[:-1]
                matched_sections.append(BUILD_TIMESTAMP)
                INTERNAL_BUILD_ID = "-".join(matched_sections)
                if (PREVIOUS_REPO_COMMITID == REPO_COMMITID):
                    SAME_COMMITID_BUILD = 1
                else:
                    SAME_COMMITID_BUILD = 0
                output_groovy = "internal_build_id.groovy"
                variables = {'REPO_BRANCH': REPO_BRANCH,
                             'REPO_COMMITID': REPO_COMMITID,
                             'BUILD_TIMESTAMP': BUILD_TIMESTAMP,
                             'PREVIOUS_REPO_COMMITID': PREVIOUS_REPO_COMMITID,
                             'PREVIOUS_INTERNAL_BUILD_ID': PREVIOUS_INTERNAL_BUILD_ID,
                             'INTERNAL_BUILD_ID': INTERNAL_BUILD_ID,
                             'SAME_COMMITID_BUILD': SAME_COMMITID_BUILD}
                write_to_file(variables, output_groovy)
        else:
            print("Couldn't find PREVIOUS_INTERNAL_BUILD_ID!")
            sys.exit(1)
    except Exception as ex:
        logging.error(ex)
        sys.exit(1)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('command', choices=['apply_server_tag','apply_local_tag','get_changelog','get_submodule_changelog','add_comment','add_tasks','get_build_status','get_submodule_diff','format_patch','update_hooks','get_server_tag','get_prj_permissions','get_repo_permissions','gen_buildinfo'])
    parser.add_argument('--bitbucket_url', help='bitbucket url', default=config.bitbucket_url)
    parser.add_argument('--bitbucket_user', help='bitbucket user', default=config.bitbucket_user)
    parser.add_argument('--bitbucket_password', help='bitbucket password', default=config.bitbucket_password)
    parser.add_argument('--bitbucket_project', help='bitbucket project', default=config.bitbucket_project)
    parser.add_argument('--bitbucket_repo', help='bitbucket repo', default=config.bitbucket_repo)
    parser.add_argument('--tag', help='tag name' )
    parser.add_argument('--match', help='Only consider tags matching the given glob pattern')
    parser.add_argument('--branch', help='branch name')
    parser.add_argument('--commit', help='commitid which be tagged')
    parser.add_argument('--msg', help='tag message',default='null')
    parser.add_argument('--ws', help='repo address',default='./')
    parser.add_argument('--since', help='since branch or tag or commit for compare')
    parser.add_argument('--until', help='until branch or tag or commit for compare')
    parser.add_argument('--since_swbom', help='since swbom with submodules for compare')
    parser.add_argument('--until_swbom', help='until swbom with submodules for compare', default='swbom.json')
    parser.add_argument('--prid', help='pull request id')
    parser.add_argument('--prcomment', help='pull request comment')
    parser.add_argument('--commitid', help='commitid')
    parser.add_argument('--submodule_path', help='the submodule path', default='built-in_quality')
    parser.add_argument('--hook_key', help='the hook key', default='com.isroot.stash.plugin.yacc:yaccHook')
    parser.add_argument('--hook_data', help='the hook data', default='{"committerEmailRegex":".*@((in|cn|de|us|vn|es|se|bcn).bosch|thundersoft|etas).com"}')
    parser.add_argument('--permission_key', choices=['groups','users'], default='groups')
    parser.add_argument('--project', help='Project Name', default='WAVE3' )
    parser.add_argument('--domain', help='JENKINS_BUILD_DOMAIN', default='CCPLEX')
    parsed_args = parser.parse_args()
    main(parsed_args)
