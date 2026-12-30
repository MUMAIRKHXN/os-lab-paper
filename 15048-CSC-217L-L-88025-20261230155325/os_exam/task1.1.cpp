cat << 'EOF' > receiver.cpp
#include <iostream>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cerrno>

int main() {
    const char* fifoPath = "msg_fifo";

    // Create named pipe (FIFO)
    if (mkfifo(fifoPath, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo failed");
        return 1;
    }

    std::cout << "Receiver started. Waiting for sender..." << std::endl;

    // Open FIFO in read-only mode
    int fd = open(fifoPath, O_RDONLY);
    if (fd == -1) {
        perror("open failed");
        return 1;
    }

    // Read message from FIFO
    char buffer[100];
    ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1);
    if (bytesRead > 0) {
        buffer[bytesRead] = '\0';
        std::cout << "Received: " << buffer << std::endl;
    }

    // Close descriptor and remove FIFO
    close(fd);
    unlink(fifoPath);

    return 0;
}
EOF
