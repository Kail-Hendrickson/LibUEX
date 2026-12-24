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

PVOID CopyMemory(PVOID restrict OUT pDest, PVOID restrict IN pSrc, SIZE_T szLen) {
	PUCHAR d = pDest;
	PUCHAR s = pSrc;

#   ifdef __GNUC__

	typedef DWORD __attribute__((__may_alias__)) u32;
	DWORD w, x;

	for (; (UNSIGNED_POINTER)s % 4 && szLen; szLen--) *d++ = *s++;

	if ((UNSIGNED_POINTER)d % 4 == 0) {
		for (; szLen>=16; s+=16, d+=16, szLen-=16) {
			*(u32*)(d+0) = *(u32*)(s+0);
			*(u32*)(d+4) = *(u32*)(s+4);
			*(u32*)(d+8) = *(u32*)(s+8);
			*(u32*)(d+12) = *(u32*)(s+12);
		}
		if (szLen&8) {
			*(u32*)(d+0) = *(u32*)(s+0);
			*(u32*)(d+4) = *(u32*)(s+4);
			d += 8; s += 8;
		}
		if (szLen&4) {
			*(u32*)(d+0) = *(u32*)(s+0);
			d += 4; s += 4;
		}
		if (szLen&2) {
			*d++ = *s++; *d++ = *s++;
		}
		if (szLen&1) {
			*d = *s;
		}
		return pDest;
	}

	if (szLen >= 32) switch ((UNSIGNED_POINTER)d % 4) {
	case 1:
		w = *(u32*)s;
		*d++ = *s++;
		*d++ = *s++;
		*d++ = *s++;
		szLen -= 3;
		for (; szLen>=17; s+=16, d+=16, szLen-=16) {
			x = *(u32*)(s+1);
			*(u32*)(d+0) = (w >> 24) | (x << 8);
			w = *(u32*)(s+5);
			*(u32*)(d+4) = (x >> 24) | (w << 8);
			x = *(u32*)(s+9);
			*(u32*)(d+8) = (w >> 24) | (x << 8);
			w = *(u32*)(s+13);
			*(u32*)(d+12) = (x >> 24) | (w << 8);
		}
		break;
	case 2:
		w = *(u32*)s;
		*d++ = *s++;
		*d++ = *s++;
		szLen -= 2;
		for (; szLen>=18; s+=16, d+=16, szLen-=16) {
			x = *(u32*)(s+2);
			*(u32*)(d+0) = (w >> 16) | (x << 16);
			w = *(u32*)(s+6);
			*(u32*)(d+4) = (x >> 16) | (w << 16);
			x = *(u32*)(s+10);
			*(u32*)(d+8) = (w >> 16) | (x << 16);
			w = *(u32*)(s+14);
			*(u32*)(d+12) = (x >> 16) | (w << 16);
		}
		break;
	case 3:
		w = *(u32*)s;
		*d++ = *s++;
		szLen -= 1;
		for (; szLen>=19; s+=16, d+=16, szLen-=16) {
			x = *(u32*)(s+3);
			*(u32*)(d+0) = (w >> 8) | (x << 24);
			w = *(u32*)(s+7);
			*(u32*)(d+4) = (x >> 8) | (w << 24);
			x = *(u32*)(s+11);
			*(u32*)(d+8) = (w >> 8) | (x << 24);
			w = *(u32*)(s+15);
			*(u32*)(d+12) = (x >> 8) | (w << 24);
		}
		break;
	}
	if (szLen&16) {
		*d++ = *s++; *d++ = *s++; *d++ = *s++; *d++ = *s++;
		*d++ = *s++; *d++ = *s++; *d++ = *s++; *d++ = *s++;
		*d++ = *s++; *d++ = *s++; *d++ = *s++; *d++ = *s++;
		*d++ = *s++; *d++ = *s++; *d++ = *s++; *d++ = *s++;
	}
	if (szLen&8) {
		*d++ = *s++; *d++ = *s++; *d++ = *s++; *d++ = *s++;
		*d++ = *s++; *d++ = *s++; *d++ = *s++; *d++ = *s++;
	}
	if (szLen&4) {
		*d++ = *s++; *d++ = *s++; *d++ = *s++; *d++ = *s++;
	}
	if (szLen&2) {
		*d++ = *s++; *d++ = *s++;
	}
	if (szLen&1) {
		*d = *s;
	}
	return pDest;
#   endif

	for (; szLen; szLen--) *d++ = *s++;
	return pDest;
}

PVOID MoveMemory(PVOID OUT pDest, PVOID IN pSrc, SIZE_T szLen) {
	PCHAR d = pDest;
	PCHAR s = pSrc;

	if (d==s) return d;
	if ((UNSIGNED_POINTER)s-(UNSIGNED_POINTER)d-szLen <= -2*szLen) return CopyMemory(d, s, szLen);

	if (d<s) {
#       ifdef __GNUC__
		if ((UNSIGNED_POINTER)s % WS == (UNSIGNED_POINTER)d % WS) {
			while ((UNSIGNED_POINTER)d % WS) {
				if (!szLen--) return pDest;
				*d++ = *s++;
			}
			for (; szLen>=WS; szLen-=WS, d+=WS, s+=WS) *(WT*)d = *(WT*)s;
		}
#       endif
		for (; szLen; szLen--) *d++ = *s++;
	} else {
#       ifdef __GNUC__
		if ((UNSIGNED_POINTER)s % WS == (UNSIGNED_POINTER)d % WS) {
			while ((UNSIGNED_POINTER)(d+szLen) % WS) {
				if (!szLen--) return pDest;
				d[szLen] = s[szLen];
			}
			while (szLen>=WS) szLen-=WS, *(WT*)(d+szLen) = *(WT*)(s+szLen);
		}
#       endif
		while (szLen) szLen--, d[szLen] = s[szLen];
	}

	return pDest;
}

INT CompareMemory(PKVOID p1, PKVOID p2, SIZE_T szLen) {
    PKUCHAR a = (PKUCHAR)p1;
    PKUCHAR b = (PKUCHAR)p2;

    while (szLen--) {
        if (*a != *b) return (INT)*a - (INT)*b;
        a++;
        b++;
    }
    return 0;
}