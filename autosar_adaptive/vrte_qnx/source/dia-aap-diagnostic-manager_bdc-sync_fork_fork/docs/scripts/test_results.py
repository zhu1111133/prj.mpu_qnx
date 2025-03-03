import pathlib
import shutil

def main( ):
   # BT results
   results_file_tpl_path = pathlib.Path('docs/test_results/bt_results.rst.template')
   results_file_path = pathlib.Path('docs/test_results/bt_results.rst')
   shutil.copyfile(results_file_tpl_path, results_file_path)
   doip_reportfile = pathlib.Path('docs_extra/docs/test_results/bt_results/DoIP_BT_report.xml')
   test_reports_dir = pathlib.Path('_bt/_test_reports/bt_reports')
   shutil.copy(doip_reportfile, test_reports_dir)
   reportfiles_unsorted = test_reports_dir.glob('*_BT_report.xml')
   reportfiles = sorted(reportfiles_unsorted, key=lambda a: a.name.lower())
   if reportfiles:
      with open(results_file_path, "a") as results_file:
         for reportfile in reportfiles:
            results_file.write(f'\n.. test-file:: {reportfile.stem} Results')
            results_file.write(f'\n   :file: {str(reportfile)}')
            results_file.write(f'\n   :id: BT_{reportfile.stem}_TESTFILE')
            results_file.write(f'\n   :tags: BT')
            results_file.write(f'\n   :auto_suites:')
            results_file.write(f'\n   :auto_cases:\n')

   # CT results
   results_file_tpl_path = pathlib.Path('docs/test_results/ct_results.rst.template')
   results_file_path = pathlib.Path('docs/test_results/ct_results.rst')
   shutil.copyfile(results_file_tpl_path, results_file_path)
   test_reports_dir = pathlib.Path('_ct/_test_reports/ct_reports')
   reportfiles_unsorted = test_reports_dir.glob('*_CT_report.xml')
   reportfiles = sorted(reportfiles_unsorted, key=lambda a: a.name.lower())
   if reportfiles:
      with open(results_file_path, "a") as results_file:
         for reportfile in reportfiles:
            results_file.write(f'\n.. test-file:: {reportfile.stem} Results')
            results_file.write(f'\n   :file: {str(reportfile)}')
            results_file.write(f'\n   :id: CT_{reportfile.stem}_TESTFILE')
            results_file.write(f'\n   :tags: CT')
            results_file.write(f'\n   :auto_suites:')
            results_file.write(f'\n   :auto_cases:\n')

   # UT results
   results_file_tpl_path = pathlib.Path('docs/test_results/ut_results.rst.template')
   results_file_path = pathlib.Path('docs/test_results/ut_results.rst')
   shutil.copyfile(results_file_tpl_path, results_file_path)
   test_reports_dir = pathlib.Path('_ut/_test_reports/ut_reports')
   reportfiles_unsorted = test_reports_dir.glob('*_UT_report.xml')
   reportfiles = sorted(reportfiles_unsorted, key=lambda a: a.name.lower())
   if reportfiles:
      with open(results_file_path, "a") as results_file:
         for reportfile in reportfiles:
            results_file.write(f'\n.. test-file:: {reportfile.stem} Results')
            results_file.write(f'\n   :file: {str(reportfile)}')
            results_file.write(f'\n   :id: UT_{reportfile.stem}_TESTFILE')
            results_file.write(f'\n   :tags: UT')
            results_file.write(f'\n   :auto_suites:')
            results_file.write(f'\n   :auto_cases:\n')

if __name__ == "__main__":
   main( )
