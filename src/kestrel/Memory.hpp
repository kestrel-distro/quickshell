#pragma once

/*
 * Kestrel memory side of the hint bridge, header-only.
 *
 * The scheduling hint tells scx_kestrel what a task is doing. This tells the
 * kernel that the shell's heap is cold, so an idle session stops occupying RAM
 * without giving up a feature: the pages go to zram and fault back on the next
 * touch.
 *
 * Reclaim has to happen in-process. process_madvise(2) across processes is
 * refused under yama's default scope 1, and a daemon doing it would need
 * CAP_SYS_NICE; the shell is also the only party that knows when it is idle.
 */

#include <cerrno>
#include <cstdio>
#include <cstring>

#include <dlfcn.h>
#include <malloc.h>
#include <sys/mman.h>

#ifndef MADV_PAGEOUT
#define MADV_PAGEOUT 21
#endif
#ifndef MADV_COLD
#define MADV_COLD 20
#endif

namespace KestrelMemory {

// Apply advice to the private anonymous part of every mapping. smaps is the
// only place that says which bytes are anonymous; advising a mixed mapping
// would hand the kernel file-backed pages, which must stay resident.
inline long adviseSelfAnon(int advice) {
	FILE* f = fopen("/proc/self/smaps", "re");
	if (f == nullptr) return -1;

	char          line[1024];
	unsigned long pendStart = 0, pendEnd = 0;
	bool          pending = false, isPrivate = false, skip = false;
	unsigned long long anonKb = 0;
	long               total = 0;

	auto flush = [&] {
		if (!pending || !isPrivate || anonKb == 0 || skip) return;
		const unsigned long len = pendEnd - pendStart;
		if (madvise(reinterpret_cast<void*>(pendStart), len, advice) == 0) total += static_cast<long>(len);
	};

	while (fgets(line, sizeof(line), f) != nullptr) {
		unsigned long s, e;
		char          perms[8], path[768];
		path[0] = '\0';

		if (sscanf(line, "%lx-%lx %7s %*s %*s %*s %767[^\n]", &s, &e, perms, path) >= 3) {
			flush();
			pendStart = s;
			pendEnd   = e;
			pending   = true;
			anonKb    = 0;
			isPrivate = perms[3] == 'p';
			skip      = strstr(path, "[vvar") != nullptr || strstr(path, "[vdso") != nullptr ||
			            strstr(path, "[stack]") != nullptr || strstr(path, "[vsyscall") != nullptr;
			continue;
		}
		if (strncmp(line, "Anonymous:", 10) == 0) {
			unsigned long long kb = 0;
			if (sscanf(line + 10, "%llu", &kb) == 1) anonKb = kb;
		}
	}
	flush();
	fclose(f);
	return total;
}

// Page out the caller's cold private anonymous mappings. Returns bytes.
inline long reclaimSelf() { return adviseSelfAnon(MADV_PAGEOUT); }

// Mark the caller's anonymous mappings as cheap to evict.
inline int coldSelf() { return adviseSelfAnon(MADV_COLD) >= 0 ? 0 : -1; }

// Return freed arena pages to the kernel. Quickshell links jemalloc, where
// glibc's malloc_trim does nothing: purge every arena through mallctl when it
// resolves, then trim the glibc heap as well for builds without jemalloc.
inline int trim() {
	int did = 0;

	if (auto* sym = dlsym(RTLD_DEFAULT, "mallctl"); sym != nullptr) {
		auto mallctlFn = reinterpret_cast<int (*)(const char*, void*, size_t*, void*, size_t)>(sym);
		mallctlFn("thread.tcache.flush", nullptr, nullptr, nullptr, 0);
		// MALLCTL_ARENAS_ALL: every arena, not just arena 0.
		if (mallctlFn("arena.4096.purge", nullptr, nullptr, nullptr, 0) == 0) did = 1;
	}

	if (malloc_trim(0) != 0) did = 1;
	return did;
}

} // namespace KestrelMemory
