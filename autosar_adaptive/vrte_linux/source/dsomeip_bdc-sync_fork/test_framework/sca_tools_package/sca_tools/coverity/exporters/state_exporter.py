# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	state_exporter.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""Exports state information to csv and html"""

import urllib.request
import ssl

from json import load, loads, dump
from os import path
from requests import get
from coverity.exporters.html_exporter import create_html_from_list_of_lists
from common.logger import LOGGER
from common.config.config_parser_utils import open_t
from common.return_codes import log_and_exit, RC_WEB_API_CALL_FAILED
from common.export.xlsx_exporter import XlsxExporter
from common.export.csv_exporter import CsvExporter

SUDS_IMPORTED = True

try:
    from suds.client import Client
    from suds.transport.http import HttpTransport
    from suds.wsse import Security, UsernameToken
except ImportError:
    LOGGER.warning("\nTriage history isn't enabled. "
                   "Please install suds module\n")
    SUDS_IMPORTED = False
else:

    class UnverifiedHttpsTransport(HttpTransport):
        """UnverifiedHttpsTransport class"""

        # pylint warnings W0235 & W0231
        # useless super delegation
        # __init__ is not called
        # def __init__(self, *args, **kwargs):
        #   super(UnverifiedHttpsTransport, self).__init__(*args, **kwargs)

        def u2handlers(self):
            handlers = super(UnverifiedHttpsTransport, self).u2handlers()
            context = ssl.create_default_context()
            context.check_hostname = False
            context.verify_mode = ssl.CERT_NONE
            handlers.append(urllib.request.HTTPSHandler(context=context))
            return handlers

    class WebServiceClient:
        """WebServiceClient class"""
        def __init__(self, config, webservice_type):
            self.__config = config

            if webservice_type == 'configuration':
                self.wsdl_file = self.__config.webapi_url + \
                    '/ws/v9/configurationservice?wsdl'
            elif webservice_type == 'defect':
                self.wsdl_file = self.__config.webapi_url + \
                    '/ws/v9/defectservice?wsdl'
            else:
                raise "unknown web service type: " + webservice_type

            self.client = Client(self.wsdl_file,
                                 transport=UnverifiedHttpsTransport())
            self.security = Security()
            self.token = UsernameToken(self.__config.webapi_coverity_user,
                                       self.__config.webapi_coverity_passcode)
            self.security.tokens.append(self.token)
            self.client.set_options(wsse=self.security)

        def get_wsdl(self):
            """Prints client data"""
            print(self.client)

    class DefectServiceClient(WebServiceClient):
        """DefectServiceClient class"""
        def __init__(self, config):
            WebServiceClient.__init__(self, config, 'defect')

    class ConfigServiceClient(WebServiceClient):
        """ConfigServiceClient class"""
        def __init__(self, config):
            WebServiceClient.__init__(self, config, 'configuration')


def _create_exporter(config, basename, export_path, default_sheet=""):
    if default_sheet:

        def xlsx_exporter_func():
            return XlsxExporter(
                path.join(export_path,
                          '{}-{}.xlsx'.format(basename, default_sheet)))
    else:

        def xlsx_exporter_func():
            return XlsxExporter(
                path.join(export_path, '{}.xlsx'.format(basename)))

    def csv_exporter_func():
        return CsvExporter(path.join(export_path, basename))

    export_format_to_exporter = {
        'xlsx': xlsx_exporter_func,
        'csv': csv_exporter_func
    }

    return export_format_to_exporter[config.export_format]()


def _create_html_file_from_list_of_lists(config, git_commit, title_basename,
                                         html_filepath, list_of_lists,
                                         report_description: str):
    title = '{} for {}'.format(title_basename,
                               path.basename(config.project_root))
    with open_t(html_filepath, mode='w+', newline='') as html_file:
        html_file.write(
            create_html_from_list_of_lists(title, config.project_root,
                                           git_commit, "", list_of_lists,
                                           report_description))
        LOGGER.info('State html summary written to %s', html_filepath)


