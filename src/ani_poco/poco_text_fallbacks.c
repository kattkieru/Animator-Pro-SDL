/* poco_text_fallbacks.c - Poco's own errline and get_errtext, for small
 * test hosts that link the adapter without the rest of Animator.
 *
 * Elsewhere libpoco's weak fallbacks serve them.  The Microsoft linker has no
 * weak symbols: libpoco maps the names with /alternatename, which applies only
 * once the libraries have been searched, and the search finds Animator's
 * versions in pjhigh, which pull in its menus and the rest of the UI.  A host
 * that links this file has its own definitions, so no search happens.
 */
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

size_t po_fallback_get_errtext(int err, char* buf);

int errline(int err, char* fmt, ...)
{
	va_list arguments;

	if (fmt != NULL) {
		va_start(arguments, fmt);
		vfprintf(stderr, fmt, arguments);
		va_end(arguments);
		fputc('\n', stderr);
	}
	return err;
}

size_t get_errtext(int err, char* buf)
{
	return po_fallback_get_errtext(err, buf);
}
