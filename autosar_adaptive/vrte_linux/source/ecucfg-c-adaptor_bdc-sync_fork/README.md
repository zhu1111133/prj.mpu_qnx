# Introduction 
TODO: Give a short introduction of your project. Let this section explain the objectives or the motivation behind this project. 

# Getting Started
TODO: Guide users through getting your code up and running on their own system. In this section you can talk about:
1.	Installation process
2.	Software dependencies
3.	Latest releases
4.	API references

# Build and Test
TODO: Describe and show how to build your code and run the tests. The up to date config is always in the [pipeline config yml](./azure-pipelines-dsls-tests.yml).

## DSL test

1. Create the test environment with `vrte_fs`` in the `PATH`.
``` bash
conan install tests/studioartifacts/conanfile.txt --update
. activate.sh
```

2. Execute the test (same as in the pipeline).
```
python3 -u tests/studioartifacts/dsls/test_dsl_log.py
```

3. (opt) Update the expected results files.
```
python3 -u tests/studioartifacts/dsls/test_dsl_log.py --overwrite
```

# Contribute
TODO: Explain how other users and developers can contribute to make your code better. 

If you want to learn more about creating good readme files then refer the following [guidelines](https://docs.microsoft.com/en-us/azure/devops/repos/git/create-a-readme?view=azure-devops). You can also seek inspiration from the below readme files:
- [ASP.NET Core](https://github.com/aspnet/Home)
- [Visual Studio Code](https://github.com/Microsoft/vscode)
- [Chakra Core](https://github.com/Microsoft/ChakraCore)
