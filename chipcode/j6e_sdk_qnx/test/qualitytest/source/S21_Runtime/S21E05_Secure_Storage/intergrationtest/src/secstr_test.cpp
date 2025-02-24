#include "gtest/gtest.h"
#include "hb_secure_storage_host.h"

#define MAX_DATA_LENGTH 128

class SecStrTest : public ::testing::Test {
protected:
        void SetUp() override {
                ;
        }
        void TearDown() override {
                ;
        }
};

TEST_F(SecStrTest, PrepareAndTerminateTest) {
        int64_t res;
        res = hb_secstor_prepare_tee_session();
        EXPECT_EQ(res, TEEC_SUCCESS);
        hb_secstor_terminate_tee_session();
}

TEST_F(SecStrTest, RPMBCreateDeleteTest) {
        int64_t res;
        char filename[] = "123456";
        uint32_t obj;

        res = hb_secstor_prepare_tee_session();
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_secstor_create(0, filename, sizeof(filename), NULL, 0, 
                          DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_delete(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);

        hb_secstor_terminate_tee_session();
}

TEST_F(SecStrTest, REECreateDeleteTest) {
        int64_t res;
        char filename[] = "123456";
        uint32_t obj;

        res = hb_secstor_prepare_tee_session();
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_secstor_create(1, filename, sizeof(filename), NULL, 0, 
                          DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_delete(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);

        hb_secstor_terminate_tee_session();
}

TEST_F(SecStrTest, RPMBCloseOpenTest) {
        int64_t res;
        char filename[] = "123456";
        uint32_t obj;

        res = hb_secstor_prepare_tee_session();
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_secstor_create(0, filename, sizeof(filename), NULL, 0, 
                          DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_close(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_open(0, filename, sizeof(filename),
                              DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_SHARE_READ, &obj);
        res = hb_secstor_delete(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);

        hb_secstor_terminate_tee_session();
}

TEST_F(SecStrTest, REECloseOpenTest) {
        int64_t res;
        char filename[] = "123456";
        uint32_t obj;

        res = hb_secstor_prepare_tee_session();
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_secstor_create(1, filename, sizeof(filename), NULL, 0, 
                          DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_close(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_open(1, filename, sizeof(filename),
                              DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_SHARE_READ, &obj);
        res = hb_secstor_delete(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);

        hb_secstor_terminate_tee_session();
}

TEST_F(SecStrTest, RPMBWriteReadTest) {
        int64_t res;
        char filename[] = "123456";
        uint32_t obj;
        char data[] = "securestore test";
        char read_data[sizeof(data)];
        size_t read_size = sizeof(data);

        res = hb_secstor_prepare_tee_session();
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_secstor_create(0, filename, sizeof(filename), NULL, 0, 
                          DATA_FLAG_ACCESS_WRITE | DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_OVERWRITE, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_write(obj, data, sizeof(data));
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_close(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_open(0, filename, sizeof(filename),
                              DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_ACCESS_READ | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_read(obj, read_data, sizeof(data), &read_size);
        EXPECT_EQ(res, TEEC_SUCCESS);
        EXPECT_EQ(read_size, sizeof(data));
        EXPECT_EQ(memcmp(read_data, data, sizeof(data)), 0);

        res = hb_secstor_delete(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);

        hb_secstor_terminate_tee_session();
}

TEST_F(SecStrTest, REEWriteReadTest) {
        int64_t res;
        char filename[] = "123456";
        uint32_t obj;
        char data[] = "securestore test";
        char read_data[sizeof(data)];
        size_t read_size = sizeof(data);

        res = hb_secstor_prepare_tee_session();
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_secstor_create(1, filename, sizeof(filename), NULL, 0, 
                          DATA_FLAG_ACCESS_WRITE | DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_OVERWRITE, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_write(obj, data, sizeof(data));
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_close(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_open(1, filename, sizeof(filename),
                              DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_ACCESS_READ | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_read(obj, read_data, sizeof(data), &read_size);
        EXPECT_EQ(res, TEEC_SUCCESS);
        EXPECT_EQ(read_size, sizeof(data));
        EXPECT_EQ(memcmp(read_data, data, sizeof(data)), 0);

        res = hb_secstor_delete(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);

        hb_secstor_terminate_tee_session();
}

TEST_F(SecStrTest, RPMBSeekRenameTruncateTest) {
        int64_t res;
        char filename[] = "123456";
        uint32_t obj;
        char data[] = "securestore test";
        char read_data[sizeof(data)];
        size_t read_size = sizeof(data);

        res = hb_secstor_prepare_tee_session();
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_secstor_create(0, filename, sizeof(filename), (uint8_t *)data, sizeof(data), 
                          DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_ACCESS_READ | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_seek(obj, 2, DATA_SEEK_SET);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_read(obj, read_data, sizeof(data) - 2, &read_size);
        EXPECT_EQ(res, TEEC_SUCCESS);
        EXPECT_EQ(read_size, sizeof(data) - 2);
        EXPECT_EQ(memcmp(read_data, data + 2, sizeof(data) - 2), 0);

        res = hb_secstor_rename(obj, filename + 2, sizeof(filename) - 2);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_close(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_open(0, filename, sizeof(filename),
                              DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_NE(res, TEEC_SUCCESS);
        res = hb_secstor_open(0, filename + 2, sizeof(filename) - 2,
                              DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_ACCESS_WRITE, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_secstor_truncate(obj, 3);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_close(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_open(0, filename + 2, sizeof(filename) - 2,
                              DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_ACCESS_READ | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_read(obj, read_data, sizeof(data), &read_size);
        printf("%c%c%c\n",read_data[0], read_data[1], read_data[2]);
        EXPECT_EQ(res, TEEC_SUCCESS);
        EXPECT_NE(read_size, sizeof(data));
        EXPECT_EQ(memcmp(read_data, data, read_size), 0);

        res = hb_secstor_delete(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);

        hb_secstor_terminate_tee_session();
}

TEST_F(SecStrTest, REESeekRenameTruncateTest) {
        int64_t res;
        char filename[] = "123456";
        uint32_t obj;
        char data[] = "securestore test";
        char read_data[sizeof(data)];
        size_t read_size = sizeof(data);

        res = hb_secstor_prepare_tee_session();
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_secstor_create(1, filename, sizeof(filename), (uint8_t *)data, sizeof(data),
                          DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_ACCESS_READ | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_seek(obj, 2, DATA_SEEK_SET);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_read(obj, read_data, sizeof(data) - 2, &read_size);
        EXPECT_EQ(res, TEEC_SUCCESS);
        EXPECT_EQ(read_size, sizeof(data) - 2);
        EXPECT_EQ(memcmp(read_data, data + 2, sizeof(data) - 2), 0);

        res = hb_secstor_rename(obj, filename + 2, sizeof(filename) - 2);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_close(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_open(1, filename, sizeof(filename),
                              DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_NE(res, TEEC_SUCCESS);
        res = hb_secstor_open(1, filename + 2, sizeof(filename) - 2,
                              DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_ACCESS_WRITE, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_secstor_truncate(obj, 3);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_close(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_open(1, filename + 2, sizeof(filename) - 2,
                              DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_ACCESS_READ | DATA_FLAG_SHARE_READ, &obj);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secstor_read(obj, read_data, sizeof(data), &read_size);
        printf("%c%c%c\n",read_data[0], read_data[1], read_data[2]);
        EXPECT_EQ(res, TEEC_SUCCESS);
        EXPECT_NE(read_size, sizeof(data));
        EXPECT_EQ(memcmp(read_data, data, read_size), 0);

        res = hb_secstor_delete(obj);
        EXPECT_EQ(res, TEEC_SUCCESS);

        hb_secstor_terminate_tee_session();
}