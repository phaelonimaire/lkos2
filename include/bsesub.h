/* SPDX-License-Identifier: MIT */
/*
 * bsesub.h - 64-bit OS/2: the console API (Vio*, Kbd*, Mou*).
 *
 * Part of the 64-bit OS/2 headers (see os2def.h). IBM's constants, types and structures (OS/2 Toolkit 4.5 bsesub.h)
 * under IBM's INCL_ selection: IBM-named structures keep IBM's layouts (pointer fields 4-byte types); their 64-bit
 * forms take the 64 suffix. The console API is IBM's 16-bit one with flat pointers. The prototypes are the 64-bit
 * forms, the entries of DOSCALLS's 64-bit range (OS2_64BIT_ABI.md section 2) that the console forwarder modules
 * export (section 3); a function with no entry there is not declared.
 * Not a finalized specification: any of it may change.
 */
#ifndef __BSESUB__
#define __BSESUB__

#include <os2def.h>

#ifdef __cplusplus
extern "C" {
#endif

#if (defined(INCL_SUB))
#define INCL_KBD
#define INCL_VIO
#define INCL_MOU
#endif

#if (defined(INCL_KBD))
#define KR_KBDCHARIN                   0x00000001
#define KR_KBDPEEK                     0x00000002
#define KR_KBDFLUSHBUFFER              0x00000004
#define KR_KBDGETSTATUS                0x00000008
#define KR_KBDSETSTATUS                0x00000010
#define KR_KBDSTRINGIN                 0x00000020
#define KR_KBDOPEN                     0x00000040
#define KR_KBDCLOSE                    0x00000080
#define KR_KBDGETFOCUS                 0x00000100
#define KR_KBDFREEFOCUS                0x00000200
#define KR_KBDGETCP                    0x00000400
#define KR_KBDSETCP                    0x00000800
#define KR_KBDXLATE                    0x00001000
#define KR_KBDSETCUSTXT                0x00002000
#define IO_WAIT                        0
#define IO_NOWAIT                      1
#define KEYBOARD_ECHO_ON               0x0001
#define KEYBOARD_ECHO_OFF              0x0002
#define KEYBOARD_BINARY_MODE           0x0004
#define KEYBOARD_ASCII_MODE            0x0008
#define KEYBOARD_MODIFY_STATE          0x0010
#define KEYBOARD_MODIFY_INTERIM        0x0020
#define KEYBOARD_MODIFY_TURNAROUND     0x0040
#define KEYBOARD_2B_TURNAROUND         0x0080
#define KEYBOARD_SHIFT_REPORT          0x0100
#if (!defined(INCL_DOSDEVIOCTL))
#define KBDSTF_RIGHTSHIFT              0x0001
#define KBDSTF_LEFTSHIFT               0x0002
#define KBDSTF_CONTROL                 0x0004
#define KBDSTF_ALT                     0x0008
#define KBDSTF_SCROLLLOCK_ON           0x0010
#define KBDSTF_NUMLOCK_ON              0x0020
#define KBDSTF_CAPSLOCK_ON             0x0040
#define KBDSTF_INSERT_ON               0x0080
#define KBDSTF_LEFTCONTROL             0x0100
#define KBDSTF_LEFTALT                 0x0200
#define KBDSTF_RIGHTCONTROL            0x0400
#define KBDSTF_RIGHTALT                0x0800
#define KBDSTF_SCROLLLOCK              0x1000
#define KBDSTF_NUMLOCK                 0x2000
#define KBDSTF_CAPSLOCK                0x4000
#define KBDSTF_SYSREQ                  0x8000
#endif
#define KBDTRF_SHIFT_KEY_IN            0x01
#define KBDTRF_CONVERSION_REQUEST      0x20
#define KBDTRF_FINAL_CHAR_IN           0x40
#define KBDTRF_INTERIM_CHAR_IN         0x80

typedef unsigned short HKBD;
typedef HKBD * PHKBD;
#pragma pack(push, 2)
typedef struct _KBDKEYINFO {
    UCHAR chChar;
    UCHAR chScan;
    UCHAR fbStatus;
    UCHAR bNlsShift;
    USHORT fsState;
    ULONG time;
} KBDKEYINFO;
#pragma pack(pop)
typedef KBDKEYINFO *PKBDKEYINFO;
typedef struct _STRINGINBUF {
    USHORT cb;
    USHORT cchIn;
} STRINGINBUF;
typedef STRINGINBUF *PSTRINGINBUF;
typedef struct _KBDINFO {
    USHORT cb;
    USHORT fsMask;
    USHORT chTurnAround;
    USHORT fsInterim;
    USHORT fsState;
} KBDINFO;
typedef KBDINFO *PKBDINFO;
typedef struct _KBDHWID {
    USHORT cb;
    USHORT idKbd;
    USHORT usReserved1;
    USHORT usReserved2;
} KBDHWID;
typedef KBDHWID *PKBDHWID;
#pragma pack(push, 2)
typedef struct _KBDTRANS {
    UCHAR chChar;
    UCHAR chScan;
    UCHAR fbStatus;
    UCHAR bNlsShift;
    USHORT fsState;
    ULONG time;
    USHORT fsDD;
    USHORT fsXlate;
    USHORT fsShift;
    USHORT sZero;
} KBDTRANS;
#pragma pack(pop)
typedef KBDTRANS *PKBDTRANS;

APIRET KbdCharIn(PKBDKEYINFO pkbci, USHORT fWait, HKBD hkbd);
APIRET KbdClose(HKBD hkbd);
APIRET KbdDeRegister(void);
APIRET KbdFlushBuffer(HKBD hkbd);
APIRET KbdFreeFocus(HKBD hkbd);
APIRET KbdGetCp(ULONG ulReserved, PUSHORT pidCP, HKBD hkbd);
APIRET KbdGetFocus(USHORT fWait, HKBD hkbd);
APIRET KbdGetHWID(PKBDHWID pkbdhwid, HKBD hkbd);
APIRET KbdGetStatus(PKBDINFO pkbdinfo, HKBD hdbd);
APIRET KbdOpen(PHKBD phkbd);
APIRET KbdPeek(PKBDKEYINFO pkbci, HKBD hkbd);
APIRET KbdRegister(PSZ pszModName, PSZ pszEntryPt, ULONG FunMask);
APIRET KbdSetCp(USHORT usReserved, USHORT pidCP, HKBD hdbd);
APIRET KbdSetCustXt(PUSHORT usCodePage, HKBD hkbd);
APIRET KbdSetFgnd(void);
APIRET KbdSetHWID(PKBDHWID pkbdhwid, HKBD hkbd);
APIRET KbdSetStatus(PKBDINFO pkbdinfo, HKBD hkbd);
APIRET KbdStringIn(PCH pch, PSTRINGINBUF pchIn, USHORT fsWait, HKBD hkbd);
APIRET KbdSynch(USHORT fsWait);
APIRET KbdXlate(PKBDTRANS pkbdtrans, HKBD hkbd);
#endif

#if (defined(INCL_VIO))
#define VR_VIOGETCURPOS                0x00000001
#define VR_VIOGETCURTYPE               0x00000002
#define VR_VIOGETMODE                  0x00000004
#define VR_VIOGETBUF                   0x00000008
#define VR_VIOGETPHYSBUF               0x00000010
#define VR_VIOSETCURPOS                0x00000020
#define VR_VIOSETCURTYPE               0x00000040
#define VR_VIOSETMODE                  0x00000080
#define VR_VIOSHOWBUF                  0x00000100
#define VR_VIOREADCHARSTR              0x00000200
#define VR_VIOREADCELLSTR              0x00000400
#define VR_VIOWRTNCHAR                 0x00000800
#define VR_VIOWRTNATTR                 0x00001000
#define VR_VIOWRTNCELL                 0x00002000
#define VR_VIOWRTTTY                   0x00004000
#define VR_VIOWRTCHARSTR               0x00008000
#define VR_VIOWRTCHARSTRATT            0x00010000
#define VR_VIOWRTCELLSTR               0x00020000
#define VR_VIOSCROLLUP                 0x00040000
#define VR_VIOSCROLLDN                 0x00080000
#define VR_VIOSCROLLLF                 0x00100000
#define VR_VIOSCROLLRT                 0x00200000
#define VR_VIOSETANSI                  0x00400000
#define VR_VIOGETANSI                  0x00800000
#define VR_VIOPRTSC                    0x01000000
#define VR_VIOSCRLOCK                  0x02000000
#define VR_VIOSCRUNLOCK                0x04000000
#define VR_VIOSAVREDRAWWAIT            0x08000000
#define VR_VIOSAVREDRAWUNDO            0x10000000
#define VR_VIOPOPUP                    0x20000000
#define VR_VIOENDPOPUP                 0x40000000
#define VR_VIOPRTSCTOGGLE              0x80000000
#define VR_VIOMODEWAIT                 0x00000001
#define VR_VIOMODEUNDO                 0x00000002
#define VR_VIOGETFONT                  0x00000004
#define VR_VIOGETCONFIG                0x00000008
#define VR_VIOSETCP                    0x00000010
#define VR_VIOGETCP                    0x00000020
#define VR_VIOSETFONT                  0x00000040
#define VR_VIOGETSTATE                 0x00000080
#define VR_VIOSETSTATE                 0x00000100
#define COLORS_2                       0x0001
#define COLORS_4                       0x0002
#define COLORS_16                      0x0004
#define VGMT_OTHER                     0x01
#define VGMT_GRAPHICS                  0x02
#define VGMT_DISABLEBURST              0x04
#define VCC_SBCSCHAR                   0
#define VCC_DBCSFULLCHAR               1
#define VCC_DBCS1STHALF                2
#define VCC_DBCS2NDHALF                3
#define ANSI_ON                        1
#define ANSI_OFF                       0
#define VSRWI_SAVEANDREDRAW            0
#define VSRWI_REDRAW                   1
#define VSRWN_SAVE                     0
#define VSRWN_REDRAW                   1
#define UNDOI_GETOWNER                 0
#define UNDOI_RELEASEOWNER             1
#define UNDOK_ERRORCODE                0
#define UNDOK_TERMINATE                1
#define VMWR_POPUP                     0
#define VMWN_POPUP                     0
#define LOCKIO_NOWAIT                  0
#define LOCKIO_WAIT                    1
#define LOCK_SUCCESS                   0
#define LOCK_FAIL                      1
#define VP_NOWAIT                      0x0000
#define VP_WAIT                        0x0001
#define VP_OPAQUE                      0x0000
#define VP_TRANSPARENT                 0x0002
#define DISPLAY_MONOCHROME             0x0000
#define DISPLAY_CGA                    0x0001
#define DISPLAY_EGA                    0x0002
#define DISPLAY_VGA                    0x0003
#define DISPLAY_8514A                  0x0007
#define DISPLAY_IMAGEADAPTER           0x0008
#define DISPLAY_XGA                    0x0009
#define DISPLAY_SVGA                   0x000A
#define MONITOR_MONOCHROME             0x0000
#define MONITOR_COLOR                  0x0001
#define MONITOR_ENHANCED               0x0002
#define MONITOR_8503                   0x0003
#define MONITOR_851X_COLOR             0x0004
#define MONITOR_8514                   0x0009
#define MONITOR_FLATPANEL              0x000A
#define MONITOR_8507_8604              0x000B
#define MONITOR_8515                   0x000C
#define MONITOR_9515                   0x000F
#define MONITOR_9517                   0x0011
#define MONITOR_9518                   0x0012
#define MONITOR_OEM                    0x0013
#define VIO_CONFIG_CURRENT             0
#define VIO_CONFIG_PRIMARY             1
#define VIO_CONFIG_SECONDARY           2
#define VGFI_GETCURFONT                0
#define VGFI_GETROMFONT                1

typedef unsigned short HVIO;
typedef HVIO * PHVIO;
typedef struct _VIOCURSORINFO {
    USHORT yStart;
    USHORT cEnd;
    USHORT cx;
    USHORT attr;
} VIOCURSORINFO;
typedef VIOCURSORINFO *PVIOCURSORINFO;
#pragma pack(push, 1)
typedef struct _VIOMODEINFO {
    USHORT cb;
    UCHAR fbType;
    UCHAR color;
    USHORT col;
    USHORT row;
    USHORT hres;
    USHORT vres;
    UCHAR fmt_ID;
    UCHAR attrib;
    ULONG buf_addr;
    ULONG buf_length;
    ULONG full_length;
    ULONG partial_length;
    PCHAR32 ext_data_addr;
} VIOMODEINFO;
#pragma pack(pop)
typedef VIOMODEINFO *PVIOMODEINFO;
typedef struct _VIOPHYSBUF {
    PBYTE32 pBuf;
    ULONG cb;
    SEL asel[1];
} VIOPHYSBUF;
typedef VIOPHYSBUF *PVIOPHYSBUF;
#pragma pack(push, 2)
typedef struct _VIOCONFIGINFO {
    USHORT cb;
    USHORT adapter;
    USHORT display;
    ULONG cbMemory;
    USHORT Configuration;
    USHORT VDHVersion;
    USHORT Flags;
    ULONG HWBufferSize;
    ULONG FullSaveSize;
    ULONG PartSaveSize;
    USHORT EMAdaptersOFF;
    USHORT EMDisplaysOFF;
} VIOCONFIGINFO;
#pragma pack(pop)
typedef VIOCONFIGINFO *PVIOCONFIGINFO;
typedef struct _VIOFONTINFO {
    USHORT cb;
    USHORT type;
    USHORT cxCell;
    USHORT cyCell;
    PVOID16 pbData;
    USHORT cbData;
} VIOFONTINFO;
typedef VIOFONTINFO *PVIOFONTINFO;
typedef struct _VIOPALSTATE {
    USHORT cb;
    USHORT type;
    USHORT iFirst;
    USHORT acolor[1];
} VIOPALSTATE;
typedef VIOPALSTATE *PVIOPALSTATE;
typedef struct _VIOOVERSCAN {
    USHORT cb;
    USHORT type;
    USHORT color;
} VIOOVERSCAN;
typedef VIOOVERSCAN *PVIOOVERSCAN;
typedef struct _VIOINTENSITY {
    USHORT cb;
    USHORT type;
    USHORT fs;
} VIOINTENSITY;
typedef VIOINTENSITY *PVIOINTENSITY;
typedef struct _VIOCOLORREG {
    USHORT cb;
    USHORT type;
    USHORT firstcolorreg;
    USHORT numcolorregs;
    PCHAR32 colorregaddr;
} VIOCOLORREG;
typedef VIOCOLORREG *PVIOCOLORREG;
typedef struct _VIOSETULINELOC {
    USHORT cb;
    USHORT type;
    USHORT scanline;
} VIOSETULINELOC;
typedef VIOSETULINELOC *PVIOSETULINELOC;
typedef struct _VIOSETTARGET {
    USHORT cb;
    USHORT type;
    USHORT defaultalgorithm;
} VIOSETTARGET;
typedef VIOSETTARGET *PVIOSETTARGET;

/* VIOMODEINFO's 64-bit form: IBM's packed layout to partial_length, ext_data_addr 8 bytes. */
#pragma pack(push, 1)
typedef struct _VIOMODEINFO64 {
    USHORT cb;
    UCHAR  fbType;
    UCHAR  color;
    USHORT col;
    USHORT row;
    USHORT hres;
    USHORT vres;
    UCHAR  fmt_ID;
    UCHAR  attrib;
    ULONG  buf_addr;
    ULONG  buf_length;
    ULONG  full_length;
    ULONG  partial_length;
    PCH    ext_data_addr;
} VIOMODEINFO64;
#pragma pack(pop)
typedef VIOMODEINFO64 *PVIOMODEINFO64;

/* VIOPHYSBUF's 64-bit form: pBuf and cb keep their meaning; pv is the flat address of the mapped buffer. */
typedef struct _VIOPHYSBUF64 {
    PBYTE pBuf;
    ULONG cb;
    PVOID pv;
} VIOPHYSBUF64;
typedef VIOPHYSBUF64 *PVIOPHYSBUF64;

/* VIOFONTINFO's 64-bit form: pbData a flat pointer. */
typedef struct _VIOFONTINFO64 {
    USHORT cb;
    USHORT type;
    USHORT cxCell;
    USHORT cyCell;
    PVOID  pbData;
    USHORT cbData;
} VIOFONTINFO64;
typedef VIOFONTINFO64 *PVIOFONTINFO64;

/* VIOCOLORREG's 64-bit form: colorregaddr a flat pointer. */
typedef struct _VIOCOLORREG64 {
    USHORT cb;
    USHORT type;
    USHORT firstcolorreg;
    USHORT numcolorregs;
    PCH    colorregaddr;
} VIOCOLORREG64;
typedef VIOCOLORREG64 *PVIOCOLORREG64;

OS2_64_ASSERT(sizeof(VIOMODEINFO64) == 38 && __builtin_offsetof(VIOMODEINFO64, fmt_ID) == 12 &&
              __builtin_offsetof(VIOMODEINFO64, buf_addr) == 14 && __builtin_offsetof(VIOMODEINFO64, partial_length) == 26 &&
              __builtin_offsetof(VIOMODEINFO64, ext_data_addr) == 30, "VIOMODEINFO64");
OS2_64_ASSERT(sizeof(VIOPHYSBUF64) == 24 && __builtin_offsetof(VIOPHYSBUF64, pv) == 16, "VIOPHYSBUF64");
OS2_64_ASSERT(sizeof(VIOFONTINFO64) == 24 && __builtin_offsetof(VIOFONTINFO64, pbData) == 8 &&
              __builtin_offsetof(VIOFONTINFO64, cbData) == 16, "VIOFONTINFO64");
OS2_64_ASSERT(sizeof(VIOCOLORREG64) == 16 && __builtin_offsetof(VIOCOLORREG64, colorregaddr) == 8, "VIOCOLORREG64");

APIRET VioCheckCharType(PUSHORT pType, USHORT usRow, USHORT usColumn, HVIO hvio);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET VioDeRegister(void);
APIRET VioEndPopUp(HVIO hvio);
APIRET VioGetAnsi(PUSHORT pfAnsi, HVIO hvio);
APIRET VioGetBuf(PPVOID ppLVB, PUSHORT pcbLVB, HVIO hvio);
APIRET VioGetConfig(USHORT usConfigId, PVIOCONFIGINFO pvioin, HVIO hvio);
APIRET VioGetCp(USHORT usReserved, PUSHORT pIdCodePage, HVIO hvio);
APIRET VioGetCurPos(PUSHORT pusRow, PUSHORT pusColumn, HVIO hvio);
APIRET VioGetCurType(PVIOCURSORINFO pvioCursorInfo, HVIO hvio);
APIRET VioGetFont(PVIOFONTINFO64 pviofi, HVIO hvio);
APIRET VioGetMode(PVIOMODEINFO64 pvioModeInfo, HVIO hvio);
APIRET VioGetPhysBuf(PVIOPHYSBUF64 pvioPhysBuf, USHORT usReserved);
APIRET VioGetState(PVOID pState, HVIO hvio);
APIRET VioGlobalReg(PSZ pszModName, PSZ pszEntryName, ULONG flFun1, ULONG flFun2, USHORT usReturn);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET VioModeUndo(USHORT usOwnerInd, USHORT usKillInd, USHORT usReserved);
APIRET VioModeWait(USHORT usReqType, PUSHORT pNotifyType, USHORT usReserved);
APIRET VioPopUp(PUSHORT pfWait, HVIO hvio);
APIRET VioPrtSc(HVIO hvio);
APIRET VioPrtScToggle(HVIO hvio);
APIRET VioReadCellStr(PCH pchCellStr, PUSHORT pcb, USHORT usRow, USHORT usColumn, HVIO hvio);
APIRET VioReadCharStr(PCH pchCellStr, PUSHORT pcb, USHORT usRow, USHORT usColumn, HVIO hvio);
APIRET VioRedrawSize(PULONG pcbRedraw);
APIRET VioRegister(PSZ pszModName, PSZ pszEntryName, ULONG flFun1, ULONG flFun2);
APIRET VioSavRedrawUndo(USHORT usOwnerInd, USHORT usKillInd, USHORT usReserved);
APIRET VioSavRedrawWait(USHORT usRedrawInd, PUSHORT pNotifyType, USHORT usReserved);
APIRET VioScrLock(USHORT fWait, PUCHAR pfNotLocked, HVIO hvio);
APIRET VioScrUnLock(HVIO hvio);
APIRET VioScrollDn(USHORT usTopRow, USHORT usLeftCol, USHORT usBotRow, USHORT usRightCol, USHORT cbLines, PBYTE pCell, HVIO hvio);
APIRET VioScrollLf(USHORT usTopRow, USHORT usLeftCol, USHORT usBotRow, USHORT usRightCol, USHORT cbCol, PBYTE pCell, HVIO hvio);
APIRET VioScrollRt(USHORT usTopRow, USHORT usLeftCol, USHORT usBotRow, USHORT usRightCol, USHORT cbCol, PBYTE pCell, HVIO hvio);
APIRET VioScrollUp(USHORT usTopRow, USHORT usLeftCol, USHORT usBotRow, USHORT usRightCol, USHORT cbLines, PBYTE pCell, HVIO hvio);
APIRET VioSetAnsi(USHORT fAnsi, HVIO hvio);
APIRET VioSetCp(USHORT usReserved, USHORT idCodePage, HVIO hvio);
APIRET VioSetCurPos(USHORT usRow, USHORT usColumn, HVIO hvio);
APIRET VioSetCurType(PVIOCURSORINFO pvioCursorInfo, HVIO hvio);
APIRET VioSetFont(PVIOFONTINFO64 pviofi, HVIO hvio);
APIRET VioSetMode(PVIOMODEINFO64 pvioModeInfo, HVIO hvio);
APIRET VioSetState(PVOID pState, HVIO hvio);
APIRET VioShowBuf(USHORT offLVB, USHORT cb, HVIO hvio);
APIRET VioWrtCellStr(PCH pchCellStr, USHORT cb, USHORT usRow, USHORT usColumn, HVIO hvio);
APIRET VioWrtCharStr(PCH pchStr, USHORT cb, USHORT usRow, USHORT usColumn, HVIO hvio);
APIRET VioWrtCharStrAtt(PCH pch, USHORT cb, USHORT usRow, USHORT usColumn, PBYTE pAttr, HVIO hvio);
APIRET VioWrtNAttr(PBYTE pAttr, USHORT cb, USHORT usRow, USHORT usColumn, HVIO hvio);
APIRET VioWrtNCell(PBYTE pCell, USHORT cb, USHORT usRow, USHORT usColumn, HVIO hvio);
APIRET VioWrtNChar(PCH pchChar, USHORT cb, USHORT usRow, USHORT usColumn, HVIO hvio);
APIRET VioWrtTTY(PCH pch, USHORT cb, HVIO hvio);
#endif

#if (defined(INCL_MOU))
#define MR_MOUGETNUMBUTTONS            0x00000001
#define MR_MOUGETNUMMICKEYS            0x00000002
#define MR_MOUGETDEVSTATUS             0x00000004
#define MR_MOUGETNUMQUEEL              0x00000008
#define MR_MOUREADEVENTQUE             0x00000010
#define MR_MOUGETSCALEFACT             0x00000020
#define MR_MOUGETEVENTMASK             0x00000040
#define MR_MOUSETSCALEFACT             0x00000080
#define MR_MOUSETEVENTMASK             0x00000100
#define MR_MOUOPEN                     0x00000800
#define MR_MOUCLOSE                    0x00001000
#define MR_MOUGETPTRSHAPE              0x00002000
#define MR_MOUSETPTRSHAPE              0x00004000
#define MR_MOUDRAWPTR                  0x00008000
#define MR_MOUREMOVEPTR                0x00010000
#define MR_MOUGETPTRPOS                0x00020000
#define MR_MOUSETPTRPOS                0x00040000
#define MR_MOUINITREAL                 0x00080000
#define MR_MOUSETDEVSTATUS             0x00100000
#define MHK_BUTTON1                    0x0001
#define MHK_BUTTON2                    0x0002
#define MHK_BUTTON3                    0x0004
#define MOUSE_QUEUEBUSY                0x0001
#define MOUSE_BLOCKREAD                0x0002
#define MOUSE_FLUSH                    0x0004
#define MOUSE_UNSUPPORTED_MODE         0x0008
#define MOUSE_DISABLED                 0x0100
#define MOUSE_MICKEYS                  0x0200
#define MOU_NOWAIT                     0x0000
#define MOU_WAIT                       0x0001
#define MOUSE_MOTION                   0x0001
#define MOUSE_MOTION_WITH_BN1_DOWN     0x0002
#define MOUSE_BN1_DOWN                 0x0004
#define MOUSE_MOTION_WITH_BN2_DOWN     0x0008
#define MOUSE_BN2_DOWN                 0x0010
#define MOUSE_MOTION_WITH_BN3_DOWN     0x0020
#define MOUSE_BN3_DOWN                 0x0040
#define MOU_NODRAW                     0x0001
#define MOU_DRAW                       0x0000
#define MOU_MICKEYS                    0x0002
#define MOU_PELS                       0x0000

typedef unsigned short HMOU;
typedef HMOU *PHMOU;
typedef struct _PTRLOC {
    USHORT row;
    USHORT col;
} PTRLOC;
typedef PTRLOC *PPTRLOC;
typedef struct _PTRSHAPE {
    USHORT cb;
    USHORT col;
    USHORT row;
    USHORT colHot;
    USHORT rowHot;
} PTRSHAPE;
typedef PTRSHAPE *PPTRSHAPE;
#pragma pack(push, 2)
typedef struct _MOUEVENTINFO {
    USHORT fs;
    ULONG time;
    SHORT row;
    SHORT col;
} MOUEVENTINFO;
#pragma pack(pop)
typedef MOUEVENTINFO *PMOUEVENTINFO;
typedef struct _MOUQUEINFO {
    USHORT cEvents;
    USHORT cmaxEvents;
} MOUQUEINFO;
typedef MOUQUEINFO *PMOUQUEINFO;
typedef struct _SCALEFACT {
    USHORT rowScale;
    USHORT colScale;
} SCALEFACT;
typedef SCALEFACT *PSCALEFACT;
typedef struct _NOPTRRECT {
    USHORT row;
    USHORT col;
    USHORT cRow;
    USHORT cCol;
} NOPTRRECT;
typedef NOPTRRECT *PNOPTRRECT;
typedef struct _THRESHOLD {
    USHORT Length;
    USHORT Level1;
    USHORT Lev1Mult;
    USHORT Level2;
    USHORT lev2Mult;
} THRESHOLD;
typedef THRESHOLD *PTHRESHOLD;

APIRET MouClose(HMOU hmou);
APIRET MouDeRegister(void);
APIRET MouDrawPtr(HMOU hmou);
APIRET MouFlushQue(HMOU hmou);
APIRET MouGetDevStatus(PUSHORT pfsDevStatus, HMOU hmou);
APIRET MouGetEventMask(PUSHORT pfsEvents, HMOU hmou);
APIRET MouGetNumButtons(PUSHORT pcButtons, HMOU hmou);
APIRET MouGetNumMickeys(PUSHORT pcMickeys, HMOU hmou);
APIRET MouGetNumQueEl(PMOUQUEINFO qmouqi, HMOU hmou);
APIRET MouGetPtrPos(PPTRLOC pmouLoc, HMOU hmou);
APIRET MouGetPtrShape(PBYTE pBuf, PPTRSHAPE pmoupsInfo, HMOU hmou);
APIRET MouGetScaleFact(PSCALEFACT pmouscFactors, HMOU hmou);
APIRET MouGetThreshold(PTHRESHOLD pthreshold, HMOU hmou);
APIRET MouInitReal(PSZ);
APIRET MouOpen(PSZ pszDvrName, PHMOU phmou);
APIRET MouReadEventQue(PMOUEVENTINFO pmouevEvent, PUSHORT pfWait, HMOU hmou);
APIRET MouRegister(PSZ pszModName, PSZ pszEntryName, ULONG flFuns);
APIRET MouRemovePtr(PNOPTRRECT pmourtRect, HMOU hmou);
APIRET MouSetDevStatus(PUSHORT pfsDevStatus, HMOU hmou);
APIRET MouSetEventMask(PUSHORT pfsEvents, HMOU hmou);
APIRET MouSetPtrPos(PPTRLOC pmouLoc, HMOU hmou);
APIRET MouSetPtrShape(PBYTE pBuf, PPTRSHAPE pmoupsInfo, HMOU hmou);
APIRET MouSetScaleFact(PSCALEFACT pmouscFactors, HMOU hmou);
APIRET MouSetThreshold(PTHRESHOLD pthreshold, HMOU hmou);
APIRET MouSynch(USHORT pszDvrName);
#endif

/* ---- 64-bit console entries IBM's bsesub.h does not declare ---- */
APIRET KbdFree(void);
APIRET KbdLoadInstance(void);
APIRET KbdShellInit(void);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET KbdSwitchFgnd(USHORT);
APIRET MouShellInit(void);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET VioFree(USHORT);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET VioQueryConsole(PVOID);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET VioShellInit(void);

/* Entries of the 64-bit range IBM declares in no Toolkit header (OS2_64BIT_ABI.md section 2, Contracts): the ANSI
 * interpreter's injection and key definition, and the pointer-draw module's name. ANSIPACKET is the packet IBM's
 * entries take with no header of their own: the bytes' address, a count, an action byte, a key word, in that order. */
typedef struct _ANSIPACKET {
    PCH    pBuf;
    UCHAR  cb;
    UCHAR  fAction;
    USHORT usKey;
} ANSIPACKET;
typedef ANSIPACKET *PANSIPACKET;
APIRET AnsiInject(PANSIPACKET pPacket);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET AnsiKeydef(PANSIPACKET pPacket);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET BvsGetPtrDrawName(USHORT usConfig, USHORT usKind, PSZ *ppszName);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */

#ifdef __cplusplus
}
#endif

#endif /* __BSESUB__ */
