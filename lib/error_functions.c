#include <stdarg.h>
#include "error_functions.h"
#include "utils.h"
#include "ename.c.inc"


#ifdef __GNUC__
__attribute__ ((__noreturn__))
#endif

static void terminate(Boolean useExit3)
{
    char *s;

    /*
    If the environment variable EF_DUMPCORE is defined and is not
    empty, dump core; otherwise call exit(3) or _exit(2).
    */

    s = getenv("EF_DUMPCORE");
    if (s != NULL && *s != '\0')
        abort();
    else if (useExit3)
        exit(EXIT_FAILURE);
    else
        _exit(EXIT_FAILURE);
}

static void outputError(Boolean useErr, int err, const char *format, va_list ap)
{
    char buf[500], userMsg[400], errText[100];

    vsnprintf(userMsg, sizeof(userMsg), format, ap);

    if (useErr)
        snprintf(errText, sizeof(errText), " [%s %s]", (err > 0 && err <= MAX_ENAME) ? ename[err] : "Unknown error", strerror(err));
    else
        snprintf(errText, sizeof(errText), ":");

    snprintf(buf, sizeof(buf), "ERROR%s %s\n", errText, userMsg);

    fflush(stdout);
    fputs(buf, stderr);
    fflush(stderr);
}

void errMsg(const char *format, ...)
{
    va_list argList;
    int savedErrno;

    savedErrno = errno;

    va_start(argList, format);
    outputError(TRUE, savedErrno, format, argList);
    va_end(argList);
}

void errExit(const char *format, ...)
{
    va_list argList;

    va_start(argList, format);
    outputError(TRUE, errno, format, argList);
    va_end(argList);

    terminate(TRUE);
}

void err_exit(const char *format, ...)
{
    va_list argList;

    va_start(argList, format);
    outputError(TRUE, errno, format, argList);
    va_end(argList);

    terminate(FALSE);
}

void errExitEN(int errnum, const char *format, ...)
{
    va_list argList;

    va_start(argList, format);
    outputError(TRUE, errnum, format, argList);
    va_end(argList);

    terminate(TRUE);
}

void fatal(const char *format, ...)
{
    va_list argList;

    va_start(argList, format);
    outputError(FALSE, 0, format, argList);
    va_end(argList);

    terminate(TRUE);
}

void usageErr(const char *format, ...)
{
    va_list argList;

    fflush(stdout);

    fprintf(stderr, "Usage: ");
    va_start(argList, format);
    vfprintf(stderr, format, argList);
    va_end(argList);

    fflush(stderr);
    exit(EXIT_FAILURE);
}

void cmdLineErr(const char *format, ...)
{
    va_list argList;
    fflush(stdout); /* Flush any pending stdout */

    fprintf(stderr, "Command-line usage error: ");
    va_start(argList, format);
    vfprintf(stderr, format, argList);
    va_end(argList);
    
    fflush(stderr);
    exit(EXIT_FAILURE); /* In case stderr is not line-buffered */
}