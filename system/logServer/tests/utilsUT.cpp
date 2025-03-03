#include "gtest/gtest.h"
#define protected public
#define private public

#include <memory>
#include <fstream>
#include <cstdio>

#include "FileWriter.h"
#include "LogFileHelper.h"
#include "ziparchive.hpp"
#include "filesystem.hpp"
#include "Process.hpp"
#include "stub.h"
#include "zip.h"

int mock_zip_arcchive_is_directory_flag = 0;
int mock_zip_arcchive_is_file_flag = 0;
int mock_zip_arcchive_list_dir_flag = 0;
int mock_remove_flag = 0;

class UTILSUT :public ::testing::Test
{
protected:
    void SetUp()
    {
    }
    void TearDown()
    {

    }
};

/*filewriter.cpp*/
TEST_F(UTILSUT, openFile){
    system("touch ./log_ut_filewrite_testfile.txt");
    char tdata = 'a';
    char adata[8192] = {0};
    std::string file  = "./log_ut_filewrite_testfile.txt";
    FileWriter testfw(file,4096,1,true);
    testfw.openFile(file,true);
    (void)testfw.size();
    testfw.fd_ =fopen(file.c_str(),"r");
    (void)testfw.size();
    fclose(testfw.fd_);
    testfw.closeFile();

    testfw.filename_.clear();
    testfw.reopen(true);
    testfw.filename_ = "./log_ut_filewrite_testfile.txt";
    testfw.reopen(true);
    testfw.writeFile(&tdata,sizeof(char));
    testfw.syncFile();

    testfw.writeFile(NULL,sizeof(char));
    testfw.mBaseName.clear();
    testfw.mBaseName = "./asw";
    testfw.mFileIndex = 1;
    testfw.writeFile(adata,sizeof(adata));/*new_size > mMaxFileSize */
    testfw.closeFile();
    testfw.writeFile(&tdata,sizeof(char));

    std::string file2  = "/proc/log_ut_filewrite_testfile.txt";
    FileWriter testfw2(file2,4096,1,true);
    testfw2.writeFile(&tdata,sizeof(char));/*size dont match*/
    testfw2.closeFile();

    system("rm -f ./log_ut_filewrite_testfile.txt");
}

int mock_close_throw_err(int __fd)
{
    throw std::system_error();
    return -1;
}
TEST_F(UTILSUT, closefile_failed){
    std::string file  = "./log_ut_filewrite_testfile.txt";
    FileWriter testfw(file,4096,1,true);
    Stub stub;
    stub.set(close, mock_close_throw_err);
    testfw.openFile(file,true);
    testfw.closeFile();
    system("rm -rf ./log_ut_filewrite_testfile.txt");
}
int mock_zip_entry_open_false(struct zip *za, const char *fname)
{
    return -1;
}
TEST_F(UTILSUT, compress_file){
    system("touch ./log_ut_filewrite_testfile.txt");
    std::string file  = "./log_ut_filewrite_testfile.txt";
    FileWriter testfw(file,4096,1,true);
    testfw.compress_file("./log_ut_filewrite_testfile.txt");
    sleep(1);
    testfw.compress_file("/proc/log_ut_filewrite_testfile2.txt");/*zip == nullptr */
    system("rm -rf ./log_ut_filewrite_testfile.txt");
}

TEST_F(UTILSUT, compress_file_entry_false){
    Stub stub;
    stub.set(zip_entry_open, mock_zip_entry_open_false);
    system("touch ./log_ut_filewrite_testfile.txt");
    std::string file  = "./log_ut_filewrite_testfile.txt";
    FileWriter testfw(file,4096,1,true);
    testfw.compress_file("./log_ut_filewrite_testfile.txt");
    system("rm -rf ./log_ut_filewrite_testfile.txt");
}

