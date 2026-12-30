#include <iostream>
#include <fcntl.h>
#include <unistd.h>

int main() {
    // 1. Open source.txt in read-only mode
    int srcFd = open("source.txt", O_RDONLY);
    if (srcFd == -1) {
        perror("Error opening source.txt");
        return 1;
    }

    // 2. Open/create backup.txt for writing and overwrite (O_TRUNC) old contents
    int dstFd = open("backup.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dstFd == -1) {
        perror("Error opening backup.txt");
        close(srcFd);
        return 1;
    }

    // 3. Read from source.txt into buffer and write exact bytes read to backup.txt
    char buffer[32];
    ssize_t bytesRead;
    while ((bytesRead = read(srcFd, buffer, sizeof(buffer))) > 0) {
        if (write(dstFd, buffer, bytesRead) != bytesRead) {
            perror("Error writing to backup.txt");
            close(srcFd);
            close(dstFd);
            return 1;
        }
    }

    // 4. Close both file descriptors
    close(srcFd);
    close(dstFd);

    std::cout << "File copied successfully." << std::endl;
    return 0;
}
