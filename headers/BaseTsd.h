#pragma once

// basic data types
// 8 bit integers
typedef signed int   [[gnu::mode(QI)]] INT8;
typedef unsigned int [[gnu::mode(QI)]] UINT8;
typedef unsigned int [[gnu::mode(QI)]] HWORD;
typedef unsigned int [[gnu::mode(QI)]] BYTE;
// 16 bit integers
typedef signed int   [[gnu::mode(HI)]] INT16;
typedef unsigned int [[gnu::mode(HI)]] UINT16;
typedef unsigned int [[gnu::mode(HI)]] WORD;
//32 bit integers
typedef signed int   [[gnu::mode(SI)]] INT;
typedef signed int   [[gnu::mode(SI)]] INT32;
typedef unsigned int [[gnu::mode(SI)]] UINT;
typedef unsigned int [[gnu::mode(SI)]] UINT32;
typedef unsigned int [[gnu::mode(SI)]] DWORD;
// 64 bit integers
typedef signed int   [[gnu::mode(DI)]] INT64;
typedef unsigned int [[gnu::mode(DI)]] UINT64;
typedef unsigned int [[gnu::mode(DI)]] QWORD;
// floats
typedef float FLOAT;
typedef double DOUBLE;
// other
typedef signed int   [[gnu::mode(pointer)]] SIGNED_POINTER;
typedef unsigned int [[gnu::mode(pointer)]] UNSIGNED_POINTER;
typedef QWORD SIZE_T;
typedef char CHAR;
typedef unsigned char UCHAR;
typedef int [[gnu::mode(SI)]] BOOL;
typedef BYTE BOOLEAN;

// pointer types
// 8 bit integer pointers
typedef INT8 *PINT8;
typedef UINT8 *PUINT8;
typedef HWORD *PHWORD;
typedef BYTE *PBYTE;
// 16 bit integer pointers
typedef INT16 *PINT16;
typedef UINT16 *PUINT16;
typedef WORD *PWORD;
// 32 bit integer pointers
typedef INT *PINT;
typedef INT32 *PINT32;
typedef UINT *PUINT;
typedef UINT32 *PUINT32;
typedef DWORD *PDWORD;
// 64 bit integer pointers
typedef INT64 *PINT64;
typedef UINT64 *PUINT64;
typedef QWORD *PQWORD;
// float pointers
typedef FLOAT *PFLOAT;
typedef DOUBLE *PDOUBLE;
// other pointers
typedef SIZE_T *PSIZE_T;
typedef CHAR *PCHAR;
typedef UCHAR *PUCHAR;
typedef BOOL *PBOOL;
typedef BOOLEAN *PBOOLEAN;
typedef void *PVOID;


// constant pointer types
// 8 bit integer pointers
typedef const INT8 *PKINT8;
typedef const UINT8 *PKUINT8;
typedef const HWORD *PKHWORD;
typedef const BYTE *PKBYTE;
// 16 bit integer pointers
typedef const INT16 *PKINT16;
typedef const UINT16 *PKUINT16;
typedef const WORD *PKWORD;
// 32 bit integer pointers
typedef const INT *PKINT;
typedef const INT32 *PKINT32;
typedef const UINT *PKUINT;
typedef const UINT32 *PKUINT32;
typedef const DWORD *PKDWORD;
// 64 bit integer pointers
typedef const INT64 *PKINT64;
typedef const UINT64 *PKUINT64;
typedef const QWORD *PKQWORD;
// float pointers
typedef const FLOAT *PKFLOAT;
typedef const DOUBLE *PKDOUBLE;
// other pointers
typedef const SIZE_T *PKSIZE_T;
typedef const CHAR *PKCHAR;
typedef const UCHAR *PKUCHAR;
typedef const BOOL *PKBOOL;
typedef const BOOLEAN *PKBOOLEAN;
typedef const void *PKVOID;


typedef PVOID HANDLE;
typedef INT64 TIME_T;
typedef QWORD MODE_T;
typedef struct {
    TIME_T Seconds;
    UINT64 NanoSeconds;
} NTIME_T;
