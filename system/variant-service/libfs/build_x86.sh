g++ -o libfileStorage.so -fPIC -shared src/* -Isrc -lpthread
g++ -o test_fileStorage test/sample.cpp libfileStorage.so -Isrc