TEST_F(UTILSUT, rotate_t)
{
    system("touch ./asw_1.txt");
    std::string file  = "./asw_1.txt";
    FileWriter testfw(file,4096,1,true);
    testfw.mBaseName.clear();
    testfw.mBaseName = "./asw";
    testfw.mFileIndex = 0;
    testfw.mMaxFileNum = 10;
    testfw.mIsCompress = true;
    testfw.mFileVec.push_back("./asw_1.zip");
    testfw.mFileVec.push_back("./asw_1.txt");
    testfw.mFileVec.push_back("./asw_2147483648_1.zip");
    testfw.mFileVec.push_back("./asw_1_1.txt");
    testfw.mFileVec.push_back("./asw_1_1.zip");
    testfw.mFileVec.push_back("./asw_2147483648_1.txt");
    testfw.rotate();
    sleep(2);
    testfw.closeFile();

    testfw.mBaseName.clear();
    testfw.mBaseName = "/asw";
    testfw.mFileIndex = 1;

    testfw.mFileVec.push_back("./asw_1.zip");
    testfw.mFileVec.push_back("./asw_1.txt");
    testfw.mFileVec.push_back("./bsw_1.zip");
    testfw.mFileVec.push_back("./bsw_1.txt");
    testfw.mFileVec.push_back("./csw_1.zip");
    testfw.mFileVec.push_back("./csw_1.txt");
    testfw.rotate();/*for path_exist is not exist*/
    system("rm -rf ./asw*.txt");
    sleep(1);
}

int mock_system_false(const char* command)
{
    return -1;
}
/*LogFileHelper.cpp*/
TEST_F(UTILSUT,filehelp_func_test){
    file_helper fh_;
    std::string path;
    path.clear();
    fh_.isDir(path);
    fh_.fileSize(path.c_str());
    path = "test";
    fh_.isDir(path);
    path.clear();
    path = "/tmp";
    fh_.isDir(path);
    fh_.fileSize(path.c_str());
    path.clear();
    path = "/tmp/log_ut_file.txt";
    fh_.isDir(path);
    fh_.fileSize(path.c_str());
    std::string path2{"/tmp/log_ut_file_2.txt"};
    {
        Stub stub;
        stub.set(ADDR(std, system), mock_system_false);
        fh_.copyFile(path,path2);
    }
    fh_.copyFile(path,path2);
    path2 = "-h";
    fh_.copyFile(path,path2);
    path = "test";
    fh_.copyFile(path,path2);
}
TEST_F(UTILSUT,folder_test){
    file_helper fh_;
    std::vector<std::string> path_vec;
    std::string path;
    path.clear();
    fh_.get_all_folder(path,path_vec);
    fh_.GetDirectorySize(path.c_str());
    path_vec.clear();
    fh_.get_folder_file(path,path_vec);
    path = "/tmp";
    fh_.GetDirectorySize(path.c_str());
    path_vec.clear();
    fh_.get_all_folder(path,path_vec);
    path_vec.clear();
    fh_.get_folder_file(path,path_vec);
}

/*ziparchive.cpp */
TEST_F(UTILSUT,zip_filesystem_test){

    bosch::bsw::ZipArchive zip_;
    bosch::bsw::FileSystem fs_;
    int i;
    std::string dirpath{"./logM_ut"};
    std::string zippath{"./logM_ut/test.zip"};
    std::string testfile{"./logM_ut/1.txt"};
    std::string subfile{"./logM_ut/sub1/1.txt"};
    std::string subdirpath{"./logM_ut/sub1"};
    std::string out;

    system("rm -rf logM_ut");
    fs_.create_directory(dirpath);
    zip_.open(dirpath,'w');
    zip_.open(zippath,'w');
    fs_.is_directory("./logM_ut2");
    fs_.list_directory("./logM_ut2");
    zip_.add_folder_to_archive("./logM_ut2");
    zip_.add_folder_to_archive(dirpath);
    fs_.write_file(testfile,"testzip_1");
    fs_.write_file(subfile,"testzipsuib_1");
    fs_.is_file(subfile);
    fs_.create_directory(subdirpath);
    zip_.add_folder_to_archive(dirpath);
    fs_.read_file(subfile,out);
    fs_.write_file(subfile,"testzipsuib_1");
    fs_.read_file(subfile,out);
    zip_.add_folder_to_archive(dirpath);
    fs_.current_path(out);
    fs_.remove_file(subfile);

    zip_.close();
    system("rm -rf ./logM_ut");

}


bool mock_is_file_stub_1(const bosch::bsw::String& path)
{
    if(mock_zip_arcchive_is_file_flag == 0)
    {   
        std::cout << "_________[" << __FUNCTION__ << "]______"<< __LINE__ << "_________" << std::endl;
        return true;
    }
    if(mock_zip_arcchive_is_file_flag == 1)
    {
        std::cout << "_________[" << __FUNCTION__ << "]______"<< __LINE__ << "_________" << std::endl;
        return false;
    }
    return true;
}

