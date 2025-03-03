#!/usr/bin/env python3
# -*- coding: utf-8 -*-


"""Grep warnings messages and output report grouped by warning severity.
Use option --byproject to output tables grouped by source file projects.
"""

# List of important data structures and functions in this script.
#
# To parse and keep warning message in the input file:
#   severity:                classification of message severity
#   severity.range           [0, 1, ... last_severity_level]
#   severity.colors          for header background
#   severity.column_headers  for the warning count table
#   severity.headers         for warning message tables
#   warn_patterns:
#   warn_patterns[w]['category']     tool that issued the warning, not used now
#   warn_patterns[w]['description']  table heading
#   warn_patterns[w]['members']      matched warnings from input
#   warn_patterns[w]['option']       compiler flag to control the warning
#   warn_patterns[w]['patterns']     regular expressions to match warnings
#   warn_patterns[w]['projects'][p]  number of warnings of pattern w in p
#   warn_patterns[w]['severity']     severity level
#   project_list[p][0]               project name
#   project_list[p][1]               regular expression to match a project path
#   project_list[p][2]               component name from json mapping catched by project path
#   project_patterns[p]              re.compile(project_list[p][1])
#   project_names[p]                 project_list[p][0]
#   component_names[p]               project_list[p][2]
#   owners[p]                        project_list[p][3]
#   warning_messages     array of each warning message, without source url
#   warning_records      array of [idx to warn_patterns,
#                                  idx to project_names,
#                                  idx to warning_messages,
#                                  idx to component_names,
#                                  idx to owners]
#   build_root
#   CPU_architecture
#   target_variant
#   target_type
#   compile_patterns, parse_input_file
#
# To emit html page of warning messages:
#   flags: --byproject, --url, --separator
# Old stuff for static html components:
#   html_script_style:  static html scripts and styles
#   htmlbig:
#   dump_stats, dump_html_prologue, dump_html_epilogue:
#   emit_buttons:
#   dump_fixed
#   sort_warnings:
#   emit_stats_by_project:
#   all_patterns,
#   findproject, classify_warning
#   dump_html
#
# New dynamic HTML page's static JavaScript data:
#   Some data are copied from Python to JavaScript, to generate HTML elements.
#   FlagURL                args.url
#   FlagSeparator          args.separator
#   SeverityColors:        severity.colors
#   SeverityHeaders:       severity.headers
#   SeverityColumnHeaders: severity.column_headers
#   ProjectNames:          project_names, or project_list[*][0]
#   ComponentNames:        component_names, or project_list[*][2]
#   owners:                owners, or project_list[*][3]
#   WarnPatternsSeverity:     warn_patterns[*]['severity']
#   WarnPatternsDescription:  warn_patterns[*]['description']
#   WarnPatternsOption:       warn_patterns[*]['option']
#   WarningMessages:          warning_messages
#   Warnings:                 warning_records
#   StatsHeader:           warning count table header row
#   StatsRows:             array of warning count table rows
#
# New dynamic HTML page's dynamic JavaScript data:
#
# New dynamic HTML related function to emit data:
#   escape_string, strip_escape_string, emit_warning_arrays
#   emit_js_data():

import argparse
import html
import multiprocessing
import os
import re
import signal
import sys
import json
import logging
try:
  import openpyxl
except:
  pass
from lxml import etree


parser = argparse.ArgumentParser(description='Convert a build log into HTML')
parser.add_argument('--byproject',
                    help='Separate warnings in HTML output by project names',
                    action='store_true',
                    default=False)
parser.add_argument('--url',
                    help='Root URL of source code tree prefixed '
                    'before files in warnings')
parser.add_argument('--separator',
                    help='Separator between the end of a URL and the line '
                    'number argument. e.g. #')
parser.add_argument('--processes',
                    type=int,
                    default=multiprocessing.cpu_count(),
                    help='Number of parallel processes to process warnings')
parser.add_argument('--workspacedir',
                    help='workspace directory',
                    default='./')
parser.add_argument('--swbom',
                    help='super swbom file name to parse and get project_list',
                    default='swbom.json')
parser.add_argument('--domain',
                    help='parse domain',
                    default='CCPLEX')
parser.add_argument('--config',
                    help='the config file which defined the category of warnings',
                    default='filter-gcc.conf')
parser.add_argument(dest='buildlog', metavar='build.log',
                    help='Path to build.log file')
args = parser.parse_args()


