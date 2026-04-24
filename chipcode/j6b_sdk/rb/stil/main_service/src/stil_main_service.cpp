/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file		stil_main_service.cpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp

/// ==============================================================================
/// Includes and global declarations

#include "stil_main_service.hpp"

/// Macros
#define pr_fmt(fmt)		"[stil_main_service] " fmt

#define SMP_LEN				(8192)/**< sample send and recv data max length, should match pkg_size_max in JSON */
#define SMP_TIMEOUT_VAL		(1000)/**< sample recv timeout value in ms*/
#define RECV_TIMEOUT_S      (1)  /**< Total timeout for receiving a full message in seconds */
#define SMP_USLEEP_1MS		(1000u)/**< sample sleep 1ms*/
#define SMP_USLEEP_10MS		(10000u)/**< sample sleep 10ms*/
#define SMP_USLEEP_100MS	(100000u)/**< sample sleep 10ms*/
#define SMP_SLEEP_1S		(1u)/**< sample sleep 1s*/
#define SMP_CFG_FILE		"dep/ipcfhal_config.json"

#define pr_raw(fmt, ...)	fprintf(stdout, fmt, ##__VA_ARGS__)
#define pr_info(fmt, ...)	fprintf(stdout, pr_fmt(fmt), ##__VA_ARGS__)
#define pr_err(fmt, ...)	fprintf(stderr, pr_fmt(fmt), ##__VA_ARGS__)


/// =============================================================================
/// Function prototypes
std::unique_ptr<std::vector<uint8_t>> receive_message(ipcfhal_chan_t ch);


/// =============================================================================
/// Locals

// New structures for message handling
#pragma pack(push, 1)
struct message_header_t {
    uint32_t length;
    uint32_t crc32;
};
#pragma pack(pop)

struct poll_thread_data_t {
    ipcfhal_chan_t ch;
    std::vector<uint8_t> received_data;
    std::mutex mtx;
    std::condition_variable cv;
    bool stop_thread = false;
    bool error_occured = false;
};

/// =============================================================================
// Auxiliary functions

// CRC32 calculation function
uint32_t crc32_calc(const uint8_t *data, size_t length) {
    
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < length; i++) {
        uint8_t byte = data[i];
        crc = crc ^ byte;
        for (int j = 0; j < 8; j++) {
            uint32_t mask = -(crc & 1);
            crc = (crc >> 1) ^ (0xEDB88320 & mask);
        }
    }
    return ~crc;
}

void send_ack(ipcfhal_chan_t& ch, const std::string& status) {
    
    int32_t ret = hb_ipcfhal_send((const uint8_t*)status.c_str(), status.length(), &ch);
    if (ret != (int32_t)status.length()) {
        pr_err("Failed to send ACK '%s'. ret: %d\n", status.c_str(), ret);
    } else {
        pr_info("Sent ACK: '%s'\n", status.c_str());
    }
}

void polling_thread_func(poll_thread_data_t* thread_data) {
    
    uint8_t buffer[SMP_LEN];
    
    while (true) {
        {
            std::lock_guard<std::mutex> lock(thread_data->mtx);
            if (thread_data->stop_thread) {
                break;
            }
        }

        int32_t bytes_received = hb_ipcfhal_recv(buffer, sizeof(buffer), SMP_TIMEOUT_VAL, &thread_data->ch);

        if (bytes_received > 0) {
            std::lock_guard<std::mutex> lock(thread_data->mtx);
            thread_data->received_data.insert(thread_data->received_data.end(), buffer, buffer + bytes_received);
            thread_data->cv.notify_one();
        } else if (bytes_received < 0 && bytes_received != IPCF_HAL_E_TIMEOUT) {
            pr_err("IPCF HAL receive error: %d\n", bytes_received);
            std::lock_guard<std::mutex> lock(thread_data->mtx);
            thread_data->error_occured = true;
            thread_data->cv.notify_one();
            break;
        }
        // If timeout, just continue polling
    }
    pr_info("Polling thread finished.\n");
}

bool init_ipcf_channel(const char* json_path, const char* chan_name, ipcfhal_chan_t* ch) {
    
    if (hb_ipcfhal_getchan_byjson(chan_name, ch, json_path) != IPCF_HAL_E_OK) {
        pr_err("Get channel info failed for '%s'\n", chan_name);
        return false;
    }

    if (hb_ipcfhal_init(ch) != IPCF_HAL_E_OK) {
        pr_err("ipcfhal init failed\n");
        return false;
    }

    if (hb_ipcfhal_config(ch) != IPCF_HAL_E_OK) {
        pr_err("ipcfhal config failed\n");
        hb_ipcfhal_deinit(ch);
        return false;
    }
    return true;
}


