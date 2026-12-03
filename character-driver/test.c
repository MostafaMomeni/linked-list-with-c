#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void)
{
    int fd;

    char message[] = "Hello from User Space!";

    char buffer[1024] = {0};

    ssize_t result;

    fd = open("/dev/mydevice", O_RDWR);

    if (fd < 0) {
        perror("open");
        return 1;
    }

    result = write(fd, message, strlen(message));

    if (result < 0) {
        perror("write");
        close(fd);
        return 1;
    }

    printf("Written: %zd bytes\n", result);

    result = read(fd, buffer, sizeof(buffer) - 1);

    if (result < 0) {
        perror("read");
        close(fd);
        return 1;
    }

    buffer[result] = '\0';

    printf("Read: %s\n", buffer);

    close(fd);

    return 0;
}