class Severity(object):
  """Severity levels and attributes."""
  # numbered by dump order
  Prio0 = 0
  Prio1 = 1
  Prio2 = 2
  Prio3 = 3
  Not_Prioritized = 4
  range = range(Not_Prioritized + 1)
  attributes = [
      # pylint:disable=bad-whitespace
      ['fuchsia',   'Prio0',            'ignore me'],
      ['red',       'Prio1',            'Prio1 warnings'],
      ['orange',    'Prio2',            'Prio2 warnings'],
      ['yellow',    'Prio3',            'Prio3 warnings'],
      ['grey',      'Not Prioritized',  'Not prioritized warnings']
  ]
  colors = [a[0] for a in attributes]
  column_headers = [a[1] for a in attributes]
  headers = [a[2] for a in attributes]

def regexConfig(s):
    r = r'^prio(\d{1}) (.+?)#$'
    m = re.match(r,s)
    if m:
        return m.group(1), m.group(2)[1:-1]
    else:
        return False, False

def tidy_warn_pattern(prio, pattern, pattern_string):
  return {
      'category': 'C/C++',
      'severity': prio,
      'description': pattern,
      'patterns': [pattern_string]
  }

def get_warn_patterns_from_config():
    patterns = []
    config_dir = os.path.join(args.workspacedir, 'built-in_quality/rules')
    if not os.path.exists(config_dir):
        logging.error('ERROR: Directory not found: {}'.format(config_dir))
        exit(1)
    config_file = os.path.join(config_dir, args.config)
    if not os.path.exists(config_file):
        logging.error('ERROR: Config file not found: {}'.format(config_file))
        exit(1)
    try:
        with open((config_file), 'r') as conf:
            lines = conf.readlines()
            for line in lines:
                prio, pattern = regexConfig(line)
                if prio and pattern:
                    if args.domain.upper() == 'CCPLEX' or args.domain.upper() == 'FSI':
                      pattern_dict = tidy_warn_pattern(int(prio), pattern, '.*: warning: %s'%(pattern))
                    elif args.domain.upper() == 'MCU':
                      pattern_dict = tidy_warn_pattern(int(prio), pattern, '.*: warning #\d+-D: %s'%(pattern))
                    patterns.append(pattern_dict)
        patterns.append(tidy_warn_pattern(Severity.Not_Prioritized, 'Others Not Prioritized Warnings', '.*: warning: .*'))
    except Exception as e:
        exit(1)
    return patterns

def parse_swbom():
    if not args.swbom:
        logging.error('ERROR: swbom variable is necessary')
        exit(1)
    if not os.path.exists(os.path.join(args.workspacedir, args.swbom)):
        logging.error('ERROR: the swbom.json file {} not found'.format(args.swbom))
        exit(1)
    try:
        with open(args.swbom, 'r', encoding='utf-8', errors='ignore') as jsonfile:
            detail = eval(jsonfile.readlines()[0])
            return detail
    except Exception as ex:
        logging.error(ex)
        exit(1)

def project_name_and_pattern(path, path_dict):
  if not path_dict['component']:
    component = 'Not Found'
  else:
    component = path_dict['component']
  if not path_dict['owner']:
    owner = 'Not Defined'
  else:
    owner = path_dict['owner']
  if args.domain.upper() == 'CCPLEX' or args.domain.upper() == 'FSI':
    return [path, '(^|.*/)' + path + '/.*: warning:', component, owner]
  elif args.domain.upper() == 'MCU':
    return [path, '(^|.*/)' + path + '/.*: warning \#', component, owner]


# A list of [project_name, file_path_pattern].
def get_project_list():
  projects = []
  projects_from_swbom = parse_swbom()
  for p in sorted(projects_from_swbom,reverse=True):
    project = p.replace("\\", "/")
    projects.append(project_name_and_pattern(project, projects_from_swbom[p]))
  # keep out/obj and other patterns at the end.
  projects.append(['out','.*/(gen|obj[^/]*)/(include|EXECUTABLES|SHARED_LIBRARIES|STATIC_LIBRARIES|NATIVE_TESTS)/.*: warning:', 'Not Found','Not Defined'])
  projects.append(['other', '.*', 'Not Found', 'Not Defined'])  # all other unrecognized patterns
  return projects

warn_patterns = get_warn_patterns_from_config()
project_list = get_project_list()
project_patterns = []
project_names = []
component_names = []
owners = []
warning_messages = []
warning_records = []

def initialize_arrays():
  """Complete global arrays before they are used."""
  global project_names, component_names, project_patterns, owners
  project_names = [p[0] for p in project_list]
  component_names = [p[2] for p in project_list]
  owners = [p[3] for p in project_list]
  project_patterns = [re.compile(p[1]) for p in project_list]
  for w in warn_patterns:
    w['members'] = []
    if 'option' not in w:
      w['option'] = ''
    # Each warning pattern has a 'projects' dictionary, that
    # maps a project name to number of warnings in that project.
    w['projects'] = {}

