#pragma once

#include <LibUEX.h>

#ifdef __cplusplus
extern "C" {
#endif

always_inline static inline INT64 __syscall0(INT64 n) {
	UINT64 ret;
	__asm__ __volatile__(
        "syscall"
        :"=a"(ret)
        :"a"(n)
        :"rcx", "r11", "memory"
    );
	return ret;
}

always_inline static inline INT64 __syscall1(INT64 n, INT64 a1) {
	UINT64 ret;
	__asm__ __volatile__(
        "syscall"
        :"=a"(ret)
        :"a"(n), "D"(a1)
        :"rcx", "r11", "memory"
    );
	return ret;
}

always_inline static inline INT64 __syscall2(INT64 n, INT64 a1, INT64 a2) {
	UINT64 ret;
	__asm__ __volatile__(
        "syscall"
        :"=a"(ret)
        :"a"(n), "D"(a1), "S"(a2)
        :"rcx", "r11", "memory"
    );
	return ret;
}

always_inline static inline INT64 __syscall3(INT64 n, INT64 a1, INT64 a2, INT64 a3) {
	UINT64 ret;
	__asm__ __volatile__(
        "syscall"
        :"=a"(ret)
        :"a"(n), "D"(a1), "S"(a2), "d"(a3)
        :"rcx", "r11", "memory"
    );
	return ret;
}

always_inline static inline INT64 __syscall4(INT64 n, INT64 a1, INT64 a2, INT64 a3, INT64 a4) {
	UINT64 ret;
	register INT64 r10 __asm__("r10") = a4;
	__asm__ __volatile__(
        "syscall"
        :"=a"(ret)
        :"a"(n), "D"(a1), "S"(a2), "d"(a3), "r"(r10)
        :"rcx", "r11", "memory"
    );
	return ret;
}

always_inline static inline INT64 __syscall5(INT64 n, INT64 a1, INT64 a2, INT64 a3, INT64 a4, INT64 a5) {
	UINT64 ret;
	register INT64 r10 __asm__("r10") = a4;
	register INT64 r8 __asm__("r8") = a5;
	__asm__ __volatile__(
        "syscall"
        :"=a"(ret)
        :"a"(n), "D"(a1), "S"(a2), "d"(a3), "r"(r10), "r"(r8)
        :"rcx", "r11", "memory"
    );
	return ret;
}

always_inline static inline INT64 __syscall6(INT64 n, INT64 a1, INT64 a2, INT64 a3, INT64 a4, INT64 a5, INT64 a6) {
	UINT64 ret;
	register INT64 r10 __asm__("r10") = a4;
	register INT64 r8 __asm__("r8") = a5;
	register INT64 r9 __asm__("r9") = a6;
	__asm__ __volatile__(
        "syscall"
        :"=a"(ret)
        :"a"(n), "D"(a1), "S"(a2), "d"(a3), "r"(r10), "r"(r8), "r"(r9)
        :"rcx", "r11", "memory"
    );
	return ret;
}

#ifdef __cplusplus
}
#endif