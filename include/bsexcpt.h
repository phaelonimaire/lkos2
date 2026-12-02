/* SPDX-License-Identifier: MIT */
/*
 * bsexcpt.h - 64-bit OS/2: exceptions.
 *
 * Part of the 64-bit OS/2 headers (see os2def.h). IBM's exception numbers, flags and records (OS/2 Toolkit 4.5
 * bsexcpt.h): the numbers and flags unchanged; IBM's CONTEXTRECORD, EXCEPTIONREPORTRECORD and
 * EXCEPTIONREGISTRATIONRECORD keep IBM's names and 32-bit layouts; their 64-bit forms take the 64 suffix. A 64-bit
 * thread's chain of EXCEPTIONREGISTRATIONRECORD64s starts at GS:[0], the TIB64's tib_pexchain (bsetib.h).
 * Not a finalized specification: any of it may change.
 */
#ifndef __BSEXCPT__
#define __BSEXCPT__

#include <os2def.h>

#ifdef __cplusplus
extern "C" {
#endif

#define XCPT_CONTINUE_SEARCH             0x00000000
#define XCPT_CONTINUE_EXECUTION          0xFFFFFFFF
#define XCPT_CONTINUE_STOP               0x00716668   /* DosDebug's DBG_C_Continue value; not a handler's return */
#define EH_NONCONTINUABLE                0x1
#define EH_UNWINDING                     0x2
#define EH_EXIT_UNWIND                   0x4
#define EH_STACK_INVALID                 0x8
#define EH_NESTED_CALL                   0x10
#define EH_SIGFTERM                      0x20
#define UNWIND_ALL                       0
#define XCPT_FATAL_EXCEPTION             0xC0000000
#define XCPT_SEVERITY_CODE               0xC0000000
#define XCPT_CUSTOMER_CODE               0x20000000
#define XCPT_FACILITY_CODE               0x1FFF0000
#define XCPT_EXCEPTION_CODE              0x0000FFFF
#define XCPT_UNKNOWN_ACCESS              0x00000000
#define XCPT_READ_ACCESS                 0x00000001
#define XCPT_WRITE_ACCESS                0x00000002
#define XCPT_EXECUTE_ACCESS              0x00000004
#define XCPT_SPACE_ACCESS                0x00000008
#define XCPT_LIMIT_ACCESS                0x00000010
#define XCPT_DATA_UNKNOWN                0xFFFFFFFF
#define XCPT_SIGNAL_INTR                 1
#define XCPT_SIGNAL_KILLPROC             3
#define XCPT_SIGNAL_BREAK                4
#define XCPT_SIGNAL_APTERM               8
#define XCPT_GUARD_PAGE_VIOLATION        0x80000001
#define XCPT_UNABLE_TO_GROW_STACK        0x80010001
#define XCPT_DATATYPE_MISALIGNMENT       0xC000009E
#define XCPT_BREAKPOINT                  0xC000009F
#define XCPT_SINGLE_STEP                 0xC00000A0
#define XCPT_ACCESS_VIOLATION            0xC0000005
#define XCPT_ILLEGAL_INSTRUCTION         0xC000001C
#define XCPT_FLOAT_DENORMAL_OPERAND      0xC0000094
#define XCPT_FLOAT_DIVIDE_BY_ZERO        0xC0000095
#define XCPT_FLOAT_INEXACT_RESULT        0xC0000096
#define XCPT_FLOAT_INVALID_OPERATION     0xC0000097
#define XCPT_FLOAT_OVERFLOW              0xC0000098
#define XCPT_FLOAT_STACK_CHECK           0xC0000099
#define XCPT_FLOAT_UNDERFLOW             0xC000009A
#define XCPT_INTEGER_DIVIDE_BY_ZERO      0xC000009B
#define XCPT_INTEGER_OVERFLOW            0xC000009C
#define XCPT_PRIVILEGED_INSTRUCTION      0xC000009D
#define XCPT_IN_PAGE_ERROR               0xC0000006
#define XCPT_PROCESS_TERMINATE           0xC0010001
#define XCPT_ASYNC_PROCESS_TERMINATE     0xC0010002
#define XCPT_NONCONTINUABLE_EXCEPTION    0xC0000024
#define XCPT_INVALID_DISPOSITION         0xC0000025
#define XCPT_INVALID_LOCK_SEQUENCE       0xC000001D
#define XCPT_ARRAY_BOUNDS_EXCEEDED       0xC0000093
#define XCPT_B1NPX_ERRATA_02             0xC0010004
#define XCPT_UNWIND                      0xC0000026
#define XCPT_BAD_STACK                   0xC0000027
#define XCPT_INVALID_UNWIND_TARGET       0xC0000028
#define XCPT_SIGNAL                      0xC0010003

#define CONTEXT_CONTROL                  0x00000001
#define CONTEXT_INTEGER                  0x00000002
#define CONTEXT_SEGMENTS                 0x00000004
#define CONTEXT_FLOATING_POINT           0x00000008
#define CONTEXT_FULL                     (CONTEXT_CONTROL | CONTEXT_INTEGER | CONTEXT_SEGMENTS | CONTEXT_FLOATING_POINT)

/* ---- IBM's 32-bit records, as 32-bit code on the same thread sees them ---- */

typedef struct __attribute__((packed)) _fpreg {
    ULONG  losig;
    ULONG  hisig;
    USHORT signexp;
} FPREG;
typedef FPREG *PFPREG;

struct _CONTEXT {
    ULONG ContextFlags;
    ULONG ctx_env[7];
    FPREG ctx_stack[8];
    ULONG ctx_SegGs;
    ULONG ctx_SegFs;
    ULONG ctx_SegEs;
    ULONG ctx_SegDs;
    ULONG ctx_RegEdi;
    ULONG ctx_RegEsi;
    ULONG ctx_RegEax;
    ULONG ctx_RegEbx;
    ULONG ctx_RegEcx;
    ULONG ctx_RegEdx;
    ULONG ctx_RegEbp;
    ULONG ctx_RegEip;
    ULONG ctx_SegCs;
    ULONG ctx_EFlags;
    ULONG ctx_RegEsp;
    ULONG ctx_SegSs;
};
typedef struct _CONTEXT  CONTEXTRECORD;
typedef struct _CONTEXT *PCONTEXTRECORD;

#define EXCEPTION_MAXIMUM_PARAMETERS 4

struct _EXCEPTIONREPORTRECORD {
    ULONG   ExceptionNum;
    ULONG   fHandlerFlags;
    PVOID32 NestedExceptionReportRecord;
    PVOID32 ExceptionAddress;
    ULONG   cParameters;
    ULONG   ExceptionInfo[EXCEPTION_MAXIMUM_PARAMETERS];
};
typedef struct _EXCEPTIONREPORTRECORD  EXCEPTIONREPORTRECORD;
typedef struct _EXCEPTIONREPORTRECORD *PEXCEPTIONREPORTRECORD;

typedef struct { uint32_t p; } ERR;     /* a 32-bit handler, IBM's 4-byte type */

struct _EXCEPTIONREGISTRATIONRECORD {
    PVOID32 prev_structure;
    ERR     ExceptionHandler;
};
typedef struct _EXCEPTIONREGISTRATIONRECORD  EXCEPTIONREGISTRATIONRECORD;
typedef struct _EXCEPTIONREGISTRATIONRECORD *PEXCEPTIONREGISTRATIONRECORD;
#define END_OF_CHAIN ((PEXCEPTIONREGISTRATIONRECORD)-1)

/* ---- the 64-bit records ---- */

/* IBM's section order and CONTEXT_* flags, 64-bit registers. The floating-point section is the 512-byte FXSAVE area;
 * the segment section adds the FS and GS bases; the integer section is IBM's six in IBM's order, then R8-R15. */
typedef struct _CONTEXTRECORD64 {
    ULONG     ContextFlags;
    ULONG     ctx_pad0[3];
    UCHAR     ctx_FxSave[512];          /* CONTEXT_FLOATING_POINT */
    ULONG     ctx_SegGs;                /* CONTEXT_SEGMENTS */
    ULONG     ctx_SegFs;
    ULONG     ctx_SegEs;
    ULONG     ctx_SegDs;
    ULONGLONG ctx_FsBase;
    ULONGLONG ctx_GsBase;
    ULONGLONG ctx_RegRdi;               /* CONTEXT_INTEGER */
    ULONGLONG ctx_RegRsi;
    ULONGLONG ctx_RegRax;
    ULONGLONG ctx_RegRbx;
    ULONGLONG ctx_RegRcx;
    ULONGLONG ctx_RegRdx;
    ULONGLONG ctx_RegR8;
    ULONGLONG ctx_RegR9;
    ULONGLONG ctx_RegR10;
    ULONGLONG ctx_RegR11;
    ULONGLONG ctx_RegR12;
    ULONGLONG ctx_RegR13;
    ULONGLONG ctx_RegR14;
    ULONGLONG ctx_RegR15;
    ULONGLONG ctx_RegRbp;               /* CONTEXT_CONTROL */
    ULONGLONG ctx_RegRip;
    ULONG     ctx_SegCs;
    ULONG     ctx_pad1;
    ULONGLONG ctx_RFlags;
    ULONGLONG ctx_RegRsp;
    ULONG     ctx_SegSs;
    ULONG     ctx_pad2;
} CONTEXTRECORD64;
typedef CONTEXTRECORD64 *PCONTEXTRECORD64;

typedef struct _EXCEPTIONREPORTRECORD64 {
    ULONG     ExceptionNum;
    ULONG     fHandlerFlags;
    struct _EXCEPTIONREPORTRECORD64 *NestedExceptionReportRecord;
    PVOID     ExceptionAddress;
    ULONG     cParameters;
    ULONG     pad;
    ULONG_PTR ExceptionInfo[EXCEPTION_MAXIMUM_PARAMETERS];
} EXCEPTIONREPORTRECORD64;
typedef EXCEPTIONREPORTRECORD64 *PEXCEPTIONREPORTRECORD64;

struct _EXCEPTIONREGISTRATIONRECORD64;
typedef ULONG (APIENTRY _ERR64)(PEXCEPTIONREPORTRECORD64, struct _EXCEPTIONREGISTRATIONRECORD64 *,
                                PCONTEXTRECORD64, PVOID);
typedef _ERR64 *ERR64;

typedef struct _EXCEPTIONREGISTRATIONRECORD64 {
    struct _EXCEPTIONREGISTRATIONRECORD64 * volatile prev_structure;
    _ERR64 * volatile ExceptionHandler;
} EXCEPTIONREGISTRATIONRECORD64;
typedef EXCEPTIONREGISTRATIONRECORD64 *PEXCEPTIONREGISTRATIONRECORD64;
#define END_OF_CHAIN64 ((PEXCEPTIONREGISTRATIONRECORD64)-1)

OS2_64_ASSERT(sizeof(FPREG) == 10 && sizeof(CONTEXTRECORD) == 176 && __builtin_offsetof(CONTEXTRECORD, ctx_stack) == 32 &&
              __builtin_offsetof(CONTEXTRECORD, ctx_SegGs) == 112 && __builtin_offsetof(CONTEXTRECORD, ctx_RegEdi) == 128 &&
              __builtin_offsetof(CONTEXTRECORD, ctx_RegEbp) == 152 && __builtin_offsetof(CONTEXTRECORD, ctx_SegSs) == 172,
              "CONTEXTRECORD: IBM's 32-bit layout");
OS2_64_ASSERT(sizeof(EXCEPTIONREPORTRECORD) == 36 && __builtin_offsetof(EXCEPTIONREPORTRECORD, ExceptionAddress) == 12 &&
              __builtin_offsetof(EXCEPTIONREPORTRECORD, ExceptionInfo) == 20, "EXCEPTIONREPORTRECORD: IBM's 32-bit layout");
OS2_64_ASSERT(sizeof(EXCEPTIONREGISTRATIONRECORD) == 8 && sizeof(ERR) == 4, "EXCEPTIONREGISTRATIONRECORD");
OS2_64_ASSERT(__builtin_offsetof(CONTEXTRECORD64, ctx_FxSave) == 16 && __builtin_offsetof(CONTEXTRECORD64, ctx_SegGs) == 528 &&
              __builtin_offsetof(CONTEXTRECORD64, ctx_FsBase) == 544 && __builtin_offsetof(CONTEXTRECORD64, ctx_RegRdi) == 560 &&
              __builtin_offsetof(CONTEXTRECORD64, ctx_RegR8) == 608 && __builtin_offsetof(CONTEXTRECORD64, ctx_RegRbp) == 672 &&
              __builtin_offsetof(CONTEXTRECORD64, ctx_SegCs) == 688 && __builtin_offsetof(CONTEXTRECORD64, ctx_RFlags) == 696 &&
              __builtin_offsetof(CONTEXTRECORD64, ctx_SegSs) == 712 && sizeof(CONTEXTRECORD64) == 720, "CONTEXTRECORD64");
OS2_64_ASSERT(__builtin_offsetof(EXCEPTIONREPORTRECORD64, ExceptionAddress) == 16 &&
              __builtin_offsetof(EXCEPTIONREPORTRECORD64, cParameters) == 24 &&
              __builtin_offsetof(EXCEPTIONREPORTRECORD64, ExceptionInfo) == 32 && sizeof(EXCEPTIONREPORTRECORD64) == 64,
              "EXCEPTIONREPORTRECORD64");
OS2_64_ASSERT(sizeof(EXCEPTIONREGISTRATIONRECORD64) == 16, "EXCEPTIONREGISTRATIONRECORD64");

#ifdef __cplusplus
}
#endif

#endif /* __BSEXCPT__ */
