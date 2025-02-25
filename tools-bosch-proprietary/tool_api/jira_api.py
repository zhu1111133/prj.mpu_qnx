#!/usr/bin/env python3
#https://inside-docupedia.bosch.com/confluence/display/rbjira/Accessing+JIRAs+REST+API
# -*- coding: utf-8 -*-
import os
import sys
import time
import json
import base64
import requests
import logging
import argparse
import config
logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)s] %(filename)s:[%(lineno)d] - %(message)s', datefmt='%d-%b-%y %H:%M:%S')

class Jira_Api_Helper():
    def __init__(self,args):
        self.url = args.jira_url
        self.auth = args.jira_user + ':' + args.jira_password
        
        #self.auth_basic = "Basic " + str(base64.b64encode(bytes(self.auth,'utf-8' )),'utf-8' )
        self.auth_basic = "Bearer " + args.jira_password
        
        self.headers = {"Authorization": self.auth_basic }
        #self.headers = {"Authorization":"Bearer MTg5NjYyOTk2NDc1OnJ+RlNRtK+wdsFpTJgQ0PddvJmt" }

        self.jira_project_key = config.jira_project_key
        self.jira_project_id = config.jira_project_id

    def _parse_ticket(self,ticket,rep):
        try:
            if rep.get('key'):
                if rep.get('key') == ticket:
                    key = ticket
                else:
                    key = "{} changes to {}".format(ticket,rep.get('key'))
            else:
                key = ticket
            try:
                if rep.get('fields').get('summary'):
                    summary = rep.get('fields').get('summary')
                else:
                    summary = 'not found'
            except Exception as ex:
                summary = 'not found'
            try:
                if rep.get('fields').get('assignee').get('displayName'):
                    assignee = rep.get('fields').get('assignee').get('displayName')
                else:
                    assignee = 'not found'
            except Exception as ex:
                assignee = 'not found'
            try:
                if rep.get('fields').get('creator').get('displayName'):
                    creator = rep.get('fields').get('creator').get('displayName')
                else:
                    creator = 'not found'
            except Exception as ex:
                creator = 'not found'
            try:
                if rep.get('fields').get('creator').get('name'):
                    creatoraccount = rep.get('fields').get('creator').get('name')
                else:
                    creatoraccount = 'not found'
            except Exception as ex:
                creatoraccount = 'not found'
            try:
                if rep.get('fields').get('issuetype').get('name'):
                    type = rep.get('fields').get('issuetype').get('name')
                else:
                    type = 'not found'
            except Exception as ex:
                type = 'not found'
            try:
                if rep.get('fields').get('status').get('name'):
                    status = rep.get('fields').get('status').get('name')
                else:
                    status = 'not found'
            except Exception as ex:
                status = 'not found'
            ticket_dict = {'key':key,'summary':summary,'assignee':assignee,'creator':creator,'creatoraccount':creatoraccount,'type':type,'status':status}
        except Exception as ex:
            logging.error(ex)
            ticket_dict = {'key':ticket,'summary':'not found','assignee':'not found','creator':'not found','creatoraccount':'not found','type':'not found','status':'not found'}
        finally:
            return ticket_dict

    def get_ticket(self,ticket):
        ticketdetail = dict()
        try:
            url = '{}issue/{}'.format(self.url,ticket)
            #url = 'https://rb-tracker.bosch.com/tracker08/rest/api/2/issue/MTCHJX-660'
            response = requests.request("GET", url, headers=self.headers)
            logging.info(response.text)
            if response.status_code == 200:
                rep = json.loads(response.text)
                ticketdetail = self._parse_ticket(ticket,rep)
            else:
                ticketdetail = {'key':ticket,'summary':'not found','assignee':'not found','creator':'not found','creatoraccount':'not found','type':'not found','status':'not found'}
        except Exception as ex:
            logging.error(ex)
            ticketdetail = {'key':ticket,'summary':'not found','assignee':'not found','creator':'not found','creatoraccount':'not found','type':'not found','status':'not found'}
        finally:
            return ticketdetail

    def apply_version(self,version,release_date):
        try:
            rtn = False
            url = '{}version'.format(self.url)
            print(url)
            self.headers.update({"Accept": "application/json"})
            self.headers.update({"Content-Type": "application/json"})
            data = json.dumps({"description":version,"name":version,"archived":"false","released":"false","releaseDate":release_date,"project":self.jira_project_key,"projectId":self.jira_project_id})
            response = requests.request("POST", url, data=data, headers=self.headers)
            logging.info(response.status_code)
            logging.info(response.text)
            if response.status_code == 201:
                rtn = True
        except Exception as ex:
            logging.error(ex)
        finally:
            return rtn

    def _update_assignee(self,ticket,assignee):
        try:
            rtn = False
            url = '{}issue/{}/assignee'.format(self.url,ticket)
            self.headers.update({"Accept": "application/json"})
            self.headers.update({"Content-Type": "application/json"})
            data = json.dumps({"name":assignee})
            response = requests.request("PUT", url, data=data, headers=self.headers)
            logging.info(response.status_code)
            if response.status_code == 204:
                rtn = True
        except Exception as ex:
            logging.error(ex)
        finally:
            return rtn

    def _update_fixversion(self,ticket,version):
        try:
            rtn = False
            url = '{}issue/{}'.format(self.url,ticket)
            self.headers.update({"Accept": "application/json"})
            self.headers.update({"Content-Type": "application/json"})
            data = json.dumps({"fields": {"fixVersions":[{"name":version}]}})
            response = requests.request("PUT", url, data=data, headers=self.headers)
            logging.info(response.status_code)
            if response.status_code == 204:
                rtn = True
        except Exception as ex:
            logging.error(ex)
        finally:
            return rtn
       
    def _update_status(self,ticket):
        try:
            rtn = False
            url = '{}issue/{}/transitions'.format(self.url,ticket)
            logging.info(url)
            self.headers.update({"Accept": "application/json"})
            self.headers.update({"Content-Type": "application/json"})
            #id 141 from in implementation to analyzed
            #id 151 from in implementation to implemented
            data = json.dumps({"transition":{"id": "151" }})
            # 打印 data 和 headers
            print(f'Data: {data}')
            print(f'headers: {self.headers}')
            response = requests.request("POST", url, data=data, headers=self.headers)
            logging.info(response.status_code)
            if response.status_code == 204:
                rtn = True
        except Exception as ex:
            logging.error(ex)
        finally:
            return rtn

    def update_ticket(self,ticket,version):
        ticketdetail = dict()
        autoupdate_ticketdetail = dict()
        try:
            url = '{}issue/{}'.format(self.url,ticket)
            response = requests.request("GET", url, headers=self.headers)
            #logging.info(response.text)
            if response.status_code == 200:
                rep = json.loads(response.text)
                ticketdetail = self._parse_ticket(ticket,rep)
            else:
                ticketdetail = {'key':ticket,'summary':'not found','assignee':'not found','creator':'not found','creatoraccount':'not found','type':'not found','status':'not found'}
            if ticketdetail['type'] == 'Problem' and ticketdetail['status'] == 'In Implementation':
                logging.info(f'{ticket} need update')
                if self._update_status(ticket):
                    logging.info(f'{ticket} _update_status success')
                    ticketdetail['newstatus'] = 'Implemented'
                else:
                    logging.info(f'{ticket} _update_status failed')
                    ticketdetail['newstatus'] = 'False'
                if self._update_assignee(ticket,ticketdetail['creatoraccount']):
                    logging.info(f'{ticket} _update_assignee success')
                    ticketdetail['newassignee'] = ticketdetail['creator']
                else:
                    logging.info(f'{ticket} _update_assignee failed')
                    ticketdetail['newassignee'] = 'False'
                if self._update_fixversion(ticket,version):
                    logging.info(f'{ticket} _update_fixversion success')
                    ticketdetail['newversion'] = version
                else:
                    logging.info(f'{ticket} _update_fixversion failed')
                    ticketdetail['newversion'] = 'False'
                if ticketdetail['newversion'] != 'False' or ticketdetail['newversion'] != 'False' or ticketdetail['newstatus'] != 'False':
                    autoupdate_ticketdetail = ticketdetail
            else:
                logging.info(f'{ticket} no update')
        except Exception as ex:
            logging.error(ex)
        finally:
            return autoupdate_ticketdetail

