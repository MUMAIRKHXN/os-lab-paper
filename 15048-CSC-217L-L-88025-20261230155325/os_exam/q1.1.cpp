touch receiver.cpp
cat << 'EOF' > receiver.cpp
#include <iostream>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cerrno>

int main() {
    const char* fifo = "msg_fifo";

    if (mkfifo(fifo, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        return 1;
    }

    std::cout << "Receiver waiting for sender..." << std::endl;

    int fd = open(fifo, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    char buffer[100];
    ssize_t n = read(fd, buffer, sizeof(buffer) - 1);
    if (n > 0) {
        buffer[n] = '\0';
        std::cout << "Received: " << buffer << std::endl;
    }

    close(fd);
    unlink(fifo);
    return 0;
}
EOF
