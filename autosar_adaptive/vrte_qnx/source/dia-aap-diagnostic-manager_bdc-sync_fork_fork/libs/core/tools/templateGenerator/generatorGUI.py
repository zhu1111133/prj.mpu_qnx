# -*- coding: utf-8 -*-
# !/bin/python

# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
#

import version
import adapterPluginRepo

import os
import math
import shutil

from tkinter import *
import tkinter as tk
from tkinter import ttk
from tkinter import filedialog
from tkinter import messagebox

from TemplateHandler import DiagModuleFileGenerator


class TemplateGeneratorGUI(tk.Tk):
    def __init__(self):
        tk.Tk.__init__(self)
        style = ttk.Style()
        style.configure("DG.TLabel", foreground="black")
        style.configure("DG.TButton", foreground="black", background="grey")

        # get current working directory
        cwd = os.getcwd()
        self.module_folder = cwd

        ## GUI Building ##
        # Header
        self.header = tk.Label(
            self,
            text="Diagnose Plugin/Adapter Generator\n Version " + str(version.VERSION),
            bg="blue",
            fg="white",
        )
        self.header.grid(sticky="WENS", row=0, column=0, rowspan=2, columnspan=8)

        # Module Name
        self.label_module_name = ttk.Label(self, text="Module Name", style="DG.TLabel")
        self.label_module_name.grid(row=3, column=0)
        # Input Text - Module Name
        self.entry_module_name = ttk.Entry(self)
        self.entry_module_name.grid(sticky="WE", row=3, column=2, columnspan=4)
        self.label_module_name_example = ttk.Label(
            self, text="e.q. ECUReset", style="DG.TLabel"
        )
        self.label_module_name_example.grid(sticky="S", row=3, column=6)

        # Module Types
        self.label_module_type = ttk.Label(self, text="Module Type", style="DG.TLabel")
        self.label_module_type.grid(sticky="S", row=5, column=0, columnspan=3)
        self.module_type_group = IntVar()
        self.plugin_radio = ttk.Radiobutton(
            self, text="Plugin:", variable=self.module_type_group, value=1
        )
        self.plugin_radio.grid(sticky="S", row=6, column=0)
        self.plugin_radio.invoke()
        self.adapter_radio = ttk.Radiobutton(
            self, text="Adapter:", variable=self.module_type_group, value=2
        )
        self.adapter_radio.grid(sticky="S", row=6, column=2)

        # Module Class
        self.label_module_type = ttk.Label(self, text="Module Class", style="DG.TLabel")
        self.label_module_type.grid(sticky="S", row=5, column=5, columnspan=3)
        self.module_class_group = IntVar()
        self.core_radio = ttk.Radiobutton(
            self, text="Core:", variable=self.module_class_group, value=1
        )
        self.core_radio.grid(sticky="S", row=6, column=5)
        self.core_radio.invoke()
        self.custom_radio = ttk.Radiobutton(
            self, text="Custom:", variable=self.module_class_group, value=2
        )
        self.custom_radio.grid(sticky="S", row=6, column=7)

        # Folder
        self.label_module_folder = ttk.Label(
            self, text="Root Folder", style="DG.TLabel"
        )
        self.label_module_folder.grid(row=8, column=0)

        self.label_module_folder_example = ttk.Label(
            self, text=str(self.module_folder), style="DG.TLabel"
        )
        self.label_module_folder_example.grid(sticky="W", row=8, column=2, columnspan=4)

        self.label_module_folder_btn = ttk.Button(
            self, text="Select", command=self._on_button_module_folder
        )
        self.label_module_folder_btn.grid(sticky="S", row=8, column=6)

        self.label_module_folder_check_var = IntVar()
        self.label_module_folder_check = ttk.Checkbutton(
            self, text="Force overwrite", variable=self.label_module_folder_check_var
        )
        self.label_module_folder_check.grid(sticky="W", row=8, column=7)

        self.buildDependencies = tk.Label(
            self,
            text="Build Dependencies for this Plugin/Adapter",
            bg="lime",
            fg="black",
        )
        self.buildDependencies.grid(
            sticky="WENS", row=10, column=0, rowspan=1, columnspan=8
        )

        # create a copy of the map with all Adapters and Plugins
        #   (later we will mark a depending plugin or adapter from this map)
        # Module Checkboxes
        self.module_build_dependency_list = adapterPluginRepo.MODULE_DEPENDENCY_REPO.copy()
        self.module_runtime_dependency_list = adapterPluginRepo.MODULE_DEPENDENCY_REPO.copy()

        #  This List will contain the following parts
        #   [0] - IntVar
        #   [1] - Checkbutton
        #   [2] - Text
        self.module_build_dep_list = []
        self.module_runtime_dep_list = []

        # compute number of rows needed for placing modules
        elements_per_col = int(math.ceil(len(self.module_build_dependency_list) / 4))
        counter_r = 0
        counter_c = 0

        # Create checkbox list for modules
        for k, v in self.module_build_dependency_list.items():
            element1 = str(k)
            element2 = IntVar()
            element3 = ttk.Checkbutton(self, text=element1, variable=element2)

            list_element = [element1, element2, element3]

            # Space of 10 before
            # We have 5 GUI widget elements (each use 2 rows --> 10 rows offset)
            row_pos = 11 + counter_r

            list_element[2].grid(sticky="W", row=row_pos, column=counter_c)
            self.module_build_dep_list.append(list_element)

            # Check if we have to change the column
            counter_r += 1

            if counter_r >= elements_per_col:
                counter_r = 0
                counter_c += 2

        elements_per_col = int(math.ceil(len(self.module_build_dependency_list) / 4))
        counter_r = 0
        counter_c = 0

        self.runtimeDependencies = tk.Label(
            self,
            text="Runtime Dependencies for this Plugin/Adapter",
            bg="lime",
            fg="black",
        )
        self.runtimeDependencies.grid(
            sticky="WENS", row=11 + elements_per_col, column=0, rowspan=1, columnspan=8
        )

        # Create checkbox list for modules
        for k, v in self.module_runtime_dependency_list.items():
            element1 = str(k)
            element2 = IntVar()
            element3 = ttk.Checkbutton(self, text=element1, variable=element2)

            list_element = [element1, element2, element3]

            # Space of 10 before
            # We have 5 GUI widget elements (each use 2 rows --> 10 rows offset)
            row_pos = 12 + elements_per_col + counter_r

            list_element[2].grid(sticky="W", row=row_pos, column=counter_c)
            self.module_runtime_dep_list.append(list_element)

            # Check if we have to change the column
            counter_r += 1

            if counter_r >= elements_per_col:
                counter_r = 0
                counter_c += 2

        # Create the RUN button
        self.label_module_gen_run = ttk.Button(
            self, text="RUN", command=self._on_button_module_gen_run, style="DG.TButton"
        )
        self.label_module_gen_run.grid(
            sticky="WE",
            row=12 + elements_per_col + elements_per_col + 1,
            column=0,
            columnspan=8,
        )

        col_count, row_count = self.grid_size()

        for col in range(col_count):
            self.grid_columnconfigure(col, minsize=20)

        for row in range(row_count):
            self.grid_rowconfigure(row, minsize=20)

    ## Button callback for selecting a folder
    def _on_button_module_folder(self):
        self.module_folder = filedialog.askdirectory()
        self.label_module_folder_example.config(text=str(self.module_folder))

    ## Button callback for RUN
    def _on_button_module_gen_run(self):
        # Set dependencies
        for x in self.module_build_dep_list:
            if x[1].get() == 1:
                self.module_build_dependency_list[x[0]] = "yes"

        for x in self.module_runtime_dep_list:
            if x[1].get() == 1:
                self.module_runtime_dependency_list[x[0]] = "yes"

        for k, v in self.module_build_dependency_list.items():
            print(k, v)

        for k, v in self.module_runtime_dependency_list.items():
            print(k, v)

        module_type = "unknown"
        # 1 Plugin
        # 2 Adapter
        if self.module_type_group.get() == 1:
            module_type = "Plugin"
        elif self.module_type_group.get() == 2:
            module_type = "Adapter"
        else:
            messagebox.showerror("Module Type", "Module Type is not set correctly.")
            return

        class_type = "unknown"
        if self.module_class_group.get() == 1:
            class_type = "core"
        elif self.module_class_group.get() == 2:
            class_type = "custom"
        else:
            messagebox.showerror("Class Type", "Class Type is not set correctly.")
            return

        # Create variables for DiagModuleFileGenerator
        root_namespace = "dia"
        module_name = self.entry_module_name.get()

        if len(module_name) <= 0:
            messagebox.showerror("Module Name", "Please give a Module Name.")
            return

        directory_name = (
            root_namespace.lower()
            + "_"
            + class_type.lower()
            + module_type.lower()
            + "_"
            + module_name.lower()
        )

        new_directory = os.path.join(self.module_folder, directory_name)

        try:
            if not os.path.exists(new_directory):
                os.mkdir(new_directory)
            else:
                print("")
                print("!!!!")
                print("!! The provided Directory ")
                print("!! %s" % new_directory)
                print("!! already exists !!")
                print("!!!!")

                if self.label_module_folder_check_var.get() == 1:
                    shutil.rmtree(new_directory)
                    os.mkdir(new_directory)
                else:
                    print("This script returns now ... nothing was generated.")

                    messagebox.showerror(
                        "Directory Handling",
                        "The folder exists and force overwrite is not enabled",
                    )
                    return

                print("")
        except OSError:
            print("Creation of the directory %s failed" % new_directory)
            messagebox.showerror(
                "Directory Handling",
                "Creation of the directory " + new_directory + "failed",
            )
            return
        else:
            print("Successfully created the directory:  %s " % new_directory)

            print("module_name                      " + str(module_name))
            print("new_directory                    " + str(new_directory))
            print("root_namespace                   " + str(root_namespace))
            print(
                "self.moduleBuildDependencyList   "
                + str(self.module_build_dependency_list)
            )
            print(
                "self.moduleRuntimeDependencyList "
                + str(self.module_runtime_dependency_list)
            )

        tmp_C = DiagModuleFileGenerator(
            module_name,
            new_directory,
            root_namespace,
            class_type,
            module_type,
            self.module_build_dependency_list,
            self.module_runtime_dependency_list,
        )

    ## We will remove all non-word characters (everything except numbers and letters) and will replace it with an underscore
    #
    # @param[in] s
    # @return cleaned string
    def clean_up_string(self, in_string):
        # Remove all non-word characters (everything except numbers and letters) with an underscore
        out_string = re.sub(r"[^\w\s]", "_", in_string)

        # Replace all whitespace with a underscore
        out_string = re.sub(r"\s+", "_", out_string)

        if in_string != out_string:
            print("!! We fixed your input string")
            print("Original: %s" % in_string)
            print("New     : %s" % out_string)
        return out_string


app = TemplateGeneratorGUI()
app.mainloop()
