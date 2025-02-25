#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import os
import sys
import json
import logging
import argparse
from mysql_opt import selfdb_opt
logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)s] %(filename)s:[%(lineno)d] - %(message)s', datefmt='%d-%b-%y %H:%M:%S')


def main(args):
    try:
        if args.command == 'parse_PR':
            if not args.branches:
                logging.error('branches variable is necessary')
                sys.exit(1)
            if not args.variants:
                logging.error('variants variable is necessary')
                sys.exit(1)
            if not args.types:
                logging.error('types variable is necessary')
                sys.exit(1)
            if not args.prcomment:
                logging.error('prcomment variable is necessary')
                sys.exit(1)
            if not args.domain:
                logging.error('domain variable is necessary')
                sys.exit(1)
            if not args.PR_STATE:
                logging.error('PR_STATE variable is necessary')
                sys.exit(1)
            if not args.PR_TO_REF:
                logging.error('PR_TO_REF variable is necessary')
                sys.exit(1)
            if args.domain == 'CCPLEX':
                if not args.hardwares:
                    logging.error('hardwares variable is necessary')
                    sys.exit(1)
                if not args.scenarios:
                    logging.error('scenarios variable is necessary')
                    sys.exit(1)
            if args.domain == 'MCUCHERY':
                if not args.scenarios:
                    logging.error('scenarios variable is necessary')
                    sys.exit(1)
            branches = args.branches.split(',')
            variants = args.variants.split(',')
            types = args.types.split(',')
            build = False
            variant = variants[0]
            type = types[0]
            if args.domain == 'CCPLEX':
                hardwares = args.hardwares.split(',')
                scenarios = args.scenarios.split(',')
                sop_types = args.sop_types.split(',')
                signed_types = args.signed_types.split(',')
                build_projects = args.build_projects.split(',')
                hardware = hardwares[0]
                scenario = scenarios[0]
                sop_type = sop_types[0]
                signed_type = signed_types[0]
                build_project = build_projects[0]
            if args.domain == 'NETCOM':
                aos_versions = args.aos_versions.split(',')
                operation_systems = args.operation_systems.split(',')
                scenarios = args.scenarios.split(',')
                ros_types = args.ros_types.split(',')
                insertions = args.insertions.split(',')
                build_projects = args.build_projects.split(',')

                aos = aos_versions[0]
                oprsym = operation_systems[0]
                scenario = scenarios[0]
                ros = ros_types[0]
                insertion = insertions[0]
                build_project = build_projects[0]

            if args.domain == 'MCUCHERY':
                scenarios = args.scenarios.split(',')
                signed_types = args.signed_types.split(',')
                scenario = scenarios[0]
                signed_type = signed_types[0]
            deploy = 0
            OTA = 0
            otaid = ''
            if args.PR_STATE == 'OPEN' and args.PR_TO_REF in branches:
                if args.prcomment == 'null':
                    build = True
                else:
                    for i in args.prcomment.split():
                        if 'VERIFY' in i:
                            build = True
                            comment = i.split('-')
                            for c in comment:
                                if c == 'DEPLOY':
                                    deploy = 1
                                if c in variants:
                                    variant = c
                                # if c in types:
                                #     type = c
                                if args.domain == 'CCPLEX':
                                    if c in hardwares:
                                        hardware = c
                                    if c in scenarios:
                                        scenario = c
                                    if c in sop_types:
                                        sop_type = c
                                    if c in signed_types:
                                        signed_type = c
                                    if c in types:
                                         type = c
                                    if c in build_projects:
                                         build_project = c
                                if args.domain == 'NETCOM':
                                    if c in aos_versions:
                                        aos = c
                                    if c in operation_systems:
                                        oprsym = c
                                    if c in types:
                                         type = c
                                    if c in scenarios:
                                         scenario = c
                                    if c in ros_types:
                                         ros = c
                                    if c in insertions:
                                         insertion = c
                                    if c in build_projects:
                                         build_project = c
                                    
                                if args.domain == 'MCUCHERY':
                                    if c in scenarios:
                                        scenario = c
                                    if c in signed_types:
                                        signed_type = c
                                    if c in types:
                                        type = c
                        if '[OTA]' in i:
                            OTA = 1
                            otaid = i.split('-[OTA]-')[-1]
                            logging.info(otaid)
            else:
                logging.warning('the target branch is wrong or the PR status is wrong')
            try:
                output= open('pr.groovy', "w")
                if build:
                    output.write(f'env.build=1\n')
                else:
                    output.write(f'env.build=0\n')
                output.write(f'env.OTA=%s\n'%(OTA))
                output.write(f'env.deploy=%s\n'%(deploy))
                output.write(f'env.otaid=\'%s\'\n'%(otaid))
                output.write(f'env.variant=\'%s\'\n'%(variant))
                output.write(f'env.type=\'%s\'\n'%(type))
                if args.domain == 'CCPLEX':
                    output.write(f'env.hardware=\'%s\'\n'%(hardware))
                    output.write(f'env.scenario=\'%s\'\n'%(scenario))
                    output.write(f'env.sop_type=\'%s\'\n'%(sop_type))
                    output.write(f'env.signed_type=\'%s\'\n'%(signed_type))
                    output.write(f'env.build_project=\'%s\'\n'%(build_project))
                if args.domain == 'NETCOM':
                    output.write(f'env.aos=\'%s\'\n'%(aos))
                    output.write(f'env.os=\'%s\'\n'%(oprsym))
                    output.write(f'env.scenario=\'%s\'\n'%(scenario))
                    output.write(f'env.ros=\'%s\'\n'%(ros))
                    output.write(f'env.insertion=\'%s\'\n'%(insertion))
                    output.write(f'env.prj=\'%s\'\n'%(build_project))
                if args.domain == 'MCUCHERY':
                    output.write(f'env.scenario=\'%s\'\n'%(scenario))
                    output.write(f'env.signed_type=\'%s\'\n'%(signed_type))
                output.close()
                sys.exit(0)
            except Exception as ex:
                logging.error(ex)
                sys.exit(1)
        elif args.command == 'notify':
            if not args.JENKINS_BUILD_ID or not args.PR_AUTHOR or not args.PR_COMMENT or not args.PR_COMMITID or not args.PR_DESCRIPTION or not args.PR_FROM_REF or not args.PR_ID or not args.PR_PROJECT or not args.PR_REPO or not args.PR_STATE or not args.PR_TITLE or not args.PR_TO_REF or not args.BUILD_STATUS:
                logging.error('PR info is necessary')
                sys.exit(1)
            visitDb = selfdb_opt()
            visitDb.insert_PR(args.JENKINS_BUILD_ID, args.PR_AUTHOR ,args.PR_COMMENT ,args.PR_COMMITID ,args.PR_DESCRIPTION ,args.PR_FROM_REF ,args.PR_ID ,args.PR_PROJECT ,args.PR_REPO ,args.PR_STATE ,args.PR_TITLE ,args.PR_TO_REF ,args.BUILD_STATUS)
            sys.exit(0)
        elif args.command == 'notifyresult':
            if not args.JENKINS_BUILD_ID or not args.BUILD_STATUS:
                logging.error('PR info is necessary')
                sys.exit(1)
            visitDb = selfdb_opt()
            visitDb.update_PR(args.JENKINS_BUILD_ID ,args.BUILD_STATUS)
            sys.exit(0)
        else:
            sys.exit(1)
    except Exception as ex:
        logging.error(ex)
        sys.exit(1)

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('command', choices=['parse_PR','notify','notifyresult'])
    parser.add_argument('--variants', help='the variants', default='WAVE3.3_P,WAVE3.3_S')
    parser.add_argument('--types', help='the types', default='dev,debug,release')
    parser.add_argument('--hardwares', help='the hardwares', default='A1,B0')
    parser.add_argument('--scenarios', help='the scenarios', default='standard,dv,pv')
    parser.add_argument('--sop_types', help='the sop types', default='eng,sop')
    parser.add_argument('--build_projects', help='the build projects', default='E0X_EEA5_0,E0X_EEA4_X')
    parser.add_argument('--signed_types', help='the signed types', default='unsigned,signed')
    parser.add_argument('--safeties', help='the safeties', default='nonsafety,safety')
    parser.add_argument('--operation_systems', help='the os for NMW', default='qnx')
    parser.add_argument('--aos_versions', help='the aos version for MW', default='aos_2305.3.3')
    parser.add_argument('--ros_types', help='the ros types for MW', default='off')
    parser.add_argument('--insertions', help='the function insertion for MW', default='off')
    parser.add_argument('--domain', help='the jenkins build domain', default='MCU')
    parser.add_argument('--branches', help='the branches', default='develop,develop_6.0.4')
    parser.add_argument('--prcomment', help='the PR latest comment')
    parser.add_argument('--PR_AUTHOR', help='the PR Author')
    parser.add_argument('--PR_COMMENT', help='the PR infos')
    parser.add_argument('--PR_COMMITID', help='the PR Current Commit ID')
    parser.add_argument('--PR_DESCRIPTION', help='the PR description')
    parser.add_argument('--PR_FROM_REF', help='the PR source branch name')
    parser.add_argument('--PR_ID', help='the PR ID number')
    parser.add_argument('--PR_PROJECT', help='the PR project name')
    parser.add_argument('--PR_REPO', help='the PR repo name')
    parser.add_argument('--PR_STATE', help='the PR status')
    parser.add_argument('--PR_TITLE', help='the PR title')
    parser.add_argument('--PR_TO_REF', help='the PR target branch name')
    parser.add_argument('--BUILD_STATUS', help='the PR build status')
    parser.add_argument('--JENKINS_BUILD_ID', help='the PR jenkins build number')
    parsed_args = parser.parse_args()
    main(parsed_args)
