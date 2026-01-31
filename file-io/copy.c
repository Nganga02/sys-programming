#include <sys/stat.h>
#include <fcntl.h>

#include "utils.h"

#ifndef BUF_SIZE
#define BUF_SIZE 1024
#endif

int main(int argc, char **argv)
{
    int inputFd, outputFd, openFlags;
    mode_t filePerms;
    ssize_t numRead;
    char buf[BUF_SIZE];
    if(argc != 3 && strcmp(argv[1], "--help") == 0)
        usageErr("%S oldfile newfile\n", argv[0]);
    
    /*opening input and output file*/
    inputFd = open(argv[1], O_RDONLY);
    if(inputFd == -1)
       errExit("opening file %s", argv[1]);
    
    openFlags = O_CREAT | O_WRONLY | O_TRUNC; // for the output 
    filePerms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;

    outputFd = open(argv[2], openFlags, filePerms);
    if(outputFd == -1)
        errExit("opening file %s", argv[2]);

    fprintf(stdout, "this is the inpuT file descriptor %d\n", inputFd);
    
    while((numRead = read(inputFd, buf, BUF_SIZE)) > 0)
    {
        if(write(outputFd, buf, numRead) != numRead)
            fatal("couldn't write whole buffer");
        memset(buf, '\0', BUF_SIZE);
    }

    if(numRead == -1)
        errExit("read");
    
    if(close(inputFd) == -1)
        errExit("close input");
    if(close(outputFd) == -1)
        errExit("close output"); 
}
