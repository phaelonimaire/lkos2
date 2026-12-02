/* SPDX-License-Identifier: MIT */
/*
 * os2def.h - 64-bit OS/2: the base types.
 *
 * Part of the 64-bit OS/2 headers, the definitions the 64-bit OS/2 specifications (ELF64_EXECUTABLE_AND_LIBRARY.md,
 * OS2_64BIT_ABI.md) refer to. IBM's names and values (OS/2 Toolkit 4.5 os2def.h), in their 64-bit form:
 *   - fixed-width scalars and handles keep IBM's widths;
 *   - plain pointer types are native (8 bytes); their 4-byte forms carry a 32 suffix, 16:16 pointers a 16 suffix;
 *   - a structure or procedure type keeps IBM's name and IBM's 32-bit layout; its 64-bit form takes a 64 suffix.
 * Not a finalized specification: any of it may change.
 */
#ifndef __OS2DEF__
#define __OS2DEF__
#define OS2DEF_INCLUDED

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__cplusplus)
#define OS2_64_ASSERT(e, m) static_assert(e, m)
#else
#define OS2_64_ASSERT(e, m) _Static_assert(e, m)
#endif

/* The native calling convention (System V x86-64) needs no keyword. */
#define FAR
#define NEAR
#define APIENTRY
#define EXPENTRY

#define VOID    void
#define CHAR    char
#define SHORT   short
#define LONG    int             /* 32-bit, as IBM's long is; long is 8 bytes under LP64 */
#ifndef INCL_SAADEFS
#define INT     int
#endif

typedef uint32_t APIRET;
typedef uint16_t APIRET16;
typedef uint32_t APIRET32;

#ifndef FALSE
#define FALSE   0
#endif
#ifndef TRUE
#define TRUE    1
#endif
#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif

typedef uint16_t SHANDLE;
typedef uint32_t LHANDLE;
#define NULLHANDLE  ((LHANDLE)0)
#define NULLSHANDLE ((SHANDLE)0)

typedef unsigned char  UCHAR;
typedef uint16_t       USHORT;
typedef uint32_t       ULONG;
#ifndef INCL_SAADEFS
typedef unsigned int   UINT;
#endif
typedef char           BYTE;

/* IBM's INCL_LONGLONG form, the native 64-bit integers: a quantity that is 64-bit in this API. */
typedef uint64_t       ULONGLONG;
typedef int64_t        LONGLONG;
typedef uintptr_t      ULONG_PTR;   /* pointer-wide */
/* A LONGLONG field of an IBM-named structure: IBM's 32-bit layouts align it to 4 bytes. */
typedef LONGLONG  LONGLONG4  __attribute__((aligned(4)));
typedef ULONGLONG ULONGLONG4 __attribute__((aligned(4)));

typedef char        *PSZ;
typedef char        *NPSZ;
typedef char        *PCH;
typedef char        *NPCH;
typedef const char  *PCSZ;
typedef BYTE        *PBYTE;
typedef BYTE        *NPBYTE;
typedef CHAR        *PCHAR;
typedef SHORT       *PSHORT;
typedef LONG        *PLONG;
#ifndef INCL_SAADEFS
typedef INT         *PINT;
typedef UINT        *PUINT;
#endif
typedef UCHAR       *PUCHAR;
typedef USHORT      *PUSHORT;
typedef ULONG       *PULONG;
typedef ULONGLONG   *PULONGLONG;
typedef LONGLONG    *PLONGLONG;
typedef VOID        *PVOID;
typedef PVOID       *PPVOID;

typedef uint32_t     BOOL;
typedef BOOL        *PBOOL;
typedef uint16_t     BOOL16;
#define BOOL32       BOOL
#define PBOOL32      PBOOL

/* 4-byte pointers: distinct types, so a native pointer passed where a 4-byte one belongs is a compile error. */
typedef struct { uint32_t p; } PVOID32;
typedef struct { uint32_t p; } PCHAR32;
typedef struct { uint32_t p; } PULONG32;
typedef struct { uint32_t p; } PSZ32;
typedef struct { uint32_t p; } PBYTE32;