std::unique_ptr<std::vector<uint8_t>> receive_message(ipcfhal_chan_t ch) {

    poll_thread_data_t thread_data;
    thread_data.ch = ch;
    std::thread poller(polling_thread_func, &thread_data);

    message_header_t header;
    uint32_t total_payload_len = 0;
    uint32_t expected_crc = 0;
    
    {
        std::unique_lock<std::mutex> lock(thread_data.mtx);
        pr_info("Waiting for message header...\n");
        // Wait for header
        if (!thread_data.cv.wait_for(lock, std::chrono::seconds(RECV_TIMEOUT_S), [&] {
            return thread_data.received_data.size() >= sizeof(header) || thread_data.error_occured;
        })) {
            pr_err("Timeout waiting for message header.\n");
            send_ack(ch, "timeout");
            goto cleanup;
        }

        if (thread_data.error_occured) {
            pr_err("Error occurred in polling thread.\n");
            send_ack(ch, "error");
            goto cleanup;
        }

        memcpy(&header, thread_data.received_data.data(), sizeof(header));
        total_payload_len = header.length;
        expected_crc = header.crc32;
        
        pr_info("Header received: total_payload_len=%u, crc32=0x%X\n", total_payload_len, expected_crc);

        // Wait for the rest of the payload
        pr_info("Waiting for payload...\n");
        if (!thread_data.cv.wait_for(lock, std::chrono::seconds(RECV_TIMEOUT_S), [&] {
            return (thread_data.received_data.size() >= (sizeof(header) + total_payload_len)) || thread_data.error_occured;
        })) {
            pr_err("Timeout waiting for full payload. Received %zu bytes, expected %u.\n", thread_data.received_data.size() - sizeof(header), total_payload_len);
            send_ack(ch, "timeout");
            goto cleanup;
        }
        
        if (thread_data.error_occured) {
            pr_err("Error occurred in polling thread while receiving payload.\n");
            send_ack(ch, "error");
            goto cleanup;
        }
    }

    // At this point, we have all the data. The polling thread can be stopped.
    {
        std::lock_guard<std::mutex> lock(thread_data.mtx);
        thread_data.stop_thread = true;
    }
    poller.join();

    // Process received data
    {
        std::lock_guard<std::mutex> lock(thread_data.mtx);
        
        auto payload_ptr = thread_data.received_data.data() + sizeof(header);
        size_t payload_size = thread_data.received_data.size() - sizeof(header);

        if (payload_size < total_payload_len) {
             pr_err("Incomplete payload received. Got %zu, expected %u\n", payload_size, total_payload_len);
             send_ack(ch, "error");
             hb_ipcfhal_deinit(&ch);
             return nullptr;
        }

        uint32_t calculated_crc = crc32_calc(payload_ptr, total_payload_len);
        pr_info("Payload received. Calculated CRC: 0x%X\n", calculated_crc);

        if (calculated_crc == expected_crc) {
            pr_info("CRC check OK.\n");
            send_ack(ch, "ok");
            auto payload = std::make_unique<std::vector<uint8_t>>(payload_ptr, payload_ptr + total_payload_len);
            hb_ipcfhal_deinit(&ch);
            return payload;
        } else {
            pr_err("CRC check FAILED. Expected 0x%X, got 0x%X\n", expected_crc, calculated_crc);
            send_ack(ch, "error");
        }
    }

cleanup:
    {
        std::lock_guard<std::mutex> lock(thread_data.mtx);
        thread_data.stop_thread = true;
    }
    if(poller.joinable()) poller.join();
    return nullptr;
}