initialize_arrays()
build_root = ''
CPU_architecture = 'unknown'
target_variant = 'unknown'
target_type = 'unknown'
qcc_version = 'unknown'
cmake_version = 'unknown'
FSI_version = 'unknown'
target_mode = 'unknown'
target_vendor = 'unknown'
target_sprint = 'unknown'
target_osdrive = 'unknown'
MCU_variant = (((args.buildlog).split("_buildlog.log")[0]).split("CST-")[-1]).split("-")[0]

##### Data and functions to dump html file. ##################################
html_head_scripts = """\
  <script type="text/javascript">
  function expand(id) {
    var e = document.getElementById(id);
    var f = document.getElementById(id + "_mark");
    if (e.style.display == 'block') {
       e.style.display = 'none';
       f.innerHTML = '&#x2295';
    }
    else {
       e.style.display = 'block';
       f.innerHTML = '&#x2296';
    }
  };
  function expandCollapse(show) {
    for (var id = 1; ; id++) {
      var e = document.getElementById(id + "");
      var f = document.getElementById(id + "_mark");
      if (!e || !f) break;
      e.style.display = (show ? 'block' : 'none');
      f.innerHTML = (show ? '&#x2296' : '&#x2295');
    }
  };
  </script>
  <style type="text/css">
  th,td{border-collapse:collapse; border:1px solid black;}
  .button{color:blue;font-size:110%;font-weight:bolder;}
  .bt{color:black;background-color:transparent;border:none;outline:none;
      font-size:140%;font-weight:bolder;}
  .c0{background-color:#e0e0e0;}
  .c1{background-color:#d0d0d0;}
  .t1{border-collapse:collapse; width:100%; border:1px solid black;}
  </style>
  <script src="https://www.gstatic.com/charts/loader.js"></script>
"""

def html_big(param):
  return '<font size="+2">' + param + '</font>'

def dump_html_prologue(title):
  print ('<html>\n<head>')
  print ('<title>' + title + '</title>')
  print (html_head_scripts)
  emit_stats_by_project()
  print ('</head>\n<body>')
  print (html_big(title))
  print ('<p>')

def dump_html_epilogue():
  print ('</body>\n</head>\n</html>')

def sort_warnings():
  for i in warn_patterns:
    i['members'] = sorted(set(i['members']))

def get_component_by_project(p):
  component = 'Not Found'
  for project in project_list:
    if project[0] == p:
      component = project[2]
      break
  return component

def get_owner_by_project(p):
  owner = 'Not Defined'
  for project in project_list:
    if project[0] == p:
      owner = project[3]
      break
  return owner


def emit_stats_by_project():
  """Dump a google chart table of warnings per project and severity."""
  # warnings[p][s] is number of warnings in project p of severity s.
  warnings = {p: {s: 0 for s in Severity.range} for p in project_names}
  for i in warn_patterns:
    s = i['severity']
    for p in i['projects']:
      warnings[p][s] += i['projects'][p]
  # total_by_project[p] is number of warnings in project p.
  total_by_project = {p: sum(warnings[p][s] for s in Severity.range)
                      for p in project_names}
  # total_by_severity[s] is number of warnings of severity s.
  total_by_severity = {s: sum(warnings[p][s] for p in project_names)
                       for s in Severity.range}
  # emit table header
  stats_header = ['Module']
  stats_header.append('Component')
  stats_header.append('Owner')
  for s in Severity.range:
    if total_by_severity[s]:
      stats_header.append("<span style='background-color:{}'>{}</span>".
                          format(Severity.colors[s],
                                 Severity.column_headers[s]))
  stats_header.append('TOTAL')
  # emit a row of warning counts per project, skip no-warning projects
  total_all_projects = 0
  stats_rows = []
  for p in project_names:
    if total_by_project[p]:
      one_row = [p]
      one_row.append(get_component_by_project(p))
      one_row.append(get_owner_by_project(p))
      for s in Severity.range:
        if total_by_severity[s]:
          one_row.append(warnings[p][s])
      one_row.append(total_by_project[p])
      stats_rows.append(one_row)
      total_all_projects += total_by_project[p]
  # emit a row of warning counts per severity
  total_all_severities = 0
  one_row = ['<b>TOTAL</b>']
  one_row.append('')
  one_row.append('')
  for s in Severity.range:
    if total_by_severity[s]:
      one_row.append(total_by_severity[s])
      total_all_severities += total_by_severity[s]
  one_row.append(total_all_projects)
  stats_rows.append(one_row)
  print ('<script>')
  emit_const_string_array('StatsHeader', stats_header)
  emit_const_object_array('StatsRows', stats_rows)
  print (draw_table_javascript)
  print ('</script>')