/* 16:16 pointers (IBM's _Seg16 types), the same kind of 4-byte type. */
typedef struct { uint32_t p; } PVOID16;
typedef struct { uint32_t p; } PCHAR16;
typedef struct { uint32_t p; } PUCHAR16;
typedef struct { uint32_t p; } PBOOL16;

/* PFN keeps IBM's 4-byte layout: a procedure 32-bit code calls. PFN64 is a 64-bit procedure. */
typedef struct { uint32_t p; } PFN;
typedef PFN   NPFN;
typedef PFN  *PPFN;
typedef LONG (APIENTRY *PFN64)(void);
typedef PFN64 *PPFN64;

typedef struct _QWORD {
    ULONG ulLo;
    ULONG ulHi;
} QWORD;
typedef QWORD *PQWORD;

#ifndef INCL_SAADEFS
typedef USHORT  SEL;
typedef SEL    *PSEL;
#endif

#define MAKETYPE(v, type)           (*((type *)&v))
#define FIELDOFFSET(type, field)    ((SHORT)&(((type *)0)->field))
#define MAKEULONG(l, h)             ((ULONG)(((USHORT)(l)) | ((ULONG)((USHORT)(h))) << 16))
#define MAKELONG(l, h)              ((LONG)MAKEULONG(l, h))
#define MAKEUSHORT(l, h)            (((USHORT)(l)) | ((USHORT)(h)) << 8)
#define MAKESHORT(l, h)             ((SHORT)MAKEUSHORT(l, h))
#define LOBYTE(w)                   LOUCHAR(w)
#define HIBYTE(w)                   HIUCHAR(w)
#define LOUCHAR(w)                  ((UCHAR)(w))
#define HIUCHAR(w)                  ((UCHAR)(((USHORT)(w) >> 8) & 0xff))
#define LOUSHORT(l)                 ((USHORT)((ULONG)(l)))
#define HIUSHORT(l)                 ((USHORT)(((ULONG)(l) >> 16) & 0xffff))

typedef ULONG    ERRORID;
typedef ERRORID *PERRORID;
#define MAKEERRORID(sev, error)     (ERRORID)(MAKEULONG((error), (sev)))
#define ERRORIDERROR(errid)         (LOUSHORT(errid))
#define ERRORIDSEV(errid)           (HIUSHORT(errid))
#define SEVERITY_NOERROR             0x0000
#define SEVERITY_WARNING             0x0004
#define SEVERITY_ERROR               0x0008
#define SEVERITY_SEVERE              0x000C
#define SEVERITY_UNRECOVERABLE       0x0010
#define WINERR_BASE                  0x1000
#define GPIERR_BASE                  0x2000
#define DEVERR_BASE                  0x3000
#define SPLERR_BASE                  0x4000

typedef LHANDLE   HMODULE;
typedef LHANDLE   PID;
typedef LHANDLE   TID;
typedef LHANDLE   HFILE;
typedef HFILE    *PHFILE;
typedef HMODULE  *PHMODULE;
typedef PID      *PPID;
typedef TID      *PTID;
#ifndef INCL_SAADEFS
typedef USHORT    SGID;
#ifndef __HSEM__
#define __HSEM__
typedef VOID     *HSEM;
typedef HSEM     *PHSEM;
#endif
#endif

typedef LHANDLE   HAB;
typedef HAB      *PHAB;
typedef LHANDLE   HPS;
typedef HPS      *PHPS;
typedef LHANDLE   HDC;
typedef HDC      *PHDC;
typedef LHANDLE   HRGN;
typedef HRGN     *PHRGN;
typedef LHANDLE   HBITMAP;
typedef HBITMAP  *PHBITMAP;
typedef LHANDLE   HMF;
typedef HMF      *PHMF;
typedef LHANDLE   HPAL;
typedef HPAL     *PHPAL;
typedef LONG      COLOR;
typedef COLOR    *PCOLOR;

typedef struct _POINTL {
    LONG x;
    LONG y;
} POINTL;
typedef POINTL *PPOINTL;
typedef POINTL *NPPOINTL;