def read_cov_format_errors(coverity_json_filepath):
    """Reads coverity format errors from filepath"""
    cov_format_errors_issues_list = []
    with open_t(coverity_json_filepath) as json_file:
        data = load(json_file)
        issues = data["issues"]
        issue_count = 0
        unique_issues = 0
        for issue in issues:
            checker_properties = issue["checkerProperties"]
            issue_row = [
                issue.get("strippedMainEventFilePathname", ""),
                issue.get("mergeKey", ""),
                issue.get("occurrenceCountForMK", ""),
                issue.get("occurrenceNumberInMK", ""),
                issue.get("checkerName", ""),
                issue.get("subcategory", ""),
                issue.get("type", ""),
                issue.get("subtype", ""),
                issue.get("code-language", ""),
                issue.get("extra", ""),
                issue.get("domain", ""),
                issue.get("language", ""),
                issue.get("mainEventLineNumber", ""),
                issue.get("functionDisplayName", ""),
                issue.get("functionMangledName", ""),
                checker_properties["category"],
                checker_properties["categoryDescription"],
                checker_properties["cweCategory"],
                checker_properties["impact"],
                checker_properties["impactDescription"],
                checker_properties["subcategoryLocalEffect"],
                checker_properties["subcategoryShortDescription"],
                checker_properties["subcategoryLongDescription"],
                issue.get("mainEventFilePathname", ""),
            ]
            # only append row if "occurrenceNumberInMK" is 1,
            # which means its entry point for a warning,
            # and not the complete trace
            if str(issue.get("occurrenceNumberInMK", "")) == "1":
                cov_format_errors_issues_list.append(issue_row)
                unique_issues += 1
            issue_count += 1
        LOGGER.info("Processed {} issues in {}".format(issue_count,
                                                       coverity_json_filepath))
    return cov_format_errors_issues_list


def cov_format_errors_export(config, coverity_json_filepath):
    """Exports coverity format errors to filepath"""
    LOGGER.info("cov_format_errors_export")
    cov_format_errors_issues_list = read_cov_format_errors(
        coverity_json_filepath)

    basename = path.splitext(path.basename(coverity_json_filepath))[0]
    dirpath = path.dirname(coverity_json_filepath)

    coverity_issues_header = [
        "strippedMainEventFilePathname", "mergeKey", "occurrenceCountForMK",
        "occurrenceNumberInMK", "checkerName", "subcategory", "type",
        "subtype", "code-language", "extra", "domain", "language",
        "mainEventLineNumber", "functionDisplayName", "functionMangledName",
        "category", "categoryDescription", "cweCategory", "impact",
        "impactDescription", "subcategoryLocalEffect",
        "subcategoryShortDescription", "subcategoryLongDescription",
        "mainEventFilePathname"
    ]

    exporter = _create_exporter(config, basename, dirpath)
    metrics_sheet = exporter.create_sheet('export')
    csv_values = [coverity_issues_header]
    for issues_row in cov_format_errors_issues_list:
        csv_values.extend([issues_row])
    metrics_sheet.append_rows(csv_values)
    metrics_sheet.enable_filters()
    return exporter.save()


