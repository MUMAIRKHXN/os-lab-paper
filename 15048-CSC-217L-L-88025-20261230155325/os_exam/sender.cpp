#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>

int main() {
    const char* fifo = "msg_fifo";
    const char* msg = "Hello OS";

    // Open FIFO in write-only mode
    int fd = open(fifo, O_WRONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    // Send the message
    write(fd, msg, strlen(msg));
    std::cout << "Sent: " << msg << std::endl;

    // Close descriptor
    close(fd);

    return 0;
}
