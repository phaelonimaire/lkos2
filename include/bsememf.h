/* SPDX-License-Identifier: MIT */
/*
 * bsememf.h - 64-bit OS/2: memory allocation and query flags.
 *
 * Part of the 64-bit OS/2 headers (see os2def.h). IBM's flag names and values (OS/2 Toolkit 4.5 bsememf.h),
 * unchanged, and the 64-bit OBJ_LOW32 (OS2_64BIT_ABI.md section 7). IBM includes this header from bsedos.h.
 * Not a finalized specification: any of it may change.
 */
#ifndef __BSEMEMF__
#define __BSEMEMF__

#define PAG_READ             0x00000001U
#define PAG_WRITE            0x00000002U
#define PAG_EXECUTE          0x00000004U
#define PAG_GUARD            0x00000008U
#define PAG_DEFAULT          0x00000400U
#define PAG_COMMIT           0x00000010U
#define PAG_DECOMMIT         0x00000020U
#define OBJ_TILE             0x00000040U
#define OBJ_PROTECTED        0x00000080U
#define OBJ_GETTABLE         0x00000100U
#define OBJ_GIVEABLE         0x00000200U
#define OBJ_ANY              0x00000400U
#define OBJ_LOW32            0x00001000U   /* 64-bit callers: below 4 GB, tiled (OS2_64BIT_ABI.md section 7) */
#define fPERM                (PAG_EXECUTE | PAG_READ | PAG_WRITE)
#define fSHARE               (OBJ_GETTABLE | OBJ_GIVEABLE)
#define fALLOC               (OBJ_TILE | PAG_COMMIT | fPERM)
#define fALLOCSHR            (OBJ_TILE | PAG_COMMIT | fSHARE | fPERM)
#define fGETNMSHR            (fPERM)
#define fGETSHR              (fPERM)
#define fGIVESHR             (fPERM)
#define fSET                 (PAG_COMMIT + PAG_DECOMMIT + PAG_DEFAULT + fPERM)
#define DOSSUB_INIT          0x01U
#define DOSSUB_GROW          0x02U
#define DOSSUB_SPARSE_OBJ    0x04U
#define DOSSUB_SERIALIZE     0x08U
#define PAG_SHARED           0x00002000U
#define PAG_FREE             0x00004000U
#define PAG_BASE             0x00010000U
#define OBJ_SELMAPALL        0x00000800
#define SEL_CODE             0x00000001
#define SEL_USE32            0x00000002
#define PAG_NPOUT            0x00000000
#define PAG_PRESENT          0x00000001
#define PAG_NPIN             0x00000002
#define PAG_PRESMASK         0x00000003
#define PAG_INVALID          0x00000000
#define PAG_RESIDENT         0x00000010
#define PAG_SWAPPABLE        0x00000020
#define PAG_DISCARDABLE      0x00000030
#define PAG_TYPEMASK         0x00000030

#endif /* __BSEMEMF__ */