def dump_stats():
  """Dump some stats about total number of warnings and such."""
  classified = 0
  unclassified = 0
  sort_warnings()
  for i in warn_patterns:
    if i['severity'] == Severity.Not_Prioritized:
      unclassified += len(i['members'])
    else:
      classified += len(i['members'])
  print ('Number of classified warnings: <b>' + str(classified) + '</b><br>')
  print ('Number of unclassified warnings: <b>' + str(unclassified) + '</b><br>')
  total = classified + unclassified
  extra_msg = '<br>'
  if total < 1000:
    extra_msg = ' (low count may indicate incremental build)<br>'
  print ('Total number of warnings: <b>' + str(total) + '</b>' + extra_msg)
  if CPU_architecture != 'unknown' and target_variant != 'unknown' and target_type != 'unknown' and args.domain.upper() == 'CCPLEX':
    print ('QCC Version: <b>' + qcc_version + '</b><br>')
    print ('CMAKE Version: <b>' + cmake_version + '</b><br>')
  elif args.domain.upper() == 'MCU' and MCU_variant != 'unknown':
    print ('Variant: <b>' + MCU_variant + '</b><br>')
  elif args.domain.upper() == 'FSI' and FSI_version != 'unknown':
    print ('Variant: <b>' + target_variant + '</b><br>')
    print ('Type: <b>' + target_type + '</b><br>')
    print ('Vendor: <b>' + target_vendor + '</b><br>')
    print ('Mode: <b>' + target_mode + '</b><br>')
    print ('Sprint: <b>' + target_sprint + '</b><br>')
    print ('OSDrive: <b>' + target_osdrive + '</b><br>')
    print ('C compiler identification: <b>' + qcc_version + '</b><br>')
  else:
    print ('unknown domain</b><br>')


# New base table of warnings, [severity, warn_id, project, warning_message]
# Need buttons to show warnings in different grouping options.
# (1) Current, group by severity, id for each warning pattern
#     sort by severity, warn_id, warning_message
# (2) Current --byproject, group by severity,
#     id for each warning pattern + project name
#     sort by severity, warn_id, project, warning_message
# (3) New, group by project + severity,
#     id for each warning pattern
#     sort by project, severity, warn_id, warning_message
def emit_buttons():
  print ('<button class="button" onclick="expandCollapse(1);">'
         'Expand all warnings</button>\n'
         '<button class="button" onclick="expandCollapse(0);">'
         'Collapse all warnings</button>\n'
         '<button class="button" onclick="groupBySeverity();">'
         'Group warnings by severity</button>\n'
         '<button class="button" onclick="groupByProject();">'
         'Group warnings by project</button><br>')

def get_prio_from_warn_patterns(pattern_description):
  for i in warn_patterns:
    if pattern_description == i['description']:
      prio = 'prio' + str(i['severity'])
      break
    else:
      prio = 'Not Found'
  return prio

def dump_fixed():
  """Show which warnings no longer occur."""
  anchor = 'fixed_warnings'
  mark = anchor + '_mark'
  print ('\n<br><p style="background-color:lightblue"><b>'
         '<button id="' + mark + '" '
         'class="bt" onclick="expand(\'' + anchor + '\');">'
         '&#x2295</button> Fixed warnings. '
         'No more occurrences and not found'
         ':</b></p>')
  print ('<blockquote>')
  fixed_patterns = []
  for i in warn_patterns:
    if not i['members']:
      prio = get_prio_from_warn_patterns(i['description'])
      fixed_patterns.append(prio + " '" + i['description'] + "'#")
    if i['option']:
      fixed_patterns.append(' ' + i['option'])
  fixed_patterns.sort()
  print ('<div id="' + anchor + '" style="display:none;"><table>')
  cur_row_class = 0
  for text in fixed_patterns:
    cur_row_class = 1 - cur_row_class
    # remove last '\n'
    t = text[:-1] if text[-1] == '\n' else text
    print ('<tr><td class="c' + str(cur_row_class) + '">' + t + '</td></tr>')
  print ('</table></div>')
  print ('</blockquote>')

def find_project_index(line):
  for p in range(len(project_patterns)):
    if project_patterns[p].match(line):
      return p
  return -1

def classify_one_warning(line, results):
  """Classify one warning line."""
  for i in range(len(warn_patterns)):
    w = warn_patterns[i]
    for cpat in w['compiled_patterns']:
      if cpat.match(line):
        p = find_project_index(line)
        results.append([line, i, p])
        return
      else:
        # If we end up here, there was a problem parsing the log
        # probably caused by 'make -j' mixing the output from
        # 2 or more concurrent compiles
        pass

def classify_warnings(lines):
  results = []
  for line in lines:
    classify_one_warning(line, results)
  # After the main work, ignore all other signals to a child process,
  # to avoid bad warning/error messages from the exit clean-up process.
  if args.processes > 1:
    signal.signal(signal.SIGTERM, lambda *args: sys.exit(-signal.SIGTERM))
  return results

