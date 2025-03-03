#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <termios.h>

#define BUFFER_SIZE 256  // Define a buffer size for reading data
#define TCIOFLUSH   0x0002

// Open the serial port and return the file descriptor
int open_serial_port(const char *port, int mode) {
    int serial_port = open(port, mode);
    if (serial_port < 0) {
        fprintf(stderr, "can not open %s: %s\n", port, strerror(errno));
    }
    return serial_port;
}

// Close the serial port
void close_serial_port(int serial_port) {
    close(serial_port);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <serial_port> [-r] [-l] [data_to_send]\n", argv[0]);
        return 1;
    }

    const char *port = argv[1];
    int serial_port;
    const char *data;
    char loop_data[] = "This is a loopback test.";  // Data to send
    char receive_data[BUFFER_SIZE];
    ssize_t num_written, num_read;
    int read_mode = 0;  // Default is write mode
    int loop_mode = 0;  // Default is not in loopback test mode

    // Check if the -r argument is present for read mode
    if (argc > 2 && strcmp(argv[2], "-r") == 0) {
        read_mode = 1;
    } else if (argc > 2 && strcmp(argv[2], "-l") == 0) {  // Loopback test -l
        loop_mode = 1;
    }

    // Read mode
    if (read_mode) {
        serial_port = open_serial_port(port, O_RDONLY);  // Open serial port in read-only mode
        if (serial_port < 0) {
            return 1;
        }

        // Read data from the serial port
        char buffer[BUFFER_SIZE];
        num_read = read(serial_port, buffer, sizeof(buffer) - 1);  // Read data
        if (num_read < 0) {
            fprintf(stderr, "error:%s occurred when reading %s \n", strerror(errno), port);
            close_serial_port(serial_port);
            return 1;
        }
		if (num_read > 0 && (buffer[num_read - 1] == '\n' || buffer[num_read - 1] == '\r')) {
            buffer[num_read - 1] = '\0';
            num_read--;
        }
		
        printf("Read %zd bytes from %s: %s\n", num_read, port, buffer);

        close_serial_port(serial_port);
    } 
    // Loopback test mode
    else if (loop_mode) {
        serial_port = open_serial_port(port, O_RDWR);  // Open the serial port in read-write mode
        if (serial_port < 0) {
            return 1;
        }

        // Clear input and output buffers to avoid residual data interference
        tcflush(serial_port, TCIOFLUSH);

        // Send loopback test data
        num_written = write(serial_port, loop_data, strlen(loop_data));
        if (num_written < 0) {
            fprintf(stderr, "Error writing to %s: %s\n", port, strerror(errno));
            close_serial_port(serial_port);
            return 1;
        }

        // Add a newline character (depending on test requirements)
        if (write(serial_port, "\n", 1) < 0) {
            fprintf(stderr, "Error writing newline to %s: %s\n", port, strerror(errno));
            close_serial_port(serial_port);
            return 1;
        }

        printf("Written %zd bytes to %s: %s\n", num_written, port, loop_data);

        // Delay to ensure data transmission stability (adjust delay based on baud rate)
        delay(5);  // Delay of 5 milliseconds in QNX

        // Receive loopback data
        num_read = read(serial_port, receive_data, sizeof(receive_data) - 1);
        if (num_read < 0) {
            fprintf(stderr, "Error reading from %s: %s\n", port, strerror(errno));
            close_serial_port(serial_port);
            return 1;
        }

        // Ensure proper string termination for received data
        receive_data[num_read] = '\0';

        // Remove extra newline character (if present)
        if (num_read > 0 && (receive_data[num_read - 1] == '\n' || receive_data[num_read - 1] == '\r')) {
            receive_data[num_read - 1] = '\0';
            num_read--;
        }

        // Output received data
        printf("Read %zd bytes from %s: %s\n", num_read, port, receive_data);

        // Data integrity check: length validation
        if (num_read != strlen(loop_data)) {
            fprintf(stderr, "Mismatch in data length! Sent: %zd, Received: %zd\n", strlen(loop_data), num_read);
        }

        // Data integrity check: content validation
        if (strcmp(loop_data, receive_data) == 0) {
            printf("Loopback test successful! The sent and received data match.\n");
        } else {
            printf("Loopback test failed! Sent: %s, Received: %s\n", loop_data, receive_data);
        }

        close_serial_port(serial_port);
    }

    // Write mode
    else {
        // If no -r or -l argument, perform a write operation
        data = (argc < 3) ? "this is a test data " : argv[2];

        serial_port = open_serial_port(port, O_WRONLY);  // Open serial port in write-only mode
        if (serial_port < 0) {
            return 1;
        }

        // Write data to the serial port
        num_written = write(serial_port, data, strlen(data));
        
        if (num_written < 0) {
            fprintf(stderr, "Error writing to %s: %s\n", port, strerror(errno));
            close_serial_port(serial_port);
            return 1;
        } else {
            write(serial_port, "\n", 1);
        }

        printf("Written %zd bytes to %s\n", num_written, port);

        close_serial_port(serial_port);
    }

    return 0;
}