/// @brief Saves an application from memory to the filesystem and makes it executable.
/// @param app_ptr Pointer to the binary data in memory.
/// @param app_size The size of the binary data in bytes.
/// @param filename The path where the application will be saved.
/// @return True if successful, false otherwise.
bool save_and_make_executable(const void* app_ptr, size_t app_size, const std::string& filename) {
    if (!app_ptr || app_size == 0) {
        pr_err("Invalid application pointer or size.\n");
        return false;
    }

    // 1. Create and open the file
    std::ofstream outfile(filename, std::ios::binary | std::ios::trunc);
    if (!outfile.is_open()) {
        pr_err("Failed to open file for writing: %s\n", filename.c_str());
        return false;
    }

    // 2. Write the binary content to the file
    outfile.write(static_cast<const char*>(app_ptr), app_size);
    if (!outfile) {
        pr_err("Failed to write to file: %s\n", filename.c_str());
        outfile.close();
        return false;
    }
    outfile.close();

    // 3. Grant execution permission to the file
    if (chmod(filename.c_str(), S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH) != 0) { // rwxr-xr-x
        pr_err("chmod() failed on file: %s\n", filename.c_str());
        // The file is created, but permissions are not set. Depending on requirements,
        // we might want to delete it. For now, we just report the error.
        return false;
    }

    pr_info("Application saved to %s and made executable.\n", filename.c_str());
    return true;
}

/// @brief Executes an application from the filesystem asynchronously.
/// @param app_path The full path to the executable application.
/// @param params A string containing the execution parameters (e.g., "-a -b").
/// @return std::future<std::string> which will contain the output of the command upon completion.
std::future<std::string> execute_from_filesystem_async(const std::string& app_path, const std::string& params) {
    return std::async(std::launch::async, [app_path, params]() -> std::string {
        // 1. Assemble and run the command
        std::string command = app_path + " " + params;
        std::string result;
        std::array<char, 256> buffer;

        // 2. Manage popen with a unique_ptr for safe resource management
        std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(command.c_str(), "r"), pclose);
        if (!pipe) {
            throw std::runtime_error("popen() failed for command: " + command);
        }

        // 3. Read the output
        while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
            result += buffer.data();
        }

        return result;
    });
}

/// @brief Executes a shell command and captures its output.
/// @param command The full command to execute (e.g., "i2cdump -b 1 0x28").
/// @return A string containing the standard output of the command.
/// @throws std::runtime_error if the command cannot be executed.
std::string execute_command(const std::string& command) {
    std::string result;
    std::array<char, 256> buffer;

    // Manage popen with a unique_ptr for safe resource management, ensuring pclose is called.
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(command.c_str(), "r"), pclose);
    if (!pipe) {
        throw std::runtime_error("popen() failed for command: " + command);
    }

    // Read the output from the pipe until the end.
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }

    return result;
}


char* binaryToHex(uint8_t* binaryData, size_t dataLength, char* hexString, size_t bufferSize) 
{
    if (bufferSize < (dataLength * 2 + 1)) {
        return nullptr;
    }

    const char hexChars[] = "0123456789abcdef";
    char* p = hexString;

    for (size_t i = 0; i < dataLength; ++i) {
        uint8_t byte = binaryData[i];
        *p++ = hexChars[byte >> 4];
        *p++ = hexChars[byte & 0x0F];
    }

    *p = '\0';  

    return hexString;
}

int hexCharToValue(char c)
{
    if (c >= '0' && c <= '9') 
	{
        return c - '0';
    }  
    if (c >= 'a' && c <= 'f') 
	{
        return c - 'a' + 10;
    }  
    if (c >= 'A' && c <= 'F') 
	{
        return c - 'A' + 10;
    } 

    return -1;
}

int hexToBinary(char* hexStringIn, uint8_t* binaryData, size_t bufferSize) 
{
    // remove spaces from hexString
    char hexString[1024];
    char* p = hexString;
    char* q = hexStringIn;
    
    //memcpy(hexString, hexStringIn, hexLen);

    while (*q) {
        if (*q != ' ') {
            *p++ = *q;
        }
        q++;
    }
    *p = '\0';

    size_t hexLen = strlen(hexString);
    if (hexLen % 2 != 0) 
	{
        return -1;
    }

    size_t dataLength = hexLen / 2;
    if (bufferSize < dataLength) 
	{
        return -1;
    }

    for (size_t i = 0; i < dataLength; ++i) 
	{
        int high = hexCharToValue(hexString[i * 2]);
        int low = hexCharToValue(hexString[i * 2 + 1]);

        if (high == -1 || low == -1) {
            return -1;
        }
        binaryData[i] = (static_cast<uint8_t>(high) << 4) | static_cast<uint8_t>(low);
    }
    
    return dataLength;
}