bool mock_is_directory_stub_1(const bosch::bsw::String& path)
{
    if(mock_zip_arcchive_is_directory_flag == 0)
    {
        mock_zip_arcchive_is_file_flag = 1;
        mock_zip_arcchive_is_directory_flag = 1;
        std::cout << "_________[" << __FUNCTION__ << "]______"<< __LINE__ << "_________" << std::endl;
        return true;
    }

    if(mock_zip_arcchive_is_directory_flag == 1)
    {
        std::cout << "_________[" << __FUNCTION__ << "]______"<< __LINE__ << "_________" << std::endl;
        return false;
    }
}

bosch::bsw::Vector<bosch::bsw::String> mock_list_directory_stub_1(const bosch::bsw::String& path)
{
     bosch::bsw::Vector<bosch::bsw::String> res{"qwdqwd", "adwqd", "sub.txt"};
    if(mock_zip_arcchive_list_dir_flag == 0)
    {
        std::cout << "_________[" << __FUNCTION__ << "]______"<< __LINE__ << "_________" << std::endl;
    }

    if(mock_zip_arcchive_list_dir_flag == 1)
    {
        std::cout << "_________[" << __FUNCTION__ << "]______"<< __LINE__ << "_________" << std::endl;
    }
    return std::move(res);
}

TEST_F(UTILSUT,add_folder_to_archive_test_true)
{
    std::string out;
    bosch::bsw::ZipArchive zip_;
    // bosch::bsw::FileSystem fs_;
    system("mkdir -p ./logM_ut");
    system("touch ./logM_ut/sub.txt");

    Stub stub;
    // stub.set(ADDR(bosch::bsw::FileSystem, is_file), mock_is_file_stub_1);
    // stub.set(ADDR(bosch::bsw::FileSystem, is_directory), mock_is_directory_stub_1);
    stub.set(ADDR(bosch::bsw::FileSystem, list_directory), mock_list_directory_stub_1);

    zip_.add_folder_to_archive("./logM_ut");



}

TEST_F(UTILSUT,current_path_test)
{
    bosch::bsw::ZipArchive zip_;
    bosch::bsw::FileSystem fs_;
    int i;
    exm::testing::FailGetcwdIn(1);
    bosch::bsw::String dir = "./";
    fs_.current_path(dir);

}


TEST_F(UTILSUT,get_cur_folder_file_test){
    file_helper fh_;
    std::string path;
    std::vector<std::string> path_vec;

    path.clear();
    path = "./ut_test/";
    system("mkdir -p ./ut_test/");

    fh_.get_cur_folder_file(path, path_vec);
}


int32_t mock_isDir_false(const filename_t& path)
{
    return 0;
}
int32_t mock_isDir_true(const filename_t& path)
{
    return 1;
}

TEST_F(UTILSUT,get_cur_folder_file_test_1){
    file_helper fh_;
    std::string path;
    std::vector<std::string> path_vec;

    path.clear();
    path = "./ut_test/";
    system("mkdir -p ./ut_test/");

    Stub stub;
    stub.set(ADDR(file_helper, isDir), mock_isDir_false);
    fh_.get_cur_folder_file(path, path_vec);
}


TEST_F(UTILSUT,mkdir_test){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "./ut_test/";
    system("mkdir -p ./ut_test/");

    fh_.mkdir_(path);
}



TEST_F(UTILSUT,create_dir_test){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "qwdasdwq";
    // system("mkdir -p ./ut_test/");
    fh_.create_dir(path);
}

TEST_F(UTILSUT,fopen_s_test){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "qwdasdwq";
    // system("mkdir -p ./ut_test/");
    FILE f;
    FILE* f1 = &f;

    fh_.fopen_s(&f1, path, path);
    fh_.fopen_s(nullptr, path, path);
}


TEST_F(UTILSUT,filename_to_str_test){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "qwdasdwq";
    // system("mkdir -p ./ut_test/");
    fh_.filename_to_str(path);
}

TEST_F(UTILSUT,fsync_test){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "qwdasdwq";
    // system("mkdir -p ./ut_test/");
    FILE f;
    fh_.fsync(&f);
}

