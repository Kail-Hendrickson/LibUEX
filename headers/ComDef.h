#pragma once

#define CONST const
#define VOID void

#define TRUE true
#define FALSE false

#define always_inline [[gnu::always_inline]]

#ifndef __cplusplus
#define thread_local _Thread_local
#endif

#ifdef __cplusplus
#define restrict
#endif

#define IN
#define OUT

#ifndef NULL
#define NULL (void*)0
#endif

#define PATH_MAX 4096