/*

static void *tx_pthread(void *argv)
{
	int32_t ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	int32_t loop_cnt = 0;
	uint8_t data[SMP_LEN] = {0u};	// tx buffer
	char str[SMP_LEN] = {0u};		// str buffer
	uint8_t dataLen = 0;
	if (pth_arg == NULL) 
	{
		return NULL;
	}

	while (pth_arg->Is_Enable) 
	{
		loop_cnt++;
		// convert to uint8_t[]
		dataLen = hexToBinary(pth_arg->data, data, sizeof(data));
		ret = hb_ipcfhal_send(data, dataLen, &pth_arg->ch);
		if (ret != dataLen) 	// return data len
		{
			printf("[stil-ipc-sample] Ins[%u]Ch[%u] Send failed: %d\n", pth_arg->ch.instance, pth_arg->ch.id, ret);
			pth_arg->result = false;
		}
		else
		{
			printf("[stil-ipc-sample] Ins[%u]Ch[%u] Data sent (cnt: %d): %s, length: %d\n", pth_arg->ch.instance, pth_arg->ch.id, loop_cnt, binaryToHex(data, ret, str, sizeof(str)), ret);		
		}
		
		if(loop_cnt >= loop_send)
		{
			pth_arg->Is_Enable = false;	// only send once!
		}
		
		usleep(pth_arg->sleep_time);
	}
	
	return NULL;
}

static void *rx_pthread(void *argv)
{
	int32_t ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint8_t data[SMP_LEN] = {0u};	// rx buffer
	int32_t timeout = SMP_TIMEOUT_VAL;
	uint32_t rx_cnt = 0u;

	char str[SMP_LEN] = {0u};	// str buffer

	if (pth_arg == NULL) 
	{
		return NULL;
	}

	while (pth_arg->Is_Enable) 
	{
		
		//memset(data, 0u, pth_arg->data_len);
		ret = hb_ipcfhal_recv(data, pth_arg->data_len, timeout, &pth_arg->ch);	
		if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0)	// error
		{
			printf("[stil-ipc-sample] Ins[%u]Ch[%u] Receive failed: %d\n", pth_arg->ch.instance, pth_arg->ch.id, ret);
			pth_arg->Is_Enable = false;
			pth_arg->result = false;
			break;
		}
		else if (ret > 0)	// receive
		{
			rx_cnt++;
			printf("[stil-ipc-sample] Ins[%u]Ch[%u] Data received (cnt: %d): %s, length: %d\n", pth_arg->ch.instance, pth_arg->ch.id, rx_cnt, binaryToHex(data, ret, str, sizeof(str)), ret);
		} 
		else if (ret == -IPCF_HAL_E_TIMEOUT || ret == 0) 	// timeout
		{
			// do nothing
			printf("[stil-ipc-sample] Ins[%u]Ch[%u] Receive timeout occurred!\n", pth_arg->ch.instance, pth_arg->ch.id);
		}

		usleep(SMP_USLEEP_1MS);
	}

	return NULL;
}

// usage
static void print_usage(void)
{
	pr_raw("Usage: %s [-S/-R/-d/-T/-h]\n", "stil-ipc-sample");
	pr_raw("  -S 	send hex data (default: \"5354494c\")\n");
	pr_raw("  -d 	hex data to send (-d 001122ff)\n");
	pr_raw("  -l 	number of data transmissions (default: 1)\n");
	pr_raw("  -R 	start receiving data\n");
	pr_raw("  -T 	timeout for receiving data [s] (default: 60s)\n");
	pr_raw("  -h 	this help\n");
}
*/

#pragma pack(push, 1)
struct gpio_read_clust_t{
    uint16_t chn;
};

struct gpio_write_clust_t{
    uint16_t chn;
    uint8_t value;  // 0x00 or 0x01
};


struct i2c_read_clust_t{
    uint16_t addr;
    uint32_t dataLen;
};

struct i2c_write_clust_t{
    uint16_t addr;
    uint32_t dataLen;
    uint8_t data[1];
};
#pragma pack(pop)

