#!/usr/bin/env python3
# -*- coding: utf-8 -*-
#import MySQLdb for python2.7
import pymysql
#pymysql.install_as_MySQLdb()
import sys,re
import time,datetime
import config
import logging


MYSQL_HOST = config.mysql_host
MYSQL_DATABASE = config.mysql_database
MYSQL_USER = config.mysql_user
MYSQL_PASSWORD = config.mysql_password
MYSQL_PORT = int(config.mysql_port)

class selfdb_opt(object):
    def __init__(self):
        try:
            self.__connCheck = pymysql.connect(host=MYSQL_HOST, port=MYSQL_PORT, user=MYSQL_USER, password=MYSQL_PASSWORD, database=MYSQL_DATABASE, charset="utf8")
        except Exception as e:
            logging.error("connect mysql database failed.")

    def __closeDB(self):
        if self.__connCheck:
            self.__connCheck.close()

    def __getCurrentTimeStr(self):
        return time.strftime('%Y-%m-%d %H:%M:%S',time.localtime(time.time()))

    def __executeSqlCmd(self, tableName, cmd):
        try:
            connCursor = self.__connCheck.cursor()
            connCursor.execute(cmd)
            self.__connCheck.commit()
            result = True
        except Exception as e:
            result = False
            logging.warn(cmd)
            logging.error("__executeSqlCmd table %s failed, ret = %s" %(tableName, e.args[0]))
            self.__connCheck.rollback()
        finally:
            connCursor.close()
            self.__connCheck.close()
            return result

    def __executeAutoIncrInsertSqlCmd(self, tableName, cmd):
        primaryKeyId = 0
        try:
            connCursor = self.__connCheck.cursor()
            connCursor.execute(cmd)
            self.__connCheck.commit()
            primaryKeyId = int(connCursor.lastrowid)
        except Exception as e:
            logging.warn(cmd)
            self.__connCheck.rollback()
            logging.error("__executeAutoIncrInsertSqlCmd table %s failed, ret = %s" %(tableName, e.args[0]))
        finally:
            connCursor.close()
            self.__connCheck.close()
            return primaryKeyId

    def __fetchFirstMatchInfoFromDb(self, tableName, cmd):
        try:
            connCursor = self.__connCheck.cursor()
            connCursor.execute(cmd)
            row = connCursor.fetchone()
        except Exception as e:
            logging.warn(cmd)
            logging.error("__fetchFirstMatchInfoFromDb table %s failed, ret = %s" %(tableName, e.args[0]))
            row = ()
        finally:
            connCursor.close()
            self.__connCheck.close()
            return row

    def insert_PR(self, JENKINS_BUILD_ID, PR_AUTHOR ,PR_COMMENT ,PR_COMMITID ,PR_DESCRIPTION ,PR_FROM_REF ,PR_ID ,PR_PROJECT ,PR_REPO ,PR_STATE ,PR_TITLE ,PR_TO_REF ,BUILD_STATUS):
        cmd = r''' INSERT INTO PR(PR_AUTHOR ,PR_COMMENT ,PR_COMMITID ,PR_DESCRIPTION ,PR_FROM_REF ,PR_ID ,PR_PROJECT ,PR_REPO ,PR_STATE ,PR_TITLE ,PR_TO_REF ,BUILD_STATUS, JENKINS_BUILD_ID, TRIGGER_TIME) VALUES("%s","%s","%s","%s","%s","%s","%s","%s","%s","%s","%s","%s","%s","%s") ''' %(PR_AUTHOR ,PR_COMMENT ,PR_COMMITID ,PR_DESCRIPTION ,PR_FROM_REF ,PR_ID ,PR_PROJECT ,PR_REPO ,PR_STATE ,PR_TITLE ,PR_TO_REF ,BUILD_STATUS, JENKINS_BUILD_ID, self.__getCurrentTimeStr())
        logging.info(cmd)
        return self.__executeAutoIncrInsertSqlCmd("PR", cmd)

    def update_PR(self, JENKINS_BUILD_ID ,BUILD_STATUS):
        cmd = r''' UPDATE PR SET BUILD_STATUS = "%s" WHERE JENKINS_BUILD_ID = "%s" ''' %(BUILD_STATUS, JENKINS_BUILD_ID)
        logging.info(cmd)
        return self.__executeSqlCmd("PR", cmd)

    def insert_changelog2(self, internal_build_id,project,build_domain,repository,repo_type,commitid,author,ticket,message,commit_time):
        if project == 'WAVE3':
            project = 'W3_BSW'
        cmd = r''' INSERT INTO changelog2(internal_build_id,project,build_domain,repository,repo_type,commitid,author,ticket,message,commit_time) VALUES("%s","%s","%s","%s","%s","%s","%s","%s","%s","%s") ''' %(internal_build_id,project,build_domain,repository,repo_type,commitid,author,ticket,message,commit_time)
        logging.info(cmd)
        return self.__executeAutoIncrInsertSqlCmd("changelog2", cmd)

    def insertDailyBuildStatus(self,project,buildid,jobURL,buildDatetime,status):
        if project == 'WAVE3':
            project = 'W3_BSW'
        cmd = r''' INSERT INTO dailybuildstatus(project,buildid,joburl,builddatetime,status) VALUES("%s","%s","%s","%s","%s") ''' %(project,buildid,jobURL,buildDatetime,status)
        logging.info(cmd)
        return self.__executeAutoIncrInsertSqlCmd("dailybuildstatus", cmd)

    def insertDailyVariantStatus(self,buildid,variant,jobURL,status):
        cmd = r''' INSERT INTO dailyvariantstatus(buildid,variant,joburl,status) VALUES("%s","%s","%s","%s") ''' %(buildid,variant,jobURL,status)
        logging.info(cmd)
        return self.__executeAutoIncrInsertSqlCmd("dailyvariantstatus", cmd)


if __name__ == '__main__':
    testEntry = selfdb_opt()
    testEntry.insert_new_trigger("build_id", "tar", "md5", "ftp_path", "pid")