def parallel_classify_warnings_4_ccplex(warning_lines):
  """Classify all warning lines with num_cpu parallel processes."""
  compile_patterns()
  num_cpu = args.processes
  if num_cpu > 1:
    groups = [[] for x in range(num_cpu)]
    i = 0
    for x in warning_lines:
      groups[i].append(x)
      i = (i + 1) % num_cpu
    pool = multiprocessing.Pool(num_cpu)
    group_results = pool.map(classify_warnings, groups)
  else:
    group_results = [classify_warnings(warning_lines)]
  for result in group_results:
    for line, pattern_idx, project_idx in result:
      pattern = warn_patterns[pattern_idx]
      pattern['members'].append(line)
      message_idx = len(warning_messages)
      warning_messages.append(line)
      warning_records.append([pattern_idx, project_idx, message_idx, project_idx])
      pname = '???' if project_idx < 0 else project_names[project_idx]
      # Count warnings by project.
      if pname in pattern['projects']:
        pattern['projects'][pname] += 1
      else:
        pattern['projects'][pname] = 1

def parallel_classify_warnings_4_mcu(warning_lines):
  """Classify all warning lines with num_cpu parallel processes."""
  compile_patterns()
  num_cpu = args.processes
  if num_cpu > 1:
    groups = [[] for x in range(num_cpu)]
    i = 0
    for x in warning_lines:
      groups[i].append(x)
      i = (i + 1) % num_cpu
    pool = multiprocessing.Pool(num_cpu)
    group_results = pool.map(classify_warnings, groups)
  else:
    group_results = [classify_warnings(warning_lines)]
  for result in group_results:
    for line, pattern_idx, project_idx in result:
      pattern = warn_patterns[pattern_idx]
      pattern['members'].append(line)
      message_idx = len(warning_messages)
      warning_messages.append(line)
      warning_records.append([pattern_idx, project_idx, message_idx, project_idx])
      pname = '???' if project_idx < 0 else project_names[project_idx]
      # Count warnings by project.
      if pname in pattern['projects']:
        pattern['projects'][pname] += 1
      else:
        pattern['projects'][pname] = 1

def compile_patterns():
  """Precompiling every pattern speeds up parsing by about 30x."""
  for i in warn_patterns:
    i['compiled_patterns'] = []
    for pat in i['patterns']:
      i['compiled_patterns'].append(re.compile(pat))

def find_build_root(path):
  """Set and return build_root path if it is found."""
  global build_root
  parts = path.split('/')
  for idx in reversed(range(2, len(parts))):
    root_path = '/'.join(parts[:idx])
    # build root directory should contain this script.
    if os.path.exists(root_path + '/built-in_quality/compiler-warnings/compiler-warnings.py'):
      build_root = root_path
      return root_path
  return ''

def remove_build_root_prefix(path):
  """Remove build_root prefix from path if it is found."""
  if path.startswith(build_root):
    return path[1 + len(build_root):]
  else:
    return path

def normalize_path_4_ccplex(path):
  """Normalize file path relative to build_root."""
  # If path is not an absolute path, just normalize it.
  path = os.path.normpath(path)
  if path[0] != '/':
    return path
  # Remove known prefix of root path and normalize the suffix.
  if build_root or find_build_root(path):
    return remove_build_root_prefix(path)
  else:
    return path

def normalize_warning_line_4_ccplex(line):
  """Normalize file path relative to build_root in a warning line."""
  # replace fancy quotes with plain ol' quotes
  line = line.replace('‘', "'")
  line = line.replace('’', "'")
  line = line.strip()
  first_column = line.find(':')
  if first_column > 0:
    return normalize_path_4_ccplex(line[:first_column]) + line[first_column:]
  else:
    return line

def mormalize_slash_4_fsi(line):
  return line.replace("\\", "/")

def normalize_warning_line_4_fsi(line):
  """Normalize file path relative to build_root in a warning line."""
  # replace fancy quotes with plain ol' quotes
  line = line.replace('‘', "'")
  line = line.replace('’', "'")
  line = line.strip()
  first_column = line.find(':')
  if first_column > 0:
    prefix = line.split(":")[1]
    replace_prefix = mormalize_slash_4_fsi(prefix)
    return normalize_path_4_ccplex(line.replace(prefix, replace_prefix))
  else:
    return line

def write_warning_log(warning_lines):
    log_file = open("compiler-warnings.log", "w")
    for line in warning_lines:
        log_file.write(line + '\n')
    log_file.close()

