#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include "logger.h"

void loguj(const char *kto, const char *tekst)
{

    char linia[256];

    snprintf(linia, sizeof(linia), "[%s] PID %d: %s\n", kto, getpid(), tekst);

    if (write(1, linia, strlen(linia)) == -1)
    {
        perror("write ekran");
    }

    int fd = open("kuchnia.log", O_WRONLY | O_CREAT | O_APPEND, 0600);
    if (fd == -1)
    {

        perror("open kuchnia.log");

        return;
    }

    if (write(fd, linia, strlen(linia)) == -1)
    {
        perror("write kuchnia.log");
    }

    if (close(fd) == -1)
    {
        perror("close");
    }
}