typedef struct _POINTS {
    SHORT x;
    SHORT y;
} POINTS;
typedef POINTS *PPOINTS;

typedef struct _RECTL {
    LONG xLeft;
    LONG yBottom;
    LONG xRight;
    LONG yTop;
} RECTL;
typedef RECTL *PRECTL;
typedef RECTL *NPRECTL;

typedef LONG   FIXED;
typedef FIXED *PFIXED;

typedef struct _MATRIXLF {
    FIXED fxM11;
    FIXED fxM12;
    LONG  lM13;
    FIXED fxM21;
    FIXED fxM22;
    LONG  lM23;
    LONG  lM31;
    LONG  lM32;
    LONG  lM33;
} MATRIXLF;
typedef MATRIXLF *PMATRIXLF;

typedef CHAR  STR8[8];
typedef STR8 *PSTR8;

typedef struct _DRIVDATA {
    LONG cb;
    LONG lVersion;
    CHAR szDeviceName[32];
    CHAR abGeneralData[1];
} DRIVDATA;
typedef DRIVDATA *PDRIVDATA;

typedef PSZ32 *PDEVOPENDATA;    /* an array of IBM's 4-byte string pointers */

#define ADDRESS                      0
#define DRIVER_NAME                  1
#define DRIVER_DATA                  2
#define DATA_TYPE                    3
#define COMMENT                      4
#define PROC_NAME                    5
#define PROC_PARAMS                  6
#define SPL_PARAMS                   7
#define NETWORK_PARAMS               8

#ifndef INCL_SAADEFS
typedef struct _DEVOPENSTRUC {
    PSZ32   pszLogAddress;
    PSZ32   pszDriverName;
    PVOID32 pdriv;
    PSZ32   pszDataType;
    PSZ32   pszComment;
    PSZ32   pszQueueProcName;
    PSZ32   pszQueueProcParams;
    PSZ32   pszSpoolerParams;
    PSZ32   pszNetworkParams;
} DEVOPENSTRUC;
typedef DEVOPENSTRUC *PDEVOPENSTRUC;
#endif

typedef struct _PRINTDEST {
    ULONG   cb;
    LONG    lType;
    PSZ32   pszToken;
    LONG    lCount;
    PVOID32 pdopData;
    ULONG   fl;
    PSZ32   pszPrinter;
} PRINTDEST;
typedef PRINTDEST *PPRINTDEST;

#define PD_JOB_PROPERTY              0x0001
#define FATTR_SEL_ITALIC             0x0001
#define FATTR_SEL_UNDERSCORE         0x0002
#define FATTR_SEL_OUTLINE            0x0008
#define FATTR_SEL_STRIKEOUT          0x0010
#define FATTR_SEL_BOLD               0x0020
#define FATTR_SEL_MUST_COLOR         0x0100
#define FATTR_SEL_MUST_MIXEDMODES    0x0200
#define FATTR_SEL_MUST_HOLLOW        0x0400
#define FATTR_TYPE_KERNING           0x0004
#define FATTR_TYPE_MBCS              0x0008
#define FATTR_TYPE_DBCS              0x0010
#define FATTR_TYPE_ANTIALIASED       0x0020
#define FATTR_FONTUSE_NOMIX          0x0002
#define FATTR_FONTUSE_OUTLINE        0x0004
#define FATTR_FONTUSE_TRANSFORMABLE  0x0008
#define FACESIZE                     32

typedef struct _FATTRS {
    USHORT usRecordLength;
    USHORT fsSelection;
    LONG   lMatch;
    CHAR   szFacename[FACESIZE];
    USHORT idRegistry;
    USHORT usCodePage;
    LONG   lMaxBaselineExt;
    LONG   lAveCharWidth;
    USHORT fsType;
    USHORT fsFontUse;
} FATTRS;
typedef FATTRS *PFATTRS;

