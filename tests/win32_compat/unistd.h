/* unistd.h - the POSIX calls the tests use, for Windows.
 *
 * tests/CMakeLists.txt puts this directory on the include path on Windows
 * only.  Most of these exist in the C runtime under their POSIX names
 * (<io.h>, <direct.h>); the rest are small stand-ins.  It avoids <windows.h>,
 * whose type names collide with stdtypes.h.
 */
#ifndef TESTS_WIN32_UNISTD_H
#define TESTS_WIN32_UNISTD_H

#include <direct.h>
#include <errno.h>
#include <io.h>
#include <process.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

/* mkdir takes no mode on Windows */
#define mkdir(path, mode) _mkdir(path)
#define lstat stat

#ifndef S_ISDIR
#define S_ISDIR(m) (((m) & _S_IFMT) == _S_IFDIR)
#endif
#ifndef S_ISREG
#define S_ISREG(m) (((m) & _S_IFMT) == _S_IFREG)
#endif

#define _SC_PAGESIZE 30

/* Every Windows page is 4 KB, on x86-64 and arm64 alike. */
static inline long sysconf(int name)
{
	return name == _SC_PAGESIZE ? 4096 : -1;
}

static inline int setenv(const char* name, const char* value, int overwrite)
{
	if (!overwrite && getenv(name) != NULL) {
		return 0;
	}
	return _putenv_s(name, value) == 0 ? 0 : -1;
}

static inline int unsetenv(const char* name)
{
	return _putenv_s(name, "") == 0 ? 0 : -1;
}

/* Make a fresh directory from a name ending in XXXXXX. */
static inline char* mkdtemp(char* name)
{
	size_t size = strlen(name) + 1;

	if (_mktemp_s(name, size) != 0 || _mkdir(name) != 0) {
		return NULL;
	}
	return name;
}

/* Windows symbolic links need a privilege the tests cannot count on. */
static inline int symlink(const char* target, const char* link)
{
	(void)target;
	(void)link;
	errno = ENOSYS;
	return -1;
}

#endif /* TESTS_WIN32_UNISTD_H */
