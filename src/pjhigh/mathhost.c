#define REXLIB_INTERNALS
#include "mathhost.h"
#include <math.h>

#ifdef SLUFFED
double _f_o_rce_reference(double in)
/* needed to force at least one reference to the emulator and cause it to
 * initialize the library properly so the rex library will have it all */
{
	return (sin(in));
}
#endif /* SLUFFED */

/* The table points at these rather than at the C library's functions: with
 * the DLL runtime (MSVC /MD) those are imported, and the address of an
 * imported function is not a constant a static table can be built from. */
#define MATH1(f) \
	static double m_##f(double x) { return f(x); }
#define MATH2(f) \
	static double m_##f(double x, double y) { return f(x, y); }

MATH1(acos)
MATH1(asin)
MATH1(atan)
MATH1(ceil)
MATH1(cos)
MATH1(cosh)
MATH1(exp)
MATH1(fabs)
MATH1(floor)
MATH1(log)
MATH1(log10)
MATH1(sin)
MATH1(sinh)
MATH1(sqrt)
MATH1(tan)
MATH1(tanh)
MATH2(atan2)
MATH2(fmod)
MATH2(pow)
static double m_frexp(double value, int* exp) { return frexp(value, exp); }
static double m_ldexp(double x, int exp) { return ldexp(x, exp); }
static double m_modf(double value, double* iptr) { return modf(value, iptr); }

Mathhost_lib aa_mathlib = {
	/* header */
	{
		sizeof(Mathhost_lib),
		AA_MATHLIB,
		AA_MATHLIB_VERSION,
	},
	m_acos,
	m_asin,
	m_atan,
	m_atan2,
	m_ceil,
	m_cos,
	m_cosh,
	m_exp,
	m_fabs,
	m_floor,
	m_fmod,
	m_frexp,
	m_ldexp,
	m_log,
	m_log10,
	m_modf,
	m_pow,
	m_sin,
	m_sinh,
	m_sqrt,
	m_tan,
	m_tanh,
};

/* register protocall calls in watcom library */

#ifdef NOTYET /* __FPI__  floating point instructions (watcom emulator calls) */
__ACOS, __ASIN, __ATAN, __ATAN2, __COS, __COSH, __EXP, __FMOD, __LOG, __LOG10, __POW, __SIN, __SINH,
	__SQRT, __TAN, __TANH,
#endif /* not __FPI__ */
