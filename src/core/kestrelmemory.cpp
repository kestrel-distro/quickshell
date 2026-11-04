#include "kestrelmemory.hpp"

#include <malloc.h>

void KestrelMemory::trim() {
#if defined(__GLIBC__)
	malloc_trim(0);
#endif
}
