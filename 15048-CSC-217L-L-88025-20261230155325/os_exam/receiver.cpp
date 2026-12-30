#include <iostream>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cerrno>

int main() {
    const char* fifo = "msg_fifo";

    // Create the named pipe (FIFO)
    if (mkfifo(fifo, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        return 1;
    }

    std::cout << "Receiver waiting for sender..." << std::endl;

    // Open FIFO in read-only mode
    int fd = open(fifo, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    // Read and display the message
    char buffer[100];
    ssize_t n = read(fd, buffer, sizeof(buffer) - 1);
    if (n > 0) {
        buffer[n] = '\0';
        std::cout << "Received: " << buffer << std::endl;
    }

    // Close descriptor and remove FIFO
    close(fd);
    unlink(fifo);

    return 0;
}
