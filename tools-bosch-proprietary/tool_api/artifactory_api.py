#!/usr/bin/env python3
#https://www.cnpython.com/pypi/artifactor
# -*- coding: utf-8 -*-
import os,sys
import logging
import argparse
import config

try:
    from artifactory import ArtifactoryPath
except Exception as ex:
    logging.warning(ex)
    os.system('pip3 install --exists-action i dohq-artifactory')
    from artifactory import ArtifactoryPath
import requests.packages.urllib3 as urllib3
urllib3.disable_warnings()
logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)s] %(filename)s:[%(lineno)d] - %(message)s', datefmt='%d-%b-%y %H:%M:%S')


class ArtifactoryClient(object):
    def __init__(self):
        self.artifact = ArtifactoryPath(artifactory_dx, auth=(config.artifactory_user, config.artifactory_token), verify=False)

    def stat(self):
        return self.artifact.stat()

    def download_file(self, file):
        try:
            with self.artifact.open() as fd:
                with open(file, "wb") as out:
                    out.write(fd.read())
            logging.info('download success')
            sys.exit(0)
        except Exception as ex:
            logging.info('download failed')
            logging.error(ex)
            sys.exit(1)

    def upload_file(self, file):
        try:
            self.artifact.deploy_file(file)
            logging.info('upload success')
            return True
        except Exception as ex:
            logging.info('upload failed')
            logging.warning(ex)
            return False


def main(args):
    if not args.artifactory_file:
        logging.error('artifactory_file is necessary')
        sys.exit(1)
    try:
        global artifactory_dx
        if args.artifactory_url.endswith('/'):
            args.artifactory_url = args.artifactory_url[:-1]
        #artifactory_dx = args.artifactory_url + '/artifactory/' + os.path.normpath(args.artifactory_file) + '/'
        #artifactoryObj = ArtifactoryClient()
        if args.command == 'download':
            artifactory_dx = args.artifactory_url + '/artifactory/' + os.path.normpath(args.artifactory_file) + '/'
            artifactoryObj = ArtifactoryClient()
            artifactoryObj.download_file(args.local_file )
        elif args.command == 'upload':
            if args.local_file:
                artifactory_dx = args.artifactory_url + '/artifactory/' + os.path.normpath(args.artifactory_file) + '/'
                artifactoryObj = ArtifactoryClient()
                if artifactoryObj.upload_file(args.local_file):
                    sys.exit(0)
                else:
                    try:
                        cmd = ''' curl -H X-JFrog-Art-Api:%s --ssl-no-revoke -T $s $s/artifactory/$s '''%(config.artifactory_token,args.local_file,config.artifactory_url,args.artifactory_file)
                        logging.info(cmd)
                        if config.bash_check_output(cmd) != 'False':
                            sys.exit(0)
                        else:
                            sys.exit(1)
                    except Exception as ex:
                        logging.error(ex)
                        sys.exit(1)
            elif args.local_directory:
                for dirpath, dirnames, filenames in os.walk(args.local_directory):
                    for filename in filenames:
                        logging.info('upload file: %s'%filename)
                        artifactory_dx = args.artifactory_url + '/artifactory/' + os.path.normpath(args.artifactory_file) + '/' + filename
                        artifactoryObj = ArtifactoryClient()
                        try:
                            if artifactoryObj.upload_file(args.local_directory +'/' + filename):
                                pass
                            else:
                                try:
                                    cmd = ''' curl -H X-JFrog-Art-Api:%s --ssl-no-revoke -T $s $s/artifactory/$s '''%(config.artifactory_token,args.local_directory +'/' + filename,config.artifactory_url,os.path.normpath(args.artifactory_file) + '/' + filename)
                                    logging.info(cmd)
                                    if config.bash_check_output(cmd) != 'False':
                                        sys.exit(0)
                                    else:
                                        sys.exit(1)
                                except Exception as ex:
                                    logging.error(ex)
                                    sys.exit(1)
                        except Exception as ex:
                            logging.error(ex)
                            sys.exit(1)
                sys.exit(0)
            else:
                logging.error('local_file or local_directory is necessary for upload')
                sys.exit(1)
        elif args.command == 'stat':
            logging.info(artifactoryObj.stat())
            sys.exit(0)
        else:
            sys.exit(1)
    except Exception as ex:
        logging.error(ex)
        sys.exit(1)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('command', choices=['upload', 'download', 'stat'])
    parser.add_argument('--artifactory_url', help='artifactory url', default=config.artifactory_url)
    parser.add_argument('--artifactory_user', help='artifactory user', default=config.artifactory_user)
    parser.add_argument('--artifactory_token', help='artifactory token', default=config.artifactory_token)
    parser.add_argument('--artifactory_file', help='artifactory file', default='xcw3-release-local/VRTE/R22-04/README')
    parser.add_argument('--local_file', help='local file')
    parser.add_argument('--local_directory', help='local directory')
    parsed_args = parser.parse_args()
    main(parsed_args)
