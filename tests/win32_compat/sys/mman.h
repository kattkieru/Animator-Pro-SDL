/* sys/mman.h - anonymous mmap and mprotect over VirtualAlloc, for the
 * tests' guard pages on Windows.  See ../unistd.h. */
#ifndef TESTS_WIN32_SYS_MMAN_H
#define TESTS_WIN32_SYS_MMAN_H

#include <stddef.h>

/* From <windows.h>, which clashes with stdtypes.h. */
__declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size,
												   unsigned long type, unsigned long protect);
__declspec(dllimport) int __stdcall VirtualProtect(void* address, size_t size,
												   unsigned long protect, unsigned long* old);
__declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, unsigned long type);

#define PROT_NONE 0
#define PROT_READ 1
#define PROT_WRITE 2
#define MAP_PRIVATE 2
#define MAP_ANON 0x20
#define MAP_ANONYMOUS MAP_ANON
#define MAP_FAILED ((void*)-1)

static inline unsigned long mman_win32_protection(int prot)
{
	if (prot & PROT_WRITE) {
		return 0x04; /* PAGE_READWRITE */
	}
	if (prot & PROT_READ) {
		return 0x02; /* PAGE_READONLY */
	}
	return 0x01; /* PAGE_NOACCESS */
}

/* Anonymous mappings only: fd and offset are ignored. */
static inline void* mmap(void* address, size_t size, int prot, int flags, int fd, long offset)
{
	void* p;

	(void)flags;
	(void)fd;
	(void)offset;
	p = VirtualAlloc(address, size, 0x1000 | 0x2000 /* MEM_COMMIT | MEM_RESERVE */,
					 mman_win32_protection(prot));
	return p != NULL ? p : MAP_FAILED;
}

static inline int mprotect(void* address, size_t size, int prot)
{
	unsigned long old;

	return VirtualProtect(address, size, mman_win32_protection(prot), &old) ? 0 : -1;
}

/* The whole mapping goes: VirtualFree releases what VirtualAlloc reserved. */
static inline int munmap(void* address, size_t size)
{
	(void)size;
	return VirtualFree(address, 0, 0x8000 /* MEM_RELEASE */) ? 0 : -1;
}

#endif /* TESTS_WIN32_SYS_MMAN_H */
