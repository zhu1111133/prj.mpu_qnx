import inspect
import re
import os
import importlib.util

class CollectHelper:
    def __init__(self):
        pass

    def CollectTestcases(self, input_dir, name_prefix):
        return self._load_classes_from_directory(input_dir, name_prefix)

    def CollectTestsFrom(self, cls, name_prefix):
        methods = dir(cls)
        test_methods = [method for method in methods if method.startswith(name_prefix) and callable(getattr(cls, method))]

        return test_methods


    def _load_classes_from_directory(self, directory, name_prefix):
        testcase_suite = []

        directory = os.path.expanduser(directory)
        directory = os.path.abspath(directory)
        # print(directory)

        for root, _, files in os.walk(directory):
            for file in files:
                if not file.endswith('.py'):
                    continue

                file_path = os.path.join(root, file)
                common_prefix = os.path.commonpath([file_path, directory])
                module_name = os.path.relpath(file_path, common_prefix)
                module_name = '/' + os.path.splitext(module_name)[0]
                # print(f'module_name: {module_name}')

                spec = importlib.util.spec_from_file_location(module_name, file_path)
                module = importlib.util.module_from_spec(spec)
                spec.loader.exec_module(module)

                for name, obj in inspect.getmembers(module, inspect.isclass):
                    if (not name.startswith(name_prefix)):
                        continue
                    testcase_suite.append((module_name, name, obj))

        return testcase_suite