TEST_F(UTILSUT,fsync_test_1){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "./ut_test/";
    system("mkdir -p ./ut_test/");
    system("touch ./ut_test/1.txt");

    FILE* f = ::fopen("./ut_test/1.txt", "w");
    fh_.fsync(f);
}

TEST_F(UTILSUT,filesize_test){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "./ut_test/";
    system("mkdir -p ./ut_test/");
    system("touch ./ut_test/1.txt");

    // FILE* f = ::fopen("./ut_test/1.txt", "w");
    FILE f;

    fh_.filesize(&f);
}


TEST_F(UTILSUT,fileSize_test){
    file_helper fh_;
    char *path;

    fh_.fileSize(path);
}

TEST_F(UTILSUT,split_by_extension_test){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "asdwad";
    // system("mkdir -p ./ut_test/");
    // system("touch ./ut_test/1.txt");

    fh_.split_by_extension(path);
}

TEST_F(UTILSUT,split_by_extension_test_1){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "a./sdwad";
    // system("mkdir -p ./ut_test/");
    // system("touch ./ut_test/1.txt");

    fh_.split_by_extension(path);
}

TEST_F(UTILSUT,split_by_last_path_test){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "asdwad";
    // system("mkdir -p ./ut_test/");
    // system("touch ./ut_test/1.txt");
    fh_.split_by_last_path(path);
}


TEST_F(UTILSUT,remove_test){
    file_helper fh_;
    std::string path;
    path.clear();
    path = "asdwad";
    // system("mkdir -p ./ut_test/");
    // system("touch ./ut_test/1.txt");
    fh_.remove(path);
}

TEST_F(UTILSUT,remove_test_1){
    file_helper fh_;
    std::string path;
    path.clear();
    system("rm -rf ./ut_test");

    path = "./ut_test/";
    system("mkdir -p ./ut_test/");
    system("touch ./ut_test/1.txt");
    fh_.remove(path);
    system("rm -rf ./ut_test");
}


TEST_F(UTILSUT,remove_test_2){
    file_helper fh_;
    std::string path;
    path.clear();
    system("rm -rf ./ut_test");

    path = "./ut_test";
    system("mkdir -p ./ut_test/");
    system("touch ./ut_test/1.txt");

    fh_.remove(path);
    system("rm -rf ./ut_test");

}

TEST_F(UTILSUT,remove_test_3){
    file_helper fh_;
    std::string path1;
    path1.clear();
    path1 = "./ut_test";
    system("rm -rf ./ut_test");

    system("mkdir -p ./ut_test/");
    system("mkdir -p ./ut_test/sub/");
    system("touch ./ut_test/1.txt");
    Stub stub;
    stub.set(ADDR(file_helper, isDir), mock_isDir_true);

    mock_remove_flag = 1;
    fh_.remove(path1);
    mock_remove_flag = 0;

    system("rm -rf ./ut_test");

}

TEST_F(UTILSUT,remove_test_4){
    file_helper fh_;
    std::string path1;
    path1.clear();
    path1 = "./ut_test";
    system("rm -rf ./ut_test");

    system("mkdir -p ./ut_test/");
    system("mkdir -p ./ut_test/sub/");
    system("touch ./ut_test/1.txt");
    Stub stub;
    stub.set(ADDR(file_helper, isDir), mock_isDir_true);

    fh_.remove(path1);

    system("rm -rf ./ut_test");

}



size_t mock_remove_false(const char* pathname)
{
    return 0;
}

TEST_F(UTILSUT,remove_test_5){
    file_helper fh_;
    std::string path1;
    path1.clear();
    path1 = "./ut_test";
    system("rm -rf ./ut_test");
    system("mkdir -p ./ut_test/");
    system("mkdir -p ./ut_test/sub/");
    system("touch ./ut_test/1.txt");

    Stub stub;
    stub.set(static_cast<int(*)(const char*)>(std::remove), mock_remove_false);

    fh_.remove(path1);

    system("rm -rf ./ut_test");

}


TEST_F(UTILSUT,rename_test){
    file_helper fh_;
    std::string path1;
    std::string path2;
    path1.clear();
    path2.clear();
    path1 = "./ut_test";
    path2 = "./1ut_test";


    fh_.rename(path1, path2);


}

