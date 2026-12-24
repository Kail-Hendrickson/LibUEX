#include <LibUEX.h>
#include <Common.h>
#include <mimalloc.h>

#ifdef __GNUC__
typedef __attribute__((__may_alias__)) SIZE_T WT;
#define WS (sizeof(WT))
#endif

PVOID AllocateMemory(SIZE_T IN cnszBytes) {
    return mi_malloc(cnszBytes);
}

PVOID ZeroAllocateMemory(SIZE_T IN cnszBytes) {
    return mi_zalloc(cnszBytes);
}

PVOID ReallocateMemory(PVOID IN p, SIZE_T IN cnszBytes) {
    return mi_realloc(p, cnszBytes);
}

VOID ReleaseMemory(PVOID IN p) {
    mi_free(p);
    return;
}

PVOID SetMemory(OUT PVOID pDest, IN CHAR c, IN SIZE_T szLen) {
	PUCHAR s = pDest;
	SIZE_T k;

	/* Fill head and tail with minimal branching. Each
	 * conditional ensures that all the subsequently used
	 * offsets are well-defined and in the pDest region. */
	if (!szLen) return pDest;
	s[0] = c;
	s[szLen-1] = c;
	if (szLen <= 2) return pDest;
	s[1] = c;
	s[2] = c;
	s[szLen-2] = c;
	s[szLen-3] = c;
	if (szLen <= 6) return pDest;
	s[3] = c;
	s[szLen-4] = c;
	if (szLen <= 8) return pDest;

	/* Advance pointer to align it at a 4-byte boundary,
	 * and truncate n to a multiple of 4. The previous code
	 * already took care of any head/tail that get cut off
	 * by the alignment. */
	k = -(UNSIGNED_POINTER)s & 3;
	s += k;
	szLen -= k;
	szLen &= -4;

#   ifdef __GNUC__
	typedef DWORD  __attribute__((__may_alias__)) u32;
	typedef QWORD __attribute__((__may_alias__)) u64;

	u32 c32 = ((u32)-1)/255 * (UCHAR)c;

	/* In preparation to copy 32 bytes at a time, aligned on
	 * an 8-byte bounary, fill head/tail up to 28 bytes each.
	 * As in the initial byte-based head/tail fill, each
	 * conditional below ensures that the subsequent offsets
	 * are valid (e.g. !(n<=24) implies n>=28). */
	*(u32*)(s+0) = c32;
	*(u32*)(s+szLen-4) = c32;
	if (szLen <= 8) return pDest;
	*(u32*)(s+4) = c32;
	*(u32*)(s+8) = c32;
	*(u32*)(s+szLen-12) = c32;
	*(u32*)(s+szLen-8) = c32;
	if (szLen <= 24) return pDest;
	*(u32*)(s+12) = c32;
	*(u32*)(s+16) = c32;
	*(u32*)(s+20) = c32;
	*(u32*)(s+24) = c32;
	*(u32*)(s+szLen-28) = c32;
	*(u32*)(s+szLen-24) = c32;
	*(u32*)(s+szLen-20) = c32;
	*(u32*)(s+szLen-16) = c32;

	/* Align to a multiple of 8 so we can fill 64 bits at a time,
	 * and avoid writing the same bytes twice as much as is
	 * practical without introducing additional branching. */
	k = 24 + ((UNSIGNED_POINTER)s & 4);
	s += k;
	szLen -= k;

	/* If this loop is reached, 28 tail bytes have already been
	 * filled, so any remainder when n drops below 32 can be
	 * safely ignored. */
	u64 c64 = c32 | ((u64)c32 << 32);
	for (; szLen >= 32; szLen-=32, s+=32) {
		*(u64*)(s+0) = c64;
		*(u64*)(s+8) = c64;
		*(u64*)(s+16) = c64;
		*(u64*)(s+24) = c64;
	}
#   else
	/* Pure C fallback with no aliasing violations. */
	for (; szLen; szLen--, s++) *s = c;
#   endif

	return pDest;
}

PVOID ZeroMemory(PVOID IN p, SIZE_T szLen) {
    return SetMemory(p, 0, szLen);
}