def parse_ccplex_input_file(infile):
  """Parse input file, collect parameters and warning lines."""
  global build_root
  global CPU_architecture
  global target_variant
  global target_type
  global qcc_version
  global cmake_version
  line_counter = 0
  # handle only warning messages with a file path
  warning_pattern = re.compile('^[^ ]*/[^ ]*: warning: .*')
  # Collect all warnings into the warning_lines set.
  warning_lines = set()
  for line in infile:
    if warning_pattern.match(line):
      line = normalize_warning_line_4_ccplex(line)
      warning_lines.add(line)
    elif line_counter < 200:
      # save a little bit of time by only doing this for the first few lines
      line_counter += 1
      m = re.search('(?<=^CPU architecture:).*', line)
      if m is not None:
        CPU_architecture = m.group(0)
      m = re.search('(?<=^Variant:).*', line)
      if m is not None:
        target_variant = m.group(0)
      m = re.search('(?<=^Type:).*', line)
      if m is not None:
        target_type = m.group(0)
      m = re.search('.* TOP=([^ ]*) .*', line)
      if m is not None:
        build_root = m.group(1)

      m = re.search('(?<=^-- The C compiler identification is QCC).*', line)
      if m is not None:
        qcc_version = m.group(0).strip()
      m = re.search('(?<=^-- >>>> CMAKE_VERSION:).*', line)
      if m is not None:
        cmake_version = m.group(0).strip()

  return warning_lines

def parse_fsi_input_file(infile):
  """Parse input file, collect parameters and warning lines."""
  global target_variant
  global target_type
  global FSI_version
  global target_mode
  global target_vendor
  global target_sprint
  global target_osdrive
  global qcc_version
  line_counter = 0
  # handle only warning messages with a file path
  warning_pattern = re.compile('.*:\d+:\d+: warning: .*')
  # Collect all warnings into the warning_lines set.
  warning_lines = set()

  for line in infile:
    if warning_pattern.match(line):
      line = normalize_warning_line_4_fsi(line)
      warning_lines.add(line)
    elif line_counter < 200:
      # save a little bit of time by only doing this for the first few lines
      line_counter += 1
      m = re.search('(?<=^\*VARINT:).*', line)
      if m is not None:
        target_variant = m.group(0)
      m = re.search('(?<=^\*TYPE:).*', line)
      if m is not None:
        target_type = m.group(0)
      m = re.search('(?<=^\*MODE:).*', line)
      if m is not None:
        target_mode = m.group(0)
      m = re.search('(?<=^\*VERSION:).*', line)
      if m is not None:
        FSI_version = m.group(0)
      m = re.search('(?<=^\*SPRINT:).*', line)
      if m is not None:
        target_sprint = m.group(0)
      m = re.search('(?<=^\*OSDRIVE:).*', line)
      if m is not None:
        target_osdrive = m.group(0)
      m = re.search('(?<=^\*VENDER:).*', line)
      if m is not None:
        target_vendor = m.group(0)
      m = re.search('(?<=^-- The C compiler identification is).*', line)
      if m is not None:
        qcc_version = m.group(0).strip()
  return warning_lines

def parse_mcu_input_file(infile):
  global MCU_variant
  global autosar_info
  autosar_info = args.domain.lower().split('-')[-1]
  global autosar_compiler_tool
  warning_pattern = re.compile('.*: warning \#\d+-D: .*')
  warning_lines = set()
  for line in infile:
    if warning_pattern.match(line):
      warning_lines.add(line.strip())
    m = re.search('^MinGW (.+) found!$', line)
    if m is not None:
      autosar_compiler_tool += m.group(1) + ','

  return warning_lines

# Return s with escaped backslash and quotation characters.
def escape_string(s):
  return s.replace('\\', '\\\\').replace('"', '\\"')

# Return s without trailing '\n' and escape the quotation characters.
def strip_escape_string(s):
  if not s:
    return s
  s = s[:-1] if s[-1] == '\n' else s
  return escape_string(s)

def emit_warning_array(name):
  print ('var warning_{} = ['.format(name))
  for i in range(len(warn_patterns)):
    print ('{},'.format(warn_patterns[i][name]))
  print ('];')

def emit_warning_arrays():
  emit_warning_array('severity')
  print ('var warning_description = [')
  for i in range(len(warn_patterns)):
    if warn_patterns[i]['members']:
      print ('"{}",'.format(escape_string(warn_patterns[i]['description'])))
    else:
      print ('"",')  # no such warning
  print ('];')