def read_cov_commit_defects(coverity_json_filepath):
    """Reads coverity commit defects from filepath"""
    cov_commit_defects_issues_list = []
    with open_t(coverity_json_filepath) as json_file:
        data = load(json_file)
        issues = data["issueInfo"]
        issue_count = 0
        for issue in issues:
            issue_occurrences = issue["occurrences"]
            first_occurence = issue_occurrences[0]
            issue_triage = issue["triage"]
            issue_custom_triage = issue["customTriage"]
            issue_row = [
                issue.get("cid", ""),
                issue.get("mergeKey", ""),
                issue.get("presentInComparisonSnapshot", ""),
                issue.get("firstDetectedDateTime",
                          ""), issue_triage["severity"], issue_triage["owner"],
                issue_triage["externalReference"], issue_triage["legacy"],
                issue_triage["fixTarget"], issue_triage["action"],
                issue_triage["classification"],
                issue_custom_triage["Severity Level"],
                first_occurence.get("checker", ""),
                first_occurence.get("file", ""),
                first_occurence.get("function", ""),
                first_occurence.get("extra", ""),
                first_occurence.get("mergeWithLowercaseFile", ""),
                first_occurence.get("subcategory", ""),
                first_occurence.get("mainEventLineNumber", ""),
                first_occurence.get("mainEventDescription", ""),
                first_occurence.get("componentName", ""),
                first_occurence.get("componentDefaultOwner", "")
            ]
            cov_commit_defects_issues_list.append(issue_row)
            issue_count += 1
        LOGGER.info("Processed {} issues in {}".format(issue_count,
                                                       coverity_json_filepath))
    return cov_commit_defects_issues_list


def cov_commit_defects_export(config, coverity_json_filepath):
    """Exports coverity commit defects to filepath"""
    LOGGER.info("cov_commit_defects_export")
    cov_commit_defects_issues_list = read_cov_commit_defects(
        coverity_json_filepath)

    basename = path.splitext(path.basename(coverity_json_filepath))[0]
    dirpath = path.dirname(coverity_json_filepath)

    coverity_issues_header = [
        "cid", "mergeKey", "presentInComparisonSnapshot",
        "firstDetectedDateTime", "severity", "triage_owner",
        "triage_externalReference", "triage_legacy", "triage_fixTarget",
        "triage_action", "triage_classification", "customTriage_SeverityLevel",
        "first_occurence_checker", "first_occurence_file",
        "first_occurence_function", "first_occurence_extra",
        "first_occurence_mergeWithLowercaseFile",
        "first_occurence_subcategory", "first_occurence_mainEventLineNumber",
        "first_occurence_mainEventDescription",
        "first_occurence_componentName",
        "first_occurence_componentDefaultOwner"
    ]

    exporter = _create_exporter(config, basename, dirpath)
    metrics_sheet = exporter.create_sheet('export')
    csv_values = [coverity_issues_header]
    for issues_row in cov_commit_defects_issues_list:
        csv_values.extend([issues_row])
    metrics_sheet.append_rows(csv_values)
    metrics_sheet.enable_filters()
    return exporter.save()


def _get_view_contents(host, vtype, view, project, user, passcode):
    headers = {"Accept": "application/json"}
    url = "{}/api/viewContents/{}/v1/{}?projectId={}&rowCount=-1".format(
        host, vtype, view, project)
    LOGGER.info("Making url request to %s", url)
    response = get(url, auth=(user, passcode), headers=headers, verify=False)

    if response.ok:
        return loads(response.content)

    response.raise_for_status()
    LOGGER.error("Error with url request url %s\n\n%headers=%s\n\nresponse=%s",
                 url, headers, response)
    log_and_exit(RC_WEB_API_CALL_FAILED)