#define FM_TYPE_FIXED                0x0001
#define FM_TYPE_LICENSED             0x0002
#define FM_TYPE_KERNING              0x0004
#define FM_TYPE_DBCS                 0x0010
#define FM_TYPE_MBCS                 0x0018
#define FM_TYPE_UNICODE              0x0040
#define FM_TYPE_64K                  0x8000
#define FM_TYPE_ATOMS                0x4000
#define FM_TYPE_FAMTRUNC             0x2000
#define FM_TYPE_FACETRUNC            0x1000
#define FM_DEFN_OUTLINE              0x0001
#define FM_DEFN_IFI                  0x0002
#define FM_DEFN_WIN                  0x0004
#define FM_DEFN_GENERIC              0x8000
#define FM_DEFN_LATIN1               0x0010
#define FM_DEFN_PC                   0x0020
#define FM_DEFN_LATIN2               0x0040
#define FM_DEFN_CYRILLIC             0x0080
#define FM_DEFN_HEBREW               0x0100
#define FM_DEFN_GREEK                0x0200
#define FM_DEFN_ARABIC               0x0400
#define FM_DEFN_UGLEXT               0x0800
#define FM_DEFN_KANA                 0x1000
#define FM_DEFN_THAI                 0x2000
#define FM_DEFN_UGL383               0x0070
#define FM_DEFN_UGL504               0x00F0
#define FM_DEFN_UGL767               0x0FF0
#define FM_DEFN_UGL1105              0x3FF0
#define FM_SEL_ITALIC                0x0001
#define FM_SEL_UNDERSCORE            0x0002
#define FM_SEL_NEGATIVE              0x0004
#define FM_SEL_OUTLINE               0x0008
#define FM_SEL_STRIKEOUT             0x0010
#define FM_SEL_BOLD                  0x0020
#define FM_SEL_ISO9241_TESTED        0x0040
#define FM_SEL_JAPAN                 0x1000
#define FM_SEL_TAIWAN                0x2000
#define FM_SEL_CHINA                 0x4000
#define FM_SEL_KOREA                 0x8000
#define FM_SEL_DBCSMASK              0xF000
#define FM_ISO_9518_640              0x01
#define FM_ISO_9515_640              0x02
#define FM_ISO_9515_1024             0x04
#define FM_ISO_9517_640              0x08
#define FM_ISO_9517_1024             0x10
#define FM_CAP_NOMIX                 0x0001
#define FM_CAP_NO_COLOR              0x0002
#define FM_CAP_NO_MIXEDMODES         0x0004
#define FM_CAP_NO_HOLLOW             0x0008

typedef struct _PANOSE {
    BYTE bFamilyType;
    BYTE bSerifStyle;
    BYTE bWeight;
    BYTE bProportion;
    BYTE bContrast;
    BYTE bStrokeVariation;
    BYTE bArmStyle;
    BYTE bLetterform;
    BYTE bMidline;
    BYTE bXHeight;
    BYTE fbPassedISO;
    BYTE fbFailedISO;
} PANOSE;

typedef struct _FONTMETRICS {
    CHAR   szFamilyname[FACESIZE];
    CHAR   szFacename[FACESIZE];
    USHORT idRegistry;
    USHORT usCodePage;
    LONG   lEmHeight;
    LONG   lXHeight;
    LONG   lMaxAscender;
    LONG   lMaxDescender;
    LONG   lLowerCaseAscent;
    LONG   lLowerCaseDescent;
    LONG   lInternalLeading;
    LONG   lExternalLeading;
    LONG   lAveCharWidth;
    LONG   lMaxCharInc;
    LONG   lEmInc;
    LONG   lMaxBaselineExt;
    SHORT  sCharSlope;
    SHORT  sInlineDir;
    SHORT  sCharRot;
    USHORT usWeightClass;
    USHORT usWidthClass;
    SHORT  sXDeviceRes;
    SHORT  sYDeviceRes;
    SHORT  sFirstChar;
    SHORT  sLastChar;
    SHORT  sDefaultChar;
    SHORT  sBreakChar;
    SHORT  sNominalPointSize;
    SHORT  sMinimumPointSize;
    SHORT  sMaximumPointSize;
    USHORT fsType;
    USHORT fsDefn;
    USHORT fsSelection;
    USHORT fsCapabilities;
    LONG   lSubscriptXSize;
    LONG   lSubscriptYSize;
    LONG   lSubscriptXOffset;
    LONG   lSubscriptYOffset;
    LONG   lSuperscriptXSize;
    LONG   lSuperscriptYSize;
    LONG   lSuperscriptXOffset;
    LONG   lSuperscriptYOffset;
    LONG   lUnderscoreSize;
    LONG   lUnderscorePosition;
    LONG   lStrikeoutSize;
    LONG   lStrikeoutPosition;
    SHORT  sKerningPairs;
    SHORT  sFamilyClass;
    LONG   lMatch;
    LONG   FamilyNameAtom;
    LONG   FaceNameAtom;
    PANOSE panose;
} FONTMETRICS;
typedef FONTMETRICS *PFONTMETRICS;