scripts_for_warning_groups = """
  function compareMessages(x1, x2) { // of the same warning type
    return (WarningMessages[x1[2]] <= WarningMessages[x2[2]]) ? -1 : 1;
  }
  function byMessageCount(x1, x2) {
    return x2[2] - x1[2];  // reversed order
  }
  function bySeverityMessageCount(x1, x2) {
    // orer by severity first
    if (x1[1] != x2[1])
      return  x1[1] - x2[1];
    return byMessageCount(x1, x2);
  }
  const ParseLinePattern = /^([^ :]+):(\\d+):(.+)/;
  function addURL(line) {
    if (FlagURL == "") return line;
    if (FlagSeparator == "") {
      return line.replace(ParseLinePattern,
        "<a target='_blank' href='" + FlagURL + "/$1'>$1</a>:$2:$3");
    }
    return line.replace(ParseLinePattern,
      "<a target='_blank' href='" + FlagURL + "/$1" + FlagSeparator +
        "$2'>$1:$2</a>:$3");
  }
  function createArrayOfDictionaries(n) {
    var result = [];
    for (var i=0; i<n; i++) result.push({});
    return result;
  }
  function groupWarningsBySeverity() {
    // groups is an array of dictionaries,
    // each dictionary maps from warning type to array of warning messages.
    var groups = createArrayOfDictionaries(SeverityColors.length);
    for (var i=0; i<Warnings.length; i++) {
      var w = Warnings[i][0];
      var s = WarnPatternsSeverity[w];
      var k = w.toString();
      if (!(k in groups[s]))
        groups[s][k] = [];
      groups[s][k].push(Warnings[i]);
    }
    return groups;
  }
  function groupWarningsByProject() {
    var groups = createArrayOfDictionaries(ProjectNames.length);
    for (var i=0; i<Warnings.length; i++) {
      var w = Warnings[i][0];
      var p = Warnings[i][1];
      var k = w.toString();
      if (!(k in groups[p]))
        groups[p][k] = [];
      groups[p][k].push(Warnings[i]);
    }
    return groups;
  }
  var GlobalAnchor = 0;
  function createWarningSection(header, color, group) {
    var result = "";
    var groupKeys = [];
    var totalMessages = 0;
    for (var k in group) {
       totalMessages += group[k].length;
       groupKeys.push([k, WarnPatternsSeverity[parseInt(k)], group[k].length]);
    }
    groupKeys.sort(bySeverityMessageCount);
    for (var idx=0; idx<groupKeys.length; idx++) {
      var k = groupKeys[idx][0];
      var messages = group[k];
      var w = parseInt(k);
      var wcolor = SeverityColors[WarnPatternsSeverity[w]];
      var description = WarnPatternsDescription[w];
      if (description.length == 0)
          description = "???";
      GlobalAnchor += 1;
      result += "<table class='t1'><tr bgcolor='" + wcolor + "'><td>" +
                "<button class='bt' id='" + GlobalAnchor + "_mark" +
                "' onclick='expand(\\"" + GlobalAnchor + "\\");'>" +
                "&#x2295</button> " +
                description + " (" + messages.length + ")</td></tr></table>";
      result += "<div id='" + GlobalAnchor +
                "' style='display:none;'><table class='t1'>";
      var c = 0;
      messages.sort(compareMessages);
      for (var i=0; i<messages.length; i++) {
        result += "<tr><td class='c" + c + "'>" +
                  addURL(WarningMessages[messages[i][2]]) + "</td></tr>";
        c = 1 - c;
      }
      result += "</table></div>";
    }
    if (result.length > 0) {
      return "<br><span style='background-color:" + color + "'><b>" +
             header + ": " + totalMessages +
             "</b></span><blockquote><table class='t1'>" +
             result + "</table></blockquote>";

    }
    return "";  // empty section
  }
  function generateSectionsBySeverity() {
    var result = "";
    var groups = groupWarningsBySeverity();
    for (s=0; s<SeverityColors.length; s++) {
      result += createWarningSection(SeverityHeaders[s], SeverityColors[s], groups[s]);
    }
    return result;
  }
  function generateSectionsByProject() {
    var result = "";
    var groups = groupWarningsByProject();
    for (i=0; i<groups.length; i++) {
      result += createWarningSection(ProjectNames[i] + "(" + ComponentNames[i] + ")", 'lightgrey', groups[i]);
    }
    return result;
  }
  function groupWarnings(generator) {
    GlobalAnchor = 0;
    var e = document.getElementById("warning_groups");
    e.innerHTML = generator();
  }
  function groupBySeverity() {
    groupWarnings(generateSectionsBySeverity);
  }
  function groupByProject() {
    groupWarnings(generateSectionsByProject);
  }
"""

# Emit a JavaScript const string
def emit_const_string(name, value):
  print ('const ' + name + ' = "' + escape_string(value) + '";')

# Emit a JavaScript const integer array.
def emit_const_int_array(name, array):
  print ('const ' + name + ' = [')
  for n in array:
    print (str(n) + ',')
  print ('];')

# Emit a JavaScript const string array.
def emit_const_string_array(name, array):
  print ('const ' + name + ' = [')
  for s in array:
    print ('"' + strip_escape_string(s) + '",')
  print ('];')

# Emit a JavaScript const string array for HTML.
def emit_const_html_string_array(name, array):
  print ('const ' + name + ' = [')
  for s in array:
    print ('"' + html.escape(strip_escape_string(s)) + '",')
  print ('];')