def coverity_connect_webapi_export(config, coverity_json_filepath):
    """Exports coverity webapi data"""
    LOGGER.info("coverity_connect_webapi_export")

    viewtype = 'issues'

    jdata = _get_view_contents(config.webapi_url, viewtype,
                               config.webapi_view_name,
                               config.webapi_project_name,
                               config.webapi_coverity_user,
                               config.webapi_coverity_passcode)

    data = jdata['viewContentsV1']

    with open_t(coverity_json_filepath, mode='w') as opened_file:
        dump(data, opened_file, ensure_ascii=False, indent=4)

    export_triage_history_enabled = \
        config.include_triage_history and SUDS_IMPORTED
    export_triage_history = export_triage_history_enabled

    report_column_names = []
    unique_triage_column_names = ['userCreated', 'dateCreated', 'comment']
    custom_triage_column_names = ['triage_num', 'triage_total']
    triage_mandatory_column_name = 'status'

    if export_triage_history_enabled:
        if not config.triage_store:
            export_triage_history = False
            LOGGER.warning('Triage history will not be exported. '
                           'Check \'TRIAGE_STORE\' parameter in helper '
                           'configuration file.')

        if triage_mandatory_column_name not in list(
                column['name'] for column in data['columns']):
            export_triage_history = False
            LOGGER.warning(
                'Triage history will not be exported. '
                'Project view \'%s\' does not have mandatory column \'%s\'',
                config.webapi_view_name, triage_mandatory_column_name)

        defect_service_client = DefectServiceClient(config)
        config_service_client = ConfigServiceClient(config)

        triage_store_id_obj = \
            config_service_client.client.factory.create('triageStoreIdDataObj')
        triage_store_id_obj.name = config.triage_store

    for column_name in data['columns']:
        if export_triage_history and (
                column_name['name'] == triage_mandatory_column_name):
            report_column_names.append(column_name['name'])
            report_column_names += custom_triage_column_names
            continue
        report_column_names.append(column_name['name'])

    if export_triage_history:
        for triage_column_name in unique_triage_column_names:
            report_column_names.append("triage_{}".format(triage_column_name))

    csv_values = []
    csv_values.extend([report_column_names])

    for row in data['rows']:
        csv_triage_values = []
        rows_in_view = []
        report_row_data = {}
        for column_name in report_column_names:
            if column_name in data['rows'][0]:
                report_row_data[column_name] = row[column_name]
            else:
                report_row_data[column_name] = None

        if export_triage_history and row['status'] in ('Triaged', 'Dismissed'):
            merged_defect_id_obj = defect_service_client.client.factory.create(
                'mergedDefectIdDataObj')
            merged_defect_id_obj.cid = row['cid']
            triage_history_data = \
                defect_service_client.client.service.getTriageHistory(
                    merged_defect_id_obj, triage_store_id_obj)

            if len(triage_history_data) == 0:
                LOGGER.warning(
                    'Issue %s has Triaged status, but no triage \
                    records obtained. '
                    'Check triage store name specified.', row['cid'])

            triage_total_records = len(triage_history_data)
            triage_record_number = triage_total_records
            report_row_data['triage_num'] = triage_record_number
            report_row_data['triage_total'] = triage_total_records
            for triage_records in triage_history_data:
                rows_in_triage = []
                triage_row_key_value = {}
                triage_row_key_value['cid'] = row['cid']
                triage_row_key_value['triage_num'] = triage_record_number
                triage_row_key_value['triage_total'] = triage_total_records
                for item_attributes in triage_records.attributes:
                    attribute_name = item_attributes.attributeDefinitionId.name
                    attribute_value = item_attributes.attributeValueId.name
                    triage_row_key_value[attribute_name] = attribute_value
                for column_name in report_column_names:
                    if column_name.startswith('triage_') and (
                            column_name not in custom_triage_column_names):
                        column_name = column_name[7:]
                    if column_name in triage_row_key_value:
                        rows_in_triage.\
                            append(triage_row_key_value[column_name])
                    else:
                        rows_in_triage.append(None)
                triage_record_number -= 1
                csv_triage_values.extend([rows_in_triage])
        for column_name in report_column_names:
            rows_in_view.append(report_row_data[column_name])
        csv_values.extend([rows_in_view])
        if csv_triage_values:
            csv_values.extend(csv_triage_values)

    basename = path.splitext(path.basename(coverity_json_filepath))[0]
    dirpath = path.dirname(coverity_json_filepath)
    exporter = _create_exporter(config, basename, dirpath)
    metrics_sheet = exporter.create_sheet(config.webapi_view_name)
    metrics_sheet.append_rows(csv_values)
    metrics_sheet.enable_filters()
    return exporter.save()
