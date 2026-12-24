/*
 * Compatibility wrappers to avoid binding to GLIBC_2.43 single-precision
 * libm symbols (atan2f/sqrtf) so the plugin loads in older runtimes such as
 * Bitwig Studio's Flatpak sandbox (glibc 2.42).
 */

#include <math.h>

float __wrap_atan2f(float y, float x)
{
	return (float) atan2((double) y, (double) x);
}

float __wrap_sqrtf(float x)
{
	return (float) sqrt((double) x);
}
