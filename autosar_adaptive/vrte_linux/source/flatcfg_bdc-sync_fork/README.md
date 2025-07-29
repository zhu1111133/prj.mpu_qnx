# Introduction 
TODO: Give a short introduction of your project. Let this section explain the objectives or the motivation behind this project. 

# Getting Started
TODO: Guide users through getting your code up and running on their own system. In this section you can talk about:
1.	Installation process
2.	Software dependencies
3.	Latest releases
4.	API references

# Build and Test
## Build the software 

Install variant profiles with
 `conna install system_variant_profiles/[^=2.0.0]@vrte-ci/stable --update` 
 
Install conan requirements with
 `conan install . -pr:b default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX -u`
 
Compile
 `conan build .`

## Test 

Enable virtual environment
`python3 -m venv .venv && source .venv/bin/activate`

Install python requirements from file
`pip3 install -r requirements-dev.txt`

Prepare test environment
`python3 tests/scripts/setup.py [-t|--type all|bt|sct|ut]`

Change directory and execute run.py 
`(cd _ut; python run.py)`

# Contribute
TODO: Explain how other users and developers can contribute to make your code better. 

If you want to learn more about creating good readme files then refer the following [guidelines](https://docs.microsoft.com/en-us/azure/devops/repos/git/create-a-readme?view=azure-devops). You can also seek inspiration from the below readme files:
- [ASP.NET Core](https://github.com/aspnet/Home)
- [Visual Studio Code](https://github.com/Microsoft/vscode)
- [Chakra Core](https://github.com/Microsoft/ChakraCore)
