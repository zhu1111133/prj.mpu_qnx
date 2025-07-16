import argparse
import filecmp
import os, shutil, sys
from pathlib import Path
import subprocess

def vrte_fs_m2m_test(m2m_java_file :Path, input_arxml_folder:Path, expected_output_folder:Path, actual_output_folder:Path, overwrite : bool = False):
    """
    Execute the model transformation for the given input_arxml_folder, storing the result in actual_output_folder.
    The validation log containing any warnings or errors is stored together with the generated arxml files.
    Subsequently, the output is compared with the files in expected_output_folder.

    :param m2m_java_file: Path to the Java file implementing the model transformation
    :param input_arxml_folder: Path to the folder containing the input ARXML files
    :param expected_output_folder: Path to the folder containing the expected output ARXML files
    :param actual_output_folder: Path to the folder where the actual output ARXML files are stored
    :param overwrite: If True, the expected output folder is overwritten with the actual output folder
    :return: True if the actual output matches the expected output, False otherwise
    """

    print(f"INFO ** Run m2m test for files in {str(input_arxml_folder)}")
    vrte_fs = Path(os.environ["VRTEB_FS_PROCESSOR_CLI_HOME"])/"vrte_fs"

    if actual_output_folder.exists():
        shutil.rmtree(actual_output_folder)
    actual_output_folder.mkdir(parents=True)

    if not expected_output_folder.exists():
        expected_output_folder.mkdir(parents=True)

    exec = [
        vrte_fs,
        "-vl", f"{str(actual_output_folder)}/validation.log",
        "-d", "-b", str(input_arxml_folder),
        "-fp", "**.arxml", "modelupdate",
        "-j", str(m2m_java_file),"-o", 
        str(actual_output_folder)
    ]

    result = subprocess.run(exec)
    print("INFO ** vrte_fs returned exit code " + str(result.returncode))

    if not overwrite:
        return _compareFolder(actual_output_folder, expected_output_folder)
    else:
        if expected_output_folder.exists():
            shutil.rmtree(expected_output_folder)
        shutil.copytree(actual_output_folder, expected_output_folder)
        return True

def _compareFolder(outfolder : Path, expectedresults : Path):
    """
    Checks if all files in the outfolder are the same as in the expectedresults folder.
    Reports any differences by printing them to the console.

    :param outfolder: Path to the folder containing the actual output
    :param expectedresults: Path to the folder containing the expected output
    :return: True if the actual output matches the expected output, False otherwise
    """
    dirs_cmp = filecmp.dircmp(outfolder, expectedresults)
    dirs_cmp.report()
    if len(dirs_cmp.left_only) > 0 or len(dirs_cmp.right_only) > 0 or \
        len(dirs_cmp.funny_files) > 0:
        return False
    (_, mismatch, errors) =  filecmp.cmpfiles(
        outfolder, expectedresults, dirs_cmp.common_files, shallow=False)
    if len(mismatch) > 0 or len(errors) > 0:
        return False
    for common_dir in dirs_cmp.common_dirs:
        new_dir1 = os.path.join(outfolder, common_dir)
        new_dir2 = os.path.join(expectedresults, common_dir)
        if not _compareFolder(new_dir1, new_dir2):
            return False
    return True

if __name__ == '__main__':
    my_parser = argparse.ArgumentParser()
    my_parser.add_argument('-c', "--configuration-root", action='store',type=Path, required=True, help="Input directory for test configurations (root folder)")
    my_parser.add_argument('-a', "--actual-output", action='store',type=Path, required=True, help="Output directory for generated arxmls")
    my_parser.add_argument('-e', "--expected-output", action='store',type=Path, required=True, help="Expected output directory for comparison of generated arxmls")
    my_parser.add_argument('-j', "--m2m-file", action='store',type=Path, required=True, help="M2M implementation script")
    my_parser.add_argument('-t', "--test", action='store',type=str, required=False, help="Run a single test case")
    my_parser.add_argument('-o', "--overwrite", action='store_true', default=False, required=False, help="Overwrite expected results with actual results")

    args=my_parser.parse_args()

    all_tests_passed = True
    if args.test:
        # Run a single test
        test_name = args.test
        test_folder_path = os.path.join(args.configuration_root, test_name)
        actual_output_path = os.path.join(args.actual_output, test_name)
        expected_output_path = os.path.join(args.expected_output, test_name)
        all_tests_passed = vrte_fs_m2m_test(
            m2m_java_file=args.m2m_file,
            input_arxml_folder=Path(test_folder_path),
            expected_output_folder=Path(expected_output_path),
            actual_output_folder=Path(actual_output_path),
            overwrite=args.overwrite
        )
        if all_tests_passed:
            print(f"INFO ** Test {test_name} passed\n")
        else:
            print(f"ERROR ** Test {test_name} failed\n")
    else:
        # Run all tests
        test_config_dirs = [f.path for f in os.scandir(args.configuration_root) if f.is_dir()]
        for test_config_path in test_config_dirs:
            test_name = os.path.basename(test_config_path)
            actual_output_path = os.path.join(args.actual_output, test_name)
            expected_output_path = os.path.join(args.expected_output, test_name)
            test_result = vrte_fs_m2m_test(
                m2m_java_file=args.m2m_file,
                input_arxml_folder=Path(test_config_path),
                expected_output_folder=Path(expected_output_path),
                actual_output_folder=Path(actual_output_path),
                overwrite=args.overwrite
            )
            all_tests_passed = all_tests_passed and test_result
            if test_result:
                print(f"INFO ** Test {test_name} passed\n")
            else:
                print(f"ERROR ** Test {test_name} failed\n")

    if all_tests_passed:
        print(f"INFO ** Summary: All tests passed")
        sys.exit(0)
    else:
        print(f"ERROR ** Summary: At least one test failed")
        sys.exit(1)