/* MPARAM and MRESULT keep IBM's 4-byte width. */
typedef ULONG    MPARAM;
typedef MPARAM  *PMPARAM;
typedef ULONG    MRESULT;
typedef MRESULT *PMRESULT;

typedef LHANDLE  HWND;
typedef HWND    *PHWND;
typedef LHANDLE  HMQ;
typedef LHANDLE *PHMQ;

#define WRECT    RECTL
#define PWRECT   PRECTL
#define NPWRECT  NPRECTL
#define WPOINT   POINTL
#define PWPOINT  PPOINTL
#define NPWPOINT NPPOINTL

typedef struct _ICONINFO {
    ULONG   cb;
    ULONG   fFormat;
    PSZ32   pszFileName;
    HMODULE hmod;
    ULONG   resid;
    ULONG   cbIconData;
    PVOID32 pIconData;
} ICONINFO;
typedef ICONINFO *PICONINFO;

#define ICON_FILE                    1
#define ICON_RESOURCE                2
#define ICON_DATA                    3
#define ICON_CLEAR                   4

/* Binary resources: one layout for 16-, 32- and 64-bit code. */
#pragma pack(push, 2)
typedef struct _ACCEL {
    USHORT fs;
    USHORT key;
    USHORT cmd;
} ACCEL;
#pragma pack(pop)
typedef ACCEL *PACCEL;

typedef LHANDLE HPOINTER;

/* Layouts: IBM's 32-bit sizes, which these types keep. */
OS2_64_ASSERT(sizeof(LONG) == 4 && sizeof(ULONG) == 4 && sizeof(LHANDLE) == 4 && sizeof(BOOL) == 4, "os2def.h widths");
OS2_64_ASSERT(sizeof(PVOID32) == 4 && sizeof(PSZ32) == 4 && sizeof(PFN) == 4 && sizeof(MPARAM) == 4, "os2def.h 4-byte types");
OS2_64_ASSERT(sizeof(QWORD) == 8, "QWORD");
OS2_64_ASSERT(sizeof(POINTL) == 8 && sizeof(POINTS) == 4 && sizeof(RECTL) == 16, "POINTL, POINTS, RECTL");
OS2_64_ASSERT(sizeof(MATRIXLF) == 36, "MATRIXLF");
OS2_64_ASSERT(sizeof(DRIVDATA) == 44, "DRIVDATA");
OS2_64_ASSERT(sizeof(PRINTDEST) == 28, "PRINTDEST");
OS2_64_ASSERT(sizeof(FATTRS) == 56, "FATTRS");
OS2_64_ASSERT(sizeof(PANOSE) == 12, "PANOSE");
OS2_64_ASSERT(sizeof(FONTMETRICS) == 228, "FONTMETRICS");
OS2_64_ASSERT(sizeof(ICONINFO) == 28, "ICONINFO");
OS2_64_ASSERT(sizeof(ACCEL) == 6, "ACCEL");
OS2_64_ASSERT(sizeof(LONGLONG) == 8 && sizeof(ULONGLONG) == 8 && __alignof__(LONGLONG4) == 4, "LONGLONG");
#ifndef INCL_SAADEFS
OS2_64_ASSERT(sizeof(DEVOPENSTRUC) == 36, "DEVOPENSTRUC");
#endif

#ifdef __cplusplus
}
#endif

#endif /* __OS2DEF__ */
