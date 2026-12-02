#pragma once
#include <dej/numbers.h>

/* errno */
typedef enum {
    RES_OK             = 0,  /* No error / Success */
    EPERM           = 1,  /* Operation not permitted */
    ENOENT          = 2,  /* No such file or directory */
    ESRCH           = 3,  /* No such process */
    EINTR           = 4,  /* Interrupted system call */
    EIO             = 5,  /* Input/output error */
    ENXIO           = 6,  /* Device not configured or failed */
    E2BIG           = 7,  /* Argument list too long */
    ENOEXEC         = 8,  /* Exec format error */
    EBADF           = 9,  /* Bad file descriptor */
    ECHILD          = 10, /* No child processes */
    EDEADLK         = 11, /* Resource deadlock avoided */
                          /* 11 was EAGAIN */
    ENOMEM          = 12, /* Cannot allocate memory */
    EACCES          = 13, /* Permission denied */
    EFAULT          = 14, /* Bad address */
    EBUSY           = 16, /* Device busy */
    EEXIST          = 17, /* File exists */
    EXDEV           = 18, /* Cross-device link */
    ENODEV          = 19, /* Operation not supported by device */
    ENOTDIR         = 20, /* Not a directory */
    EISDIR          = 21, /* Is a directory */
    EINVAL          = 22, /* Invalid argument */
    ENFILE          = 23, /* Too many open files in system */
    EMFILE          = 24, /* Too many open files */
    ENOTTY          = 25, /* Inappropriate ioctl for device */
    ETXTBSY         = 26, /* Text file busy */
    EFBIG           = 27, /* File too large */
    ENOSPC          = 28, /* No space left on device */
    ESPIPE          = 29, /* Illegal seek */
    EROFS           = 30, /* Read-only file system */

    /* 33, removed (math stuff) */
    ENY             = 34, /* prob didnt finish because not coded */

    /* non-blocking and interrupt i/o */
    EAGAIN          = 35, /* Resource temporarily unavailable */
    EWOULDBLOCK     = EAGAIN, /* Operation would block */
    EINPROGRESS     = 36, /* Operation now in progress */
    EALREADY        = 37, /* Operation already in progress */
    ETIMEDOUT       = 60, /* Operation timed out */
    ECONNREFUSED    = 61, /* Connection refused */
    ELOOP           = 62, /* Too many levels of symbolic links */
    ENAMETOOLONG    = 63, /* File name too long */
    EHOSTUNREACH    = 65, /* No route to host */
    ENOTEMPTY       = 66, /* Directory not empty */
    ENOLCK          = 77, /* No locks available */
    ENOSYS          = 78, /* Function not implemented */
    EILSEQ          = 84, /* Illegal byte sequence */
    EOVERFLOW       = 87, /* Value too large to be stored in data type */
    ECANCELED       = 88, /* Operation canceled */
    EIDRM           = 89, /* Identifier removed */
    ENOMSG          = 90, /* No message of desired type */
    ENOTSUP         = 91, /* Not supported */
    EBADMSG         = 92, /* Bad message */
    ENOTRECOVERABLE = 93, /* State not recoverable */
    EOWNERDEAD      = 94, /* Previous owner died */
    EPROTO          = 95  /* Protocol error */
} errno_t;
