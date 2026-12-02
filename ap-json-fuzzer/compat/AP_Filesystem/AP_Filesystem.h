/* Minimal AP_Filesystem interface used by AP_JSON::load_json(). */
#pragma once

#include <cstdlib>
#include <fcntl.h>
#include <stddef.h>
#include <sys/stat.h>
#include <sys/types.h>

namespace AP {

class Filesystem {
public:
    int stat(const char *path, struct stat *st) const;
    int open(const char *path, int flags) const;
    ssize_t read(int fd, void *buffer, size_t size) const;
    int close(int fd) const;
};

Filesystem &FS();

} // namespace AP