bool gpio_read_clust(uint32_t numOfClust, gpio_read_clust_t* gpio_clust, std::vector<uint8_t>* data){
    uint32_t gpioVal = 0;
    pr_info("GPIO read clusters:\n");
    for(uint32_t i = 0; i < numOfClust; i++)
    { 
        // if(0 > camera_gpio_set_dir((uint32_t)(gpio_clust+i)->chn, CAMERA_GPIO_IN)){ // set direction
        //    pr_info("GPIO set dir failed at gpio %d!\n", (gpio_clust+i)->chn);
        //     return false;
        // }
        if(0 > camera_gpio_get_value((uint32_t)(gpio_clust+i)->chn, &gpioVal)){ // get value
            pr_info("GPIO get value failed at gpio %d!\n", (gpio_clust+i)->chn);
            return false;
        }
        else{
            data->push_back((uint8_t)gpioVal);
            pr_info("gpio %d = 0x%01X\n", (gpio_clust+i)->chn, gpioVal);
        }
    }
    pr_info("GPIO read clusters done!\n");
    return true;
}

bool gpio_write_clust(uint32_t numOfClust, gpio_write_clust_t* gpio_clust){

    pr_info("GPIO write clusters:\n");
    for(uint32_t i = 0; i < numOfClust; i++)
    {
        if(0 > camera_gpio_set_dir((uint32_t)(gpio_clust+i)->chn, CAMERA_GPIO_OUT)){    // set direction 
            pr_info("GPIO set dir failed at gpio %d!\n", (gpio_clust+i)->chn);
            return false;
        }
        if(0 > camera_gpio_set_value((uint32_t)(gpio_clust+i)->chn, (uint32_t)(gpio_clust+i)->value)){ // set value
            pr_info("GPIO set value failed at gpio %d! (value = %01X)\n", (gpio_clust+i)->chn, (gpio_clust+i)->value);
            return false;
        }
        else{
            pr_info("gpio %d -> 0x%01X\n", (gpio_clust+i)->chn, (gpio_clust+i)->value);
        }
    }
    pr_info("GPIO write clusters done!\n");
    return true;
}


// read data clusters
bool i2c_read_clust(uint32_t bus, uint8_t devAddr, uint32_t numOfClust, uint8_t* clustPtr, std::vector<uint8_t>* data){
    int32_t regVal = 0;
    i2c_read_clust_t* p = (i2c_read_clust_t*)clustPtr;

    pr_info("I2C read clusters on bus %d, dev 0x%01X:\n", bus, devAddr);
    for(uint32_t i = 0; i < numOfClust; i++){
        for(uint32_t j = 0; j < (p+i)->dataLen; j++){
            regVal = camera_i2c_read_reg16_data8(bus, devAddr, ((p+i)->addr)+j);
            if(0 > regVal){
                pr_info("I2C read clusters failed at addr 0x%02X!\n", ((p+i)->addr)+j);
                return false;
            }
            else{
                data->push_back((uint8_t)regVal);
                pr_info("addr 0x%02X = 0x%01X\n", ((p+i)->addr)+j, regVal);
            }
        }
    }
    pr_info("I2C read clusters done!\n");
    return true;
}

// write data clusters
bool i2c_write_clust(uint32_t bus, uint8_t devAddr, uint32_t numOfClust, uint8_t* clustPtr){
    
    uint8_t* p = clustPtr;
    i2c_write_clust_t* q = (i2c_write_clust_t*)p;    // 1th cluster
    
    pr_info("I2C write clusters on bus %d, dev 0x%01X:\n", bus, devAddr);
    for(uint32_t i = 0; i < numOfClust; i++){
        for(uint32_t j = 0; j < (q+i)->dataLen; j++){
            //pr_info("data: %01X", *((q+i)->data+j));
            if(0 != camera_i2c_write_reg16_data8(bus, devAddr, ((q+i)->addr)+j, *((q+i)->data+j))){
                pr_info("I2C write clusters failed at addr 0x%02X!\n", (q+i)->addr);
                return false;
            }
            else{
                pr_info("addr 0x%02X -> 0x%01X\n", ((q+i)->addr)+j, *((q+i)->data+j));
            }
        }
        // inc ptrs
        p = (uint8_t*)q + (q+i)->dataLen - 1; 
        q = (i2c_write_clust_t*)p;
    }
    pr_info("I2C write clusters done!\n");
    return true;
}

