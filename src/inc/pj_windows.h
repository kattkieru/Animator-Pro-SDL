/* pj_windows.h - <windows.h> for files that also use stdtypes.h.
 *
 * windows.h typedefs BYTE, LONG, ULONG and FLOAT as unsigned char, long,
 * unsigned long and float; stdtypes.h has them as int8_t, int32_t, uint32_t
 * and double.  Include this instead of <windows.h>: it renames windows.h's
 * versions while it is read, so both sets can live in one file.  Inside
 * the Win32 API they are spelled WIN_BYTE and so on.
 *
 * NOGDI keeps out wingdi.h, whose Rectangle() collides with Animator's
 * Rectangle type.
 */
#ifndef PJ_WINDOWS_H
#define PJ_WINDOWS_H

#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef NOGDI
#define NOGDI
#endif

#define BYTE WIN_BYTE
#define LONG WIN_LONG
#define ULONG WIN_ULONG
#define FLOAT WIN_FLOAT
#include <windows.h>
#undef BYTE
#undef LONG
#undef ULONG
#undef FLOAT

#endif /* _WIN32 */

#endif /* PJ_WINDOWS_H */
