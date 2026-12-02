/* Link-only filesystem implementation for AP_JSON::load_json(). */
#include <AP_Filesystem/AP_Filesystem.h>

namespace AP {

int Filesystem::stat(const char *, struct stat *) const
{
    return -1;
}

int Filesystem::open(const char *, int) const
{
    return -1;
}

ssize_t Filesystem::read(int, void *, size_t) const
{
    return -1;
}

int Filesystem::close(int) const
{
    return -1;
}

Filesystem &FS()
{
    static Filesystem filesystem;
    return filesystem;
}

} // namespace AP