void gpioTestCode(uint8_t* dataIn, uint32_t dataInLen, uint8_t* dataOut, uint32_t* dataOutLen)
{
    // parse input: rw(1) + numOfClust(1) + numOfClust * (gpioChn(2) + value(1))
    // e.g. write: 01 02 0800 01 0900 00
    uint8_t rw = *((uint8_t*)dataIn);               // byte1
    uint8_t numOfClusts = *((uint8_t*)dataIn+1);    // byte2

    std::vector<uint8_t> data;  // buffer for read data in order

    // init
    //camera_gpio_init();

    delay(1);

    if(rw == 0x00){ // read  
        gpio_read_clust_t* clustPtr = (gpio_read_clust_t*)(dataIn+2);   // byte3
        if(!gpio_read_clust((uint32_t)numOfClusts, clustPtr, &data)){
            // error
        }
    }
    else if(rw == 0x01){ // write
        
        gpio_write_clust_t* clustPtr = (gpio_write_clust_t*)(dataIn+2);   // byte3
        if(!gpio_write_clust((uint32_t)numOfClusts, clustPtr)){
            // error
        }
    }
    
    memcpy(dataOut, data.data(), data.size());
    *dataOutLen = (uint32_t)data.size();
    
    // uninit
    //camera_gpio_deinit();

}

void i2cTestCode(uint8_t* dataIn, uint32_t dataInLen, uint8_t* dataOut, uint32_t* dataOutLen)
{
    // parse input: bus(1) + devAddr(1) + rw(1) + numOfClusts(1) + numOfClust * (regAddr(2) + dataLen(4))
    // e.g. 01 28 00 02 0000 08000000 0100 04000000
    uint8_t bus = *((uint8_t*)dataIn);              // byte1
    uint8_t devAddr = *((uint8_t*)dataIn+1);        // byte2
    uint8_t rw = *((uint8_t*)dataIn+2);             // byte3: r=00, w=01
    uint8_t numOfClusts = *((uint8_t*)dataIn+3);    // byte4
    uint8_t* clustPtr = (dataIn+4);                 // from byte5
    std::vector<uint8_t> data;  // buffer for read data in order

    // init
    camera_i2c_init(bus);

    delay(1);

    if(rw == 0x00){ // read  
        if(!i2c_read_clust((uint32_t)bus, devAddr, numOfClusts, clustPtr, &data)){
            // error
        }
    }
    else if(rw == 0x01){ // write
        if(!i2c_write_clust((uint32_t)bus, devAddr, numOfClusts, clustPtr)){
            // error
        }
    }
    
    memcpy(dataOut, data.data(), data.size());
    *dataOutLen = (uint32_t)data.size();
    
    // uninit
    camera_i2c_deinit(bus);

}

// test buffers
uint8_t* request;
uint32_t requestLen = 0;
uint8_t requestBuf[1024] = {0};

uint8_t* response = NULL;
uint32_t responseLen = 1024;
uint8_t responseBuf[1024] = {0};

// parse options
static void parse_opts(int32_t argc, char *argv[])
{  
	int32_t cmd_ret;
	const char short_options[] =
		"r:"
        "g:"
        "i:";
    
    uint8_t dataIn[1024];
    memset(dataIn, 0, sizeof(dataIn));
    uint32_t dataInLen = 0;
    uint8_t dataOut[1024];
    memset(dataOut, 0, sizeof(dataOut));
    uint32_t dataOutLen = 0;
    char hexStr[2048];

	while (1) {
		cmd_ret = getopt_long(argc, argv, short_options, NULL, NULL);
		if (cmd_ret == -1)
			break;

		switch (cmd_ret) {
			case 'r':
                requestLen = hexToBinary(optarg, request, sizeof(requestBuf));
			    break;
            case 'g':
                dataInLen = hexToBinary(optarg, dataIn, sizeof(dataIn));
                if (dataInLen > 0) {
                    gpioTestCode(dataIn, dataInLen, dataOut, &dataOutLen);
                    pr_info("GPIO test executed. Output: %s (%d bytes)\n", binaryToHex(dataOut, dataOutLen, hexStr, sizeof(hexStr)), dataOutLen);
                    exit(0);
                }
                break;
            case 'i':
                dataInLen = hexToBinary(optarg, dataIn, sizeof(dataIn));
                if (dataInLen > 0) {
                    i2cTestCode(dataIn, dataInLen, dataOut, &dataOutLen);
                    pr_info("I2C test executed. Output: %s (%d bytes)\n", binaryToHex(dataOut, dataOutLen, hexStr, sizeof(hexStr)), dataOutLen);
                    exit(0);
                }
                break;
		    default:
                exit(0);
                break;
		}
	}
}