def check_size(input):
    if len(str(input)) >= 65535:
        output = r'have to reset as too long to load into groovy'
        logging.info(output)
    else:
        output = input
    return output

def write_autoupdate_ticket(tickets):
    try:
        TABLE = """<table>
    <tr>
        <th> KEY </th>
        <th> TYPE </th>
        <th> NEWSTATUS </th>
        <th> SUMMARY </th>
        <th> VERSION </th>
        <th> NEWASSIGNEE </th>
    </tr>"""
        for ticket in tickets:
            TABLE += """<tr>
                    <td>{}</td>
                    <td>{}</td>
                    <td>{}</td>
                    <td>{}</td>
                    <td>{}</td>
                    <td>{}</td>
                </tr>""".format(ticket['key'],ticket['type'],ticket['newstatus'],ticket['summary'],ticket['newversion'],ticket['newassignee'])
        TABLE += """</table><br>"""
        output= open('autoupdate_ticket.html', "w")
        output.write(config.TABLE_CSS)
        output.write(TABLE)
        output.close()
        output= open('autoupdate_ticket_detail.groovy', "w")
        output.write("env.AUTOUPDATE_TICKET_DETAIL=\'\'\'{}\'\'\'".format(check_size(TABLE)))
        output.close()
        return True
    except Exception as ex:
        logging.error(ex)
        return False

