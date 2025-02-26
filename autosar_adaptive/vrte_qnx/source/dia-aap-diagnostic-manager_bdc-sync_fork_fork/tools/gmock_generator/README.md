**Google Mock** mocks generator based on libclang

### Requirements
 + [wsl] the script has to be run in a wsl/linux environment
 + [python](http://www.python.org)
 + [libclang](http://clang.llvm.org) you can install libclang via "pip install clang" or "sudo apt-get install -y libclang-dev". You might
                                      need to modify the path to the libclang.so via the -l script parameter.


### Usage
```sh
Usage: gmock.py path to file or folder [options]

Options:
  -h, --help                show this help message and exit
  -c FILE, --config=FILE    config FILE (default='gmock.conf')
  -d DIR, --dir=DIR         dir for generated mocks (default='.')
  -l libclang, --libclang=libclang   path to libclang.so (default='/lib/x86_64-linux-gnu/libclang-10.so')
  -s new/old, --syntax=new/old      use old or new gmock syntax (see http://google.github.io/googletest/gmock_cook_book.html, default=old) 
  (default=None)
```

### Example
```sh
./gmock.py file.hpp
```
will create gmock files in current directory for all interfaces

```sh
./gmock.py -c "gmock.conf" -d "test/mocks" -l "namespace::class" file1.hpp file2.hpp
```
will create directory 'test/mocks' and mocks files within this directory for all interfaces which will be within 'namespace::class' declaration

### Integration with the build system
```sh
find project -iname "*.h" -or -iname "*.hpp" | xargs "project/externals/gmock.py"   \
    -c "project/conf/gmock.conf"                                                    \
    -d "project/test/mocks"                                                         \
    -l "Project"                                                                    \
    --                                                                              \
    -D PROJECT                                                                      \
    -Iproject/include                                                               \
```

### Configuration file
possible variables:
 file: given file name
 class_name: name of class the gock file is generated for
 year: current year
 guard: header guard
 namespaces_begin: defined namespaces the class is embedded to
 template: template parameters
 template_interface: template interface class
 interface: interface class
 mock_methods_public: generated public gmock methods
 mock_methods_private: generated private gmock methods
 mock_methods_protected: generated protected gmock methods
 functions: functions defined outside the class
 mock_file_hpp: mock header file
 mock_file_cpp: mock source file