# Emit a JavaScript const object array.
def emit_const_object_array(name, array):
  print ('const ' + name + ' = [')
  for x in array:
    print (str(x) + ',')
  print ('];')

def emit_js_data():
  """Dump dynamic HTML page's static JavaScript data."""
  emit_const_string('FlagURL', args.url if args.url else '')
  emit_const_string('FlagSeparator', args.separator if args.separator else '')
  emit_const_string_array('SeverityColors', Severity.colors)
  emit_const_string_array('SeverityHeaders', Severity.headers)
  emit_const_string_array('SeverityColumnHeaders', Severity.column_headers)
  emit_const_string_array('ProjectNames', project_names)
  emit_const_string_array('ComponentNames', component_names)
  emit_const_string_array('Owners', owners)
  emit_const_int_array('WarnPatternsSeverity',
                       [w['severity'] for w in warn_patterns])
  emit_const_html_string_array('WarnPatternsDescription',
                               [w['description'] for w in warn_patterns])
  emit_const_html_string_array('WarnPatternsOption',
                               [w['option'] for w in warn_patterns])
  emit_const_html_string_array('WarningMessages', warning_messages)
  emit_const_object_array('Warnings', warning_records)

draw_table_javascript = """
google.charts.load('current', {'packages':['table']});
google.charts.setOnLoadCallback(drawTable);
function drawTable() {
  var data = new google.visualization.DataTable();
  data.addColumn('string', StatsHeader[0]);
  data.addColumn('string', StatsHeader[1]);
  data.addColumn('string', StatsHeader[2]);
  for (var i=3; i<StatsHeader.length; i++) {
    data.addColumn('number', StatsHeader[i]);
  }
  data.addRows(StatsRows);
  for (var i=0; i<StatsRows.length; i++) {
    for (var j=0; j<StatsHeader.length; j++) {
      data.setProperty(i, j, 'style', 'border:1px solid black;');
    }
  }
  var table = new google.visualization.Table(document.getElementById('stats_table'));
  table.draw(data, {allowHtml: true, alternatingRowStyle: true});
}
"""

def dump_html():
  """Dump the html output to stdout."""
  if CPU_architecture != 'unknown' and target_variant != 'unknown' and target_type != 'unknown' and args.domain.upper() == 'CCPLEX':
    dump_html_prologue('Warnings for CCPLEX - ' + CPU_architecture + ' - ' + target_variant + ' - ' + target_type)
  elif args.domain.upper() == 'MCU' and MCU_variant != 'unknown':
    dump_html_prologue('Warnings for {}'.format(MCU_variant))
  elif args.domain.upper() == 'FSI' and FSI_version != 'unknown':
    dump_html_prologue('Warnings for {}'.format(FSI_version))
  else:
    dump_html_prologue('Warnings for unknown domain ')
  dump_stats()
  print ('<br><div id="stats_table"></div><br>')
  print ('\n<script>')
  emit_js_data()
  print (scripts_for_warning_groups)
  print ('</script>')
  emit_buttons()
  # Warning messages are grouped by severities or project names.
  print ('<br><div id="warning_groups"></div>')
  if args.byproject:
    print ('<script>groupByProject();</script>')
  else:
    print ('<script>groupBySeverity();</script>')
  dump_fixed()
  dump_html_epilogue()

def get_domain_build_id():
  return '-'.join(args.buildlog.split('-')[0:-1])

def main():
  if args.domain.upper() == 'CCPLEX':
    warning_lines = parse_ccplex_input_file(open(args.buildlog, 'r', encoding='utf-8', errors='ignore'))
    write_warning_log(warning_lines)
  elif args.domain.upper() == 'MCU':
    warning_lines = parse_mcu_input_file(open(args.buildlog, 'r', encoding='utf-8', errors='ignore'))
    write_warning_log(warning_lines)
  elif args.domain.upper() == 'FSI':
    warning_lines = parse_fsi_input_file(open(args.buildlog, 'r', encoding='utf-8', errors='ignore'))
    write_warning_log(warning_lines)
  else:
    logging.error('ERROR: wrong domain {}'.format(args.domain))
    exit(1)
  if CPU_architecture != 'unknown' and target_variant != 'unknown' and target_type != 'unknown':
    parallel_classify_warnings_4_ccplex(warning_lines)
    dump_html()
  elif args.domain.upper() == 'MCU':
    parallel_classify_warnings_4_mcu(warning_lines)
    dump_html()
  elif args.domain.upper() == 'FSI':
    parallel_classify_warnings_4_ccplex(warning_lines)
    dump_html()
  else:
    logging.warning('Warnings for {} can\'t catch the domain informations from build log'.format(args.domain))


# Run main function if compiler-warnings.py is the main program.
if __name__ == '__main__':
  main()
