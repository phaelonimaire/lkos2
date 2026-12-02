/* SPDX-License-Identifier: MIT */
/*
 * bsetib.h - 64-bit OS/2: the thread and process information blocks.
 *
 * Part of the 64-bit OS/2 headers (see os2def.h). IBM's TIB, TIB2 and PIB (OS/2 Toolkit 4.5 bsetib.h) keep IBM's
 * names and 32-bit layouts; TIB64 and PIB64 are their 64-bit forms, what a 64-bit thread's GS base and
 * DosGetInfoBlocks give (OS2_64BIT_ABI.md section 1). IBM includes this header from bsedos.h under INCL_DOSPROCESS.
 * Not a finalized specification: any of it may change.
 */
#ifndef __BSETIB__
#define __BSETIB__

#include <os2def.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The system-specific part of the TIB: one layout at every width. */
struct tib2_s {
    ULONG  tib2_ultid;              /* the thread ID within its process */
    ULONG  tib2_ulpri;
    ULONG  tib2_version;
    USHORT tib2_usMCCount;
    USHORT tib2_fMCForceFlag;
};
typedef struct tib2_s  TIB2;
typedef struct tib2_s *PTIB2;

/* IBM's 32-bit TIB, as 32-bit code on the same thread sees it. */
struct tib_s {
    PVOID32 tib_pexchain;
    PVOID32 tib_pstack;
    PVOID32 tib_pstacklimit;
    PVOID32 tib_ptib2;
    ULONG   tib_version;
    ULONG   tib_ordinal;
};
typedef struct tib_s  tib_t;
typedef struct tib_s  TIB;
typedef struct tib_s *PTIB;

/* The 64-bit TIB: IBM's field order, pointers 8 bytes. */
#define TIB64_VERSION 0x40
typedef struct _TIB64 {
    PVOID  tib_pexchain;            /* head of the thread's exception handler chain */
    PVOID  tib_pstack;
    PVOID  tib_pstacklimit;
    PTIB2  tib_ptib2;
    ULONG  tib_version;             /* TIB64_VERSION */
    ULONG  tib_ordinal;             /* the system-wide thread slot */
} TIB64;
typedef TIB64 *PTIB64;

/* IBM's 32-bit PIB. */
struct pib_s {
    ULONG   pib_ulpid;
    ULONG   pib_ulppid;
    ULONG   pib_hmte;
    PCHAR32 pib_pchcmd;
    PCHAR32 pib_pchenv;
    ULONG   pib_flstatus;
    ULONG   pib_ultype;
};
typedef struct pib_s  pib_t;
typedef struct pib_s  PIB;
typedef struct pib_s *PPIB;

/* The 64-bit PIB: IBM's field order, pointers 8 bytes, aligned after pib_hmte. */
typedef struct _PIB64 {
    ULONG  pib_ulpid;
    ULONG  pib_ulppid;
    ULONG  pib_hmte;
    ULONG  pib_pad;                 /* alignment for the pointers that follow */
    PCHAR  pib_pchcmd;
    PCHAR  pib_pchenv;
    ULONG  pib_flstatus;
    ULONG  pib_ultype;
} PIB64;
typedef PIB64 *PPIB64;

OS2_64_ASSERT(sizeof(TIB2) == 16, "TIB2");
OS2_64_ASSERT(sizeof(TIB) == 24, "TIB");
OS2_64_ASSERT(sizeof(PIB) == 28, "PIB");
OS2_64_ASSERT(sizeof(TIB64) == 0x28 && __builtin_offsetof(TIB64, tib_pstack) == 0x08 &&
              __builtin_offsetof(TIB64, tib_pstacklimit) == 0x10 && __builtin_offsetof(TIB64, tib_ptib2) == 0x18 &&
              __builtin_offsetof(TIB64, tib_version) == 0x20 && __builtin_offsetof(TIB64, tib_ordinal) == 0x24,
              "TIB64 (OS2_64BIT_ABI.md section 1)");
OS2_64_ASSERT(sizeof(PIB64) == 0x28 && __builtin_offsetof(PIB64, pib_ulppid) == 0x04 &&
              __builtin_offsetof(PIB64, pib_hmte) == 0x08 && __builtin_offsetof(PIB64, pib_pchcmd) == 0x10 &&
              __builtin_offsetof(PIB64, pib_pchenv) == 0x18 && __builtin_offsetof(PIB64, pib_flstatus) == 0x20 &&
              __builtin_offsetof(PIB64, pib_ultype) == 0x24, "PIB64 (OS2_64BIT_ABI.md section 1)");

#ifdef __cplusplus
}
#endif

#endif /* __BSETIB__ */