def write_ticket(tickets):
    try:
        TABLE = """<table>
    <tr>
        <th> KEY </th>
        <th> TYPE </th>
        <th> STATUS </th>
        <th> SUMMARY </th>
        <th> CREATOR </th>
        <th> ASSIGNEE </th>
    </tr>"""
        for ticket in tickets:
            TABLE += """<tr>
                    <td>{}</td>
                    <td>{}</td>
                    <td>{}</td>
                    <td>{}</td>
                    <td>{}</td>
                    <td>{}</td>
                </tr>""".format(ticket['key'],ticket['type'],ticket['status'],ticket['summary'],ticket['creator'],ticket['assignee'])
        TABLE += """</table><br>"""
        output= open('ticket.html', "w")
        output.write(config.TABLE_CSS)
        output.write(TABLE)
        output.close()
        output= open('ticket_detail.groovy', "w")
        output.write("env.TICKET_DETAIL=\'\'\'{}\'\'\'".format(check_size(TABLE)))
        output.close()
        return True
    except Exception as ex:
        logging.error(ex)
        return False




def main(args):
    try:
        if args.command == 'get_ticket':
            ticket_detail = list()
            if not args.ticket:
                logging.error('ticket variable is necessary for get_ticket')
                sys.exit(1)
            if args.ticket == 'null':
                TABLE = """<br>NO TICKET FOUND<br>"""
                output= open('ticket.html', "w")
                output.write(TABLE)
                output.close()
                output= open('ticket_detail.groovy', "w")
                output.write("env.TICKET_DETAIL=\'\'\'{}\'\'\'".format(TABLE))
                output.close()
                sys.exit(0)
            else:
                for t in set(args.ticket.split(',')):
                    jiraObj = Jira_Api_Helper(args)
                    ticket_detail.append(jiraObj.get_ticket(t))
                logging.info(ticket_detail)
                if write_ticket(ticket_detail):
                    logging.info('get_ticket success')
                    sys.exit(0)
                else:
                    logging.error('get_ticket failed')
                    TABLE = """<br>no ticket list due to call jira_api failed and skip this step<br>"""
                    output= open('ticket.html', "w")
                    output.write(TABLE)
                    output.close()
                    output= open('ticket_detail.groovy', "w")
                    output.write("env.TICKET_DETAIL=\'\'\'{}\'\'\'".format(TABLE))
                    output.close()
                    sys.exit(0)
        elif args.command == 'update_ticket':
            autoupdate_ticket_detail = list()
            if not args.version:
                logging.error('version variable is necessary for apply_version')
                sys.exit(1)
            if not args.ticket:
                logging.error('ticket variable is necessary for get_ticket')
                sys.exit(1)
            if args.ticket == 'null':
                TABLE = """<br>NO AUTOUPDATE TICKET FOUND<br>"""
                output= open('autoupdate_ticket.html', "w")
                output.write(TABLE)
                output.close()
                output= open('autoupdate_ticket_detail.groovy', "w")
                output.write("env.AUTOUPDATE_TICKET_DETAIL=\'\'\'{}\'\'\'".format(TABLE))
                output.close()
                sys.exit(0)
            else:
                for t in set(args.ticket.split(',')):
                    jiraObj = Jira_Api_Helper(args)
                    ticket_detail = jiraObj.update_ticket(t,args.version)
                    if ticket_detail:
                        autoupdate_ticket_detail.append(ticket_detail)
                logging.info(autoupdate_ticket_detail)
                if autoupdate_ticket_detail:
                    if write_autoupdate_ticket(autoupdate_ticket_detail):
                        logging.info('update_ticket success')
                        sys.exit(0)
                    else:
                        logging.error('update_ticket failed')
                        TABLE = """<br>no update ticket list due to call jira_api failed and skip this step<br>"""
                        output= open('autoupdate_ticket.html', "w")
                        output.write(TABLE)
                        output.close()
                        output= open('autoupdate_ticket_detail.groovy', "w")
                        output.write("env.AUTOUPDATE_TICKET_DETAIL=\'\'\'{}\'\'\'".format(TABLE))
                        output.close()
                        sys.exit(0)
                else:
                    TABLE = """<br>NO AUTOUPDATE TICKET FOUND<br>"""
                    output= open('autoupdate_ticket.html', "w")
                    output.write(TABLE)
                    output.close()
                    output= open('autoupdate_ticket_detail.groovy', "w")
                    output.write("env.AUTOUPDATE_TICKET_DETAIL=\'\'\'{}\'\'\'".format(TABLE))
                    output.close()
                    sys.exit(0)
        elif args.command == 'apply_version':
            if not args.version:
                logging.error('version variable is necessary for apply_version')
                sys.exit(1)
            try:
                date_string = args.version.split('-')[-1][0:8]
                release_date = '{}-{}-{}'.format(date_string[0:4],date_string[4:6],date_string[6:8])
                release_date = time.strftime('%Y-%m-%d', time.localtime(time.time()))
            except Exception as ex:
                logging.error(ex)
                release_date = time.strftime('%Y-%m-%d', time.localtime(time.time()))
            print(release_date)
            print("1111")
            jiraObj = Jira_Api_Helper(args)
            if jiraObj.apply_version(args.version,release_date):
                logging.info('apply_version success')
                sys.exit(0)
            else:
                logging.error('apply_version failed')
                sys.exit(0)
        else:
            sys.exit(1)
    except Exception as ex:
        logging.exception(ex)
        sys.exit(1)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('command', choices=['get_ticket','apply_version','update_ticket'])
    parser.add_argument('--jira_url', help='jira url', default=config.jira_url)
    parser.add_argument('--jira_user', help='jira user', default=config.jira_user)
    parser.add_argument('--jira_password', help='jira password', default=config.jira_password)
    parser.add_argument('--ticket', help='tickets separated by commas' )
    parser.add_argument('--version', help='internal build id' )
    parsed_args = parser.parse_args()
    print(config.jira_url)
    print(config.jira_user)
    main(parsed_args)
