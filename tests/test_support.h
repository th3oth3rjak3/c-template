#ifndef TEST_SUPPORT_H
#define TEST_SUPPORT_H

/*
 * On MSVC Debug CRT test builds, this enables explicit leak checking.
 *
 * On other platforms, LeakSanitizer or other configured tooling handles
 * leak detection, so these functions are no-ops.
 */
#if defined(_MSC_VER) && !defined(__clang__) && defined(_DEBUG)

#ifndef _CRTDBG_MAP_ALLOC
#define _CRTDBG_MAP_ALLOC
#endif

#include <crtdbg.h>
#include <stdlib.h>

static inline void test_leak_check_begin(void) {
    int flags = _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG);

    flags |= _CRTDBG_ALLOC_MEM_DF;

    _CrtSetDbgFlag(flags);

    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDERR);
}

static inline int test_leak_check_finish(int test_status) {
    int leak_found = _CrtDumpMemoryLeaks();

    return (test_status != 0 || leak_found) ? 1 : 0;
}

#else

static inline void test_leak_check_begin(void) {
}

static inline int test_leak_check_finish(int test_status) {
    return test_status;
}

#endif

#endif
