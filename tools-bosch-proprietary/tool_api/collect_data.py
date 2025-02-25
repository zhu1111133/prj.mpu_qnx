#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import os
import sys
import json
import logging
import argparse
import config
from mysql_opt import selfdb_opt
logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)s] %(filename)s:[%(lineno)d] - %(message)s', datefmt='%d-%b-%y %H:%M:%S')

def main(args):
    try:
        if args.command == 'collect_to_db':
            if not args.changelog:
                logging.error('changelog variable is necessary')
                sys.exit(1)
            if not args.subchangelog:
                logging.error('subchangelog variable is necessary')
                sys.exit(1)
            if not args.project:
                logging.error('project variable is necessary')
                sys.exit(1)
            if not args.domain:
                logging.error('domain variable is necessary')
                sys.exit(1)
            if not args.internal_build_id:
                logging.error('internal_build_id variable is necessary')
                sys.exit(1)
            if args.changelog != 'null':
                changelog = eval(args.changelog)
                for change in changelog:
                    visitDb = selfdb_opt()
                    visitDb.insert_changelog2(args.internal_build_id,args.project,args.domain,changelog[change]['repository'],'root',changelog[change]['id'],changelog[change]['author'],changelog[change]['ticket'],changelog[change]['message'],changelog[change]['time'])
            if args.subchangelog != 'null':
                subchangelog = eval(args.subchangelog)
                for change in subchangelog:
                    visitDb = selfdb_opt()
                    visitDb.insert_changelog2(args.internal_build_id,args.project,args.domain,subchangelog[change]['repository'],'child',subchangelog[change]['id'],subchangelog[change]['author'],subchangelog[change]['ticket'],subchangelog[change]['message'],subchangelog[change]['time'])
            sys.exit(0)
        elif args.command == 'collect_daily_status':
            if not args.project:
                logging.error('project variable is necessary')
                sys.exit(1)
            if not args.internal_build_id:
                logging.error('internal_build_id variable is necessary')
                sys.exit(1)
            if not args.buildURL:
                logging.error('buildURL variable is necessary')
                sys.exit(1)
            if not args.buildDatetime:
                logging.error('buildDatetime variable is necessary')
                sys.exit(1)
            if not args.status:
                logging.error('status variable is necessary')
                sys.exit(1)
            visitDb = selfdb_opt()
            visitDb.insertDailyBuildStatus(args.project,args.internal_build_id,args.buildURL,args.buildDatetime,args.status)
            sys.exit(0)
        elif args.command == 'collect_variant_status':
            if not args.variant:
                logging.error('variant variable is necessary')
                sys.exit(1)
            if not args.internal_build_id:
                logging.error('internal_build_id variable is necessary')
                sys.exit(1)
            if not args.status:
                logging.error('status variable is necessary')
                sys.exit(1)
            if not args.buildURL:
                joburl = 'the same as buildid joburl'
            else:
                joburl = args.buildURL
            visitDb = selfdb_opt()
            visitDb.insertDailyVariantStatus(args.internal_build_id,args.variant,joburl,args.status)
            sys.exit(0)
        else:
            sys.exit(1)
    except Exception as ex:
        logging.error(ex)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('command', choices=['collect_to_db','collect_asw_to_db','collect_daily_status','collect_variant_status'])
    parser.add_argument('--changelog', help='the changelog')
    parser.add_argument('--subchangelog', help='the subchangelog')
    parser.add_argument('--project', help='the project', default=config.project)
    parser.add_argument('--domain', help='the domain', default=config.domain)
    parser.add_argument('--internal_build_id', help='the internal_build_id')
    parser.add_argument('--buildURL', help='the buildURL', default=os.environ.get('BUILD_URL'))
    parser.add_argument('--buildDatetime', help='the buildDatetime', default=os.environ.get('BUILD_TIMESTAMP'))
    parser.add_argument('--status', help='the status')
    parser.add_argument('--variant', help='the variant')
    parsed_args = parser.parse_args()
    main(parsed_args)