volatile bool keep_running = true;

// Signal handler for graceful shutdown
void signal_handler(int signum) {
    std::cout << "interupt signal (" << signum << ") arrived. Continue..." << std::endl;
    keep_running = false;
}


std::string readFileIntoString(const std::string& filepath) {
    std::ifstream fileStream(filepath);

    if (!fileStream.is_open()) {
        std::cerr << "Hiba: Nem sikerült megnyitni a fájlt: " << filepath << std::endl;
        return "";
    }
    std::stringstream buffer;
    buffer << fileStream.rdbuf();
    fileStream.close();
    return buffer.str();
}

bool writeStringToFile(const std::string& filepath, const std::string& content, bool append = false) {
    
    std::ofstream outputFile;

    if (append) {
        outputFile.open(filepath, std::ios::out | std::ios::app);
    } else {
        outputFile.open(filepath, std::ios::out | std::ios::trunc); // std::ios::trunc a felülíráshoz
    }

    if (!outputFile.is_open()) {
        std::cerr << "Hiba: Nem sikerült megnyitni a fájlt írásra: " << filepath << std::endl;
        return false;
    }

    outputFile << content;

    if (outputFile.fail()) {
        std::cerr << "Hiba: Hiba történt a fájlba írás során: " << filepath << std::endl;
        outputFile.close(); 
        return false;
    }

    outputFile.close(); 
    return true;
}

// =============================================================================
// Main function
int main(int argc, char *argv[])
{
    char hexStr[2048] = {0};
    // Signal handlers registration
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    pr_info("stil_main_service started.\n");

    std::string req = readFileIntoString("/asw/stil_req");
    std::string res;
    if(req == "dzsa")
        res = "fassza\n";
    else
        res = "nem fassza\n";

    writeStringToFile("/asw/stil_res",res);   


    
    // request = requestBuf + 4; // reserve first 4 bytes for length
    // parse_opts(argc, argv);

    // //set request length in the first 4 bytes of requestBuf
    // memcpy(requestBuf, &requestLen, sizeof(requestLen));

    // const char* req_buff = DEFAULT_SHM_REQ_BUFFER_NAME;
    // const char* res_buff = DEFAULT_SHM_RES_BUFFER_NAME;

    // SharedMemory shm_req(req_buff, DEFAULT_SHM_BUFFER_SIZE);
    // SharedMemory shm_res(res_buff, DEFAULT_SHM_BUFFER_SIZE);

    // // open shared memory
    // if (!shm_req.open()) {
    //     pr_info("unable to open shm_req!\n");
    //     return -1;
    // }

    // // write to shared memory
    // if (!shm_req.write(requestBuf, requestLen+4)) {
    //     pr_info("unable to write shm_req!\n");
    //     shm_req.close();
    //     return -1;
    // }
    
    // pr_info("data written to shm_req: %s (%d bytes)\n", binaryToHex(requestBuf, requestLen + 4, hexStr, sizeof(hexStr)), (int)requestLen + 4);
    // pr_info("request: %s (%d)\n", binaryToHex(request, requestLen, hexStr, sizeof(hexStr)), (int)requestLen);
    // // wait for stil_routine to process the request
    // pr_info("waiting for stil_routine to process the request...(press ctrl+c to continue)\n");
    // while (keep_running) 
    // {   
    //     sleep(1); // Small delay to prevent busy looping 
    // }

    // // open shared memory
    // if (!shm_res.open()) {
    //     pr_info("unable to open shm_res!\n"); 
    // }
    // else{  
    //     // Read data from shared memory 
    //     if (shm_res.read(responseBuf, responseLen)) {
    //         // get actual response length from the first 4 bytes of responseBuf
    //         responseLen = *(uint32_t*)responseBuf;
    //         response = responseBuf + 4;
    //         pr_info("read data from shm_res successfully: %s (%d bytes))\n", binaryToHex(responseBuf, responseLen + 4, hexStr, sizeof(hexStr)), (int)responseLen + 4);
    //         pr_info("response: %s (%d)\n", binaryToHex(response, responseLen, hexStr, sizeof(hexStr)), (int)responseLen);
            
    //     } else {
    //         pr_info("failed to read date from shm_res!\n"); 
    //     }
    // }
    
    // // Close and unlink shared memorys
    // shm_req.close();
    // shm_res.close();
    
    return 0;
}