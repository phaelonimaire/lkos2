/* SPDX-License-Identifier: MIT */
/*
 * bsedos.h - 64-bit OS/2: the base API (Dos*).
 *
 * Part of the 64-bit OS/2 headers (see os2def.h). IBM's constants, types and structures (OS/2 Toolkit 4.5 bsedos.h)
 * under IBM's INCL_ selection: IBM-named structures keep IBM's 32-bit layouts (pointer fields 4-byte types,
 * LONGLONG fields 4-aligned); their 64-bit forms take the 64 suffix. The prototypes are the 64-bit forms, the entries
 * of DOSCALLS's 64-bit range (OS2_64BIT_ABI.md section 2); a function with no entry there is not declared.
 * Not a finalized specification: any of it may change.
 */
#ifndef __BSEDOS__
#define __BSEDOS__

#include <os2def.h>
#include <bsexcpt.h>

#ifdef __cplusplus
extern "C" {
#endif

#define INCL_DOSINCLUDED

#if (defined(INCL_DOS))
#define INCL_DOSPROCESS
#define INCL_DOSFILEMGR
#define INCL_DOSMEMMGR
#define INCL_DOSSEMAPHORES
#define INCL_DOSDATETIME
#define INCL_DOSMODULEMGR
#define INCL_DOSRESOURCES
#define INCL_DOSNLS
#define INCL_DOSEXCEPTIONS
#define INCL_DOSMISC
#define INCL_DOSMONITORS
#define INCL_DOSQUEUES
#define INCL_DOSSESMGR
#define INCL_DOSDEVICES
#define INCL_DOSNMPIPES
#define INCL_DOSPROFILE
#define INCL_DOSMVDM
#endif

#if (defined(INCL_ERRORS))
#define INCL_DOSERRORS
#endif

#if ((defined(INCL_DOSPROCESS) || !defined(INCL_NOCOMMON)))
#define EXIT_THREAD                    0
#define EXIT_PROCESS                   1

APIRET DosBeep(ULONG freq, ULONG dur);
VOID DosExit(ULONG action, ULONG result);
#endif

#if (defined(INCL_DOSPROCESS))
#include <bsetib.h>
#define DosCwait                       DosWaitChild
#define DosSetPrty                     DosSetPriority
#define PT_FULLSCREEN                  0
#define PT_REALMODE                    1
#define PT_WINDOWABLEVIO               2
#define PT_PM                          3
#define PT_DETACHED                    4
#define PS_EXITLIST                    1
#define DCWA_PROCESS                   0
#define DCWA_PROCESSTREE               1
#define DCWW_WAIT                      0
#define DCWW_NOWAIT                    1
#define CREATE_READY                   0
#define CREATE_SUSPENDED               1
#define STACK_SPARSE                   0
#define STACK_COMMITTED                2
#define AFNTY_THREAD                   0
#define AFNTY_SYSTEM                   1
#if (!defined(DBG_INCL_DOSDEBUG))
#define DBG_C_Null                     0
#define DBG_C_ReadMem                  1
#define DBG_C_ReadMem_I                1
#define DBG_C_ReadMem_D                2
#define DBG_C_ReadReg                  3
#define DBG_C_WriteMem                 4
#define DBG_C_WriteMem_I               4
#define DBG_C_WriteMem_D               5
#define DBG_C_WriteReg                 6
#define DBG_C_Go                       7
#define DBG_C_Term                     8
#define DBG_C_SStep                    9
#define DBG_C_Stop                     10
#define DBG_C_Freeze                   11
#define DBG_C_Resume                   12
#define DBG_C_NumToAddr                13
#define DBG_C_ReadCoRegs               14
#define DBG_C_WriteCoRegs              15
#define DBG_C_ThrdStat                 17
#define DBG_C_MapROAlias               18
#define DBG_C_MapRWAlias               19
#define DBG_C_UnMapAlias               20
#define DBG_C_Connect                  21
#define DBG_C_ReadMemBuf               22
#define DBG_C_WriteMemBuf              23
#define DBG_C_SetWatch                 24
#define DBG_C_ClearWatch               25
#define DBG_C_RangeStep                26
#define DBG_C_Continue                 27
#define DBG_C_AddrToObject             28
#define DBG_C_XchgOpcode               29
#define DBG_C_LinToSel                 30
#define DBG_C_SelToLin                 31
#define DBG_C_RegisterSemList          32
#define DBG_C_Attach                   33
#define DBG_C_Detach                   34
#define DBG_C_RegDebug                 35
#define DBG_C_QueryDebug               36
#define JIT_REG_INHERIT                0x00010000
#define JIT_REG_NOINHERIT              0x00020000
#define JIT_REG_DETACH                 0x00030000
#define JIT_REG_FG                     0x00040000
#define DBGQ_JIT_GLOBAL                0x10000000
#define DBGQ_JIT_PERPROC               0x20000000
#define DBG_N_Success                  0
#define DBG_N_Error                    -1
#define DBG_N_ProcTerm                 -6
#define DBG_N_Exception                -7
#define DBG_N_ModuleLoad               -8
#define DBG_N_CoError                  -9
#define DBG_N_ThreadTerm               -10
#define DBG_N_AsyncStop                -11
#define DBG_N_NewProc                  -12
#define DBG_N_AliasFree                -13
#define DBG_N_Watchpoint               -14
#define DBG_N_ThreadCreate             -15
#define DBG_N_ModuleFree               -16
#define DBG_N_RangeStep                -17
#define DBG_D_Thawed                   0
#define DBG_D_Frozen                   1
#define DBG_T_Runnable                 0
#define DBG_T_Suspended                1
#define DBG_T_Blocked                  2
#define DBG_T_CritSec                  3
#define DBG_CO_387                     1
#define DBG_LEN_387                    108
#define DBG_L_386                      1
#define DBG_W_Global                   0x00000001
#define DBG_W_Local                    0x00000002
#define DBG_W_Execute                  0x00010000
#define DBG_W_Write                    0x00020000
#define DBG_W_ReadWrite                0x00030000
#define DBG_O_OBJMTE                   0x10000000
#define DBG_X_PRE_FIRST_CHANCE         0x00000000
#define DBG_X_FIRST_CHANCE             0x00000001
#define DBG_X_LAST_CHANCE              0x00000002
#define DBG_X_STACK_INVALID            0x00000003
#endif
#define TC_EXIT                        0
#define TC_HARDERROR                   1
#define TC_TRAP                        2
#define TC_KILLPROCESS                 3
#define TC_EXCEPTION                   4
#define EXLST_ADD                      1
#define EXLST_REMOVE                   2
#define EXLST_EXIT                     3
#define EXEC_SYNC                      0
#define EXEC_ASYNC                     1
#define EXEC_ASYNCRESULT               2
#define EXEC_TRACE                     3
#define EXEC_BACKGROUND                4
#define EXEC_LOAD                      5
#define EXEC_ASYNCRESULTDB             6
#define PRTYS_PROCESS                  0
#define PRTYS_PROCESSTREE              1
#define PRTYS_THREAD                   2
#define PRTYC_NOCHANGE                 0
#define PRTYC_IDLETIME                 1
#define PRTYC_REGULAR                  2
#define PRTYC_TIMECRITICAL             3
#define PRTYC_FOREGROUNDSERVER         4
#define PRTYD_MINIMUM                  -31
#define PRTYD_MAXIMUM                  31
#define DKP_PROCESSTREE                0
#define DKP_PROCESS                    1

typedef struct { uint32_t p; } PFNTHREAD;   /* a 32-bit procedure: IBM's 4-byte type */
typedef VOID (APIENTRY FNTHREAD64)(ULONG_PTR);
typedef FNTHREAD64 *PFNTHREAD64;
typedef struct _THREADCREATE {
    ULONG cbSize;
    PVOID32 pTid;
    PFNTHREAD pfnStart;
    ULONG lParam;
    ULONG lFlag;
    PBYTE32 pStack;
    ULONG cbStack;
} THREADCREATE;
typedef THREADCREATE *PTHREADCREATE;
/* The 64-bit form (OS2_64BIT_ABI.md section 2): the pointers 8 bytes, the thread function a 64-bit one, its
 * parameter pointer-wide. */
typedef struct _THREADCREATE64 {
    ULONG cbSize;
    PTID pTid;
    PFNTHREAD64 pfnStart;
    ULONG_PTR lParam;
    ULONG lFlag;
    PBYTE pStack;
    ULONG cbStack;
} THREADCREATE64;
typedef THREADCREATE64 *PTHREADCREATE64;
typedef struct _RESULTCODES {
    ULONG codeTerminate;
    ULONG codeResult;
} RESULTCODES;
typedef RESULTCODES *PRESULTCODES;
typedef struct _MPAFFINITY {
    ULONG mask[2];
} MPAFFINITY;
typedef MPAFFINITY *PMPAFFINITY;
#if (!defined(DBG_INCL_DOSDEBUG))
typedef struct _uDB {
    ULONG Pid;
    ULONG Tid;
    LONG Cmd;
    LONG Value;
    ULONG Addr;
    ULONG Buffer;
    ULONG Len;
    ULONG Index;
    ULONG MTE;
    ULONG EAX;
    ULONG ECX;
    ULONG EDX;
    ULONG EBX;
    ULONG ESP;
    ULONG EBP;
    ULONG ESI;
    ULONG EDI;
    ULONG EFlags;
    ULONG EIP;
    ULONG CSLim;
    ULONG CSBase;
    UCHAR CSAcc;
    UCHAR CSAtr;
    USHORT CS;
    ULONG DSLim;
    ULONG DSBase;
    UCHAR DSAcc;
    UCHAR DSAtr;
    USHORT DS;
    ULONG ESLim;
    ULONG ESBase;
    UCHAR ESAcc;
    UCHAR ESAtr;
    USHORT ES;
    ULONG FSLim;
    ULONG FSBase;
    UCHAR FSAcc;
    UCHAR FSAtr;
    USHORT FS;
    ULONG GSLim;
    ULONG GSBase;
    UCHAR GSAcc;
    UCHAR GSAtr;
    USHORT GS;
    ULONG SSLim;
    ULONG SSBase;
    UCHAR SSAcc;
    UCHAR SSAtr;
    USHORT SS;
} uDB_t;
typedef struct _TStat {
    UCHAR DbgState;
    UCHAR TState;
    USHORT TPriority;
} TStat_t;
#define DBG_INCL_DOSDEBUG
#endif
typedef struct { uint32_t p; } PFNEXITLIST;   /* a 32-bit procedure: IBM's 4-byte type */
typedef VOID (APIENTRY FNEXITLIST64)(ULONG);
typedef FNEXITLIST64 *PFNEXITLIST64;

APIRET DosAllocThreadLocalMemory(ULONG cb, PULONG* p);
APIRET DosCreateThread(PTID ptid, PFNTHREAD64 pfn, ULONG_PTR param, ULONG flag, ULONG cbStack);
APIRET DosCreateThread2(PTHREADCREATE64 ptc);
APIRET DosDebug(PVOID pdbgbuf);   /* a 64-bit debuggee: deferred (OS2_64BIT_ABI.md section 7) */
APIRET DosEnterCritSec(void);
APIRET DosExecPgm(PCHAR pObjname, LONG cbObjname, ULONG execFlag, PSZ pArg, PSZ pEnv, PRESULTCODES pRes, PSZ pName);
APIRET DosExitCritSec(void);
APIRET DosExitList(ULONG ordercode, PFNEXITLIST64 pfn);
APIRET DosFreeThreadLocalMemory(ULONG* p);
APIRET DosGetInfoBlocks(PTIB64* pptib, PPIB64* pppib);
APIRET DosKillProcess(ULONG action, PID pid);
APIRET DosKillThread(TID tid);
APIRET DosQueryThreadAffinity(ULONG scope, PULONG mask);
APIRET DosResumeThread(TID tid);
APIRET DosSetPriority(ULONG scope, ULONG ulClass, LONG delta, ULONG PorTid);
APIRET DosSleep(ULONG msec);
APIRET DosSuspendThread(TID tid);
APIRET DosWaitChild(ULONG action, ULONG option, PRESULTCODES pres, PPID ppid, PID pid);
APIRET DosWaitThread(PTID ptid, ULONG option);
#endif

#if (!defined(INCL_SAADEFS))
#define CCHMAXPATH                     260
#define CCHMAXPATHCOMP                 256
#endif

#if ((defined(INCL_DOSFILEMGR) || !defined(INCL_NOCOMMON)))
#define FILE_BEGIN                     0x0000
#define FILE_CURRENT                   0x0001
#define FILE_END                       0x0002
#define FILE_SECTOR                    0x8000
#define LISTIO_READ                    0x0004
#define LISTIO_WRITE                   0x0008
#define LISTIO_ORDERED                 0x0001
#define LISTIO_UNORDERED               0x0002
#define HDIR_SYSTEM                    1
#define HDIR_CREATE                    (-1)
#define DCPY_EXISTING                  0x0001
#define DCPY_APPEND                    0x0002
#define DCPY_FAILEAS                   0x0004
#define FILE_NORMAL                    0x0000
#define FILE_READONLY                  0x0001
#define FILE_HIDDEN                    0x0002
#define FILE_SYSTEM                    0x0004
#define FILE_DIRECTORY                 0x0010
#define FILE_ARCHIVED                  0x0020
#define FILE_IGNORE                    0x10000
#define MUST_HAVE_READONLY             ( (FILE_READONLY << 8) | FILE_READONLY )
#define MUST_HAVE_HIDDEN               ( (FILE_HIDDEN << 8) | FILE_HIDDEN )
#define MUST_HAVE_SYSTEM               ( (FILE_SYSTEM << 8) | FILE_SYSTEM )
#define MUST_HAVE_DIRECTORY            ( (FILE_DIRECTORY << 8) | FILE_DIRECTORY )
#define MUST_HAVE_ARCHIVED             ( (FILE_ARCHIVED << 8) | FILE_ARCHIVED )
#define FILE_EXISTED                   0x0001
#define FILE_CREATED                   0x0002
#define FILE_TRUNCATED                 0x0003
#define FILE_OPEN                      0x0001
#define FILE_TRUNCATE                  0x0002
#define FILE_CREATE                    0x0010
#define OPEN_ACTION_FAIL_IF_EXISTS     0x0000
#define OPEN_ACTION_OPEN_IF_EXISTS     0x0001
#define OPEN_ACTION_REPLACE_IF_EXISTS  0x0002
#define OPEN_ACTION_FAIL_IF_NEW        0x0000
#define OPEN_ACTION_CREATE_IF_NEW      0x0010
#define OPEN_ACCESS_READONLY           0x0000
#define OPEN_ACCESS_WRITEONLY          0x0001
#define OPEN_ACCESS_READWRITE          0x0002
#define OPEN_SHARE_DENYREADWRITE       0x0010
#define OPEN_SHARE_DENYWRITE           0x0020
#define OPEN_SHARE_DENYREAD            0x0030
#define OPEN_SHARE_DENYNONE            0x0040
#define OPEN_FLAGS_NOINHERIT           0x0080
#define OPEN_FLAGS_NO_LOCALITY         0x0000
#define OPEN_FLAGS_SEQUENTIAL          0x0100
#define OPEN_FLAGS_RANDOM              0x0200
#define OPEN_FLAGS_RANDOMSEQUENTIAL    0x0300
#define OPEN_FLAGS_NO_CACHE            0x1000
#define OPEN_FLAGS_FAIL_ON_ERROR       0x2000
#define OPEN_FLAGS_WRITE_THROUGH       0x4000
#define OPEN_FLAGS_DASD                0x8000
#define OPEN_FLAGS_NONSPOOLED          0x00040000
#define OPEN_SHARE_DENYLEGACY          0x10000000
#define OPEN_FLAGS_PROTECTED_HANDLE    0x40000000
#define SEARCH_PATH                    0x0000
#define SEARCH_CUR_DIRECTORY           0x0001
#define SEARCH_ENVIRONMENT             0x0002
#define SEARCH_IGNORENETERRS           0x0004
#define FIL_STANDARD                   1
#define FIL_QUERYEASIZE                2
#define FIL_QUERYEASFROMLIST           3
#define FIL_QUERYALLEAS                4   /* DosFindFirst level 4: every EA (DDK bsedos16.h; no Toolkit 4.5 header) */
#define FIL_STANDARDL                  11
#define FIL_QUERYEASIZEL               12
#define FIL_QUERYEASFROMLISTL          13
#define FIL_QUERYFULLNAME              5
#define FS_ATTACH                      0
#define FS_DETACH                      1
#define FS_SPOOLATTACH                 2
#define FS_SPOOLDETACH                 3
#define FSCTL_HANDLE                   1
#define FSCTL_PATHNAME                 2
#define FSCTL_FSDNAME                  3
#define FSCTL_ERROR_INFO               1
#define FSCTL_MAX_EASIZE               2
#define FSCTL_GET_NEXT_ROUTE_NAME      3
#define FSCTL_DAEMON_QUERY             4
#define FSCTL_QUERY_COMPLETE           0x0000
#define FSCTL_QUERY_AGAIN              0x0001
#define FSAIL_QUERYNAME                1
#define FSAIL_DEVNUMBER                2
#define FSAIL_DRVNUMBER                3
#define FSAT_CHARDEV                   1
#define FSAT_PSEUDODEV                 2
#define FSAT_LOCALDRV                  3
#define FSAT_REMOTEDRV                 4
#define FSIL_ALLOC                     1
#define FSIL_VOLSER                    2
#define FHT_DISKFILE                   0x0000
#define FHT_CHRDEV                     0x0001
#define FHT_PIPE                       0x0002
#define FHB_DSKREMOTE                  0x8000
#define FHB_CHRDEVREMOTE               0x8000
#define FHB_PIPEREMOTE                 0x8000
#define HANDTYPE_FILE                  0x0000
#define HANDTYPE_DEVICE                0x0001
#define HANDTYPE_PIPE                  0x0002
#define HANDTYPE_PROTECTED             0x4000
#define HANDTYPE_NETWORK               0x8000
#if (!defined(INCL_SAADEFS))
#define FEA_NEEDEA                     0x80
#define EAT_BINARY                     0xFFFE
#define EAT_ASCII                      0xFFFD
#define EAT_BITMAP                     0xFFFB
#define EAT_METAFILE                   0xFFFA
#define EAT_ICON                       0xFFF9
#define EAT_EA                         0xFFEE
#define EAT_MVMT                       0xFFDF
#define EAT_MVST                       0xFFDE
#define EAT_ASN1                       0xFFDD
#endif
#define DosOpen2                       DosOpen
#define DosFindFirst2                  DosFindFirst
#define DosQFHandState                 DosQueryFHState
#define DosProtectQFHandState          DosProtectQueryFHState
#define DosSetFHandState               DosSetFHState
#define DosProtectSetFHandState        DosProtectSetFHState
#define DosQHandType                   DosQueryHType
#define DosQFSAttach                   DosQueryFSAttach
#define DosNewSize                     DosSetFileSize
#define DosProtectNewSize              DosProtectSetFileSize
#define DosBufReset                    DosResetBuffer
#define DosChgFilePtr                  DosSetFilePtr
#define DosProtectChgFilePtr           DosProtectSetFilePtr
/* IBM's large-file names: one 64-bit entry each, the large-file signature under the plain name (section 2) */
#define DosOpenL                       DosOpen
#define DosSetFilePtrL                 DosSetFilePtr
#define DosSetFileSizeL                DosSetFileSize
#define DosSetFileLocksL               DosSetFileLocks
#define DosProtectOpenL                DosProtectOpen
#define DosProtectSetFilePtrL          DosProtectSetFilePtr
#define DosProtectSetFileSizeL         DosProtectSetFileSize
#define DosProtectSetFileLocksL        DosProtectSetFileLocks
#define DosListIOL                     DosListIO
#define DosMkDir                       DosCreateDir
#define DosMkDir2                      DosCreateDir
#define DosRmDir                       DosDeleteDir
#define DosSelectDisk                  DosSetDefaultDisk
#define DosQCurDisk                    DosQueryCurrentDisk
#define DosChDir                       DosSetCurrentDir
#define DosQCurDir                     DosQueryCurrentDir
#define DosQFSInfo                     DosQueryFSInfo
#define DosQVerify                     DosQueryVerify
#define DosQFileInfo                   DosQueryFileInfo
#define DosProtectQFileInfo            DosProtectQueryFileInfo
#define DosQPathInfo                   DosQueryPathInfo
#define DSPI_WRTTHRU                   0x10
#define ENUMEA_LEVEL_NO_VALUE          1
#define ENUMEA_REFTYPE_FHANDLE         0
#define ENUMEA_REFTYPE_PATH            1
#define ENUMEA_REFTYPE_MAX             ENUMEA_REFTYPE_PATH

typedef struct _EASIZEBUF {
    USHORT cbMaxEASize;
    ULONG cbMaxEAListSize;
} EASIZEBUF;
typedef EASIZEBUF *PEASIZEBUF;
typedef struct _ROUTENAMEBUF {
    ULONG hRouteHandle;
    UCHAR szRouteName;
} ROUTENAMEBUF;
typedef ROUTENAMEBUF *PROUTENAMEBUF;
typedef struct _FSDTHREAD {
    USHORT usFunc;
    USHORT usStackSize;
    ULONG ulPriorityClass;
    LONG lPriorityLevel;
} FSDTHREAD;
typedef struct _FSDDAEMON {
    USHORT usNumThreads;
    USHORT usMoreFlag;
    USHORT usCallInstance;
    FSDTHREAD tdThrds[16];
} FSDDAEMON;
typedef struct _FSQBUFFER {
    USHORT iType;
    USHORT cbName;
    UCHAR szName[1];
    USHORT cbFSDName;
    UCHAR szFSDName[1];
    USHORT cbFSAData;
    UCHAR rgFSAData[1];
} FSQBUFFER;
typedef FSQBUFFER *PFSQBUFFER;
typedef struct _FSQBUFFER2 {
    USHORT iType;
    USHORT cbName;
    USHORT cbFSDName;
    USHORT cbFSAData;
    UCHAR szName[1];
    UCHAR szFSDName[1];
    UCHAR rgFSAData[1];
} FSQBUFFER2;
typedef FSQBUFFER2 *PFSQBUFFER2;
typedef struct _SPOOLATTACH {
    USHORT hNmPipe;
    ULONG ulKey;
} SPOOLATTACH;
typedef SPOOLATTACH *PSPOOLATTACH;
#if (!defined(INCL_SAADEFS))
typedef struct _FTIME {
    USHORT twosecs : 5;
    USHORT minutes : 6;
    USHORT hours : 5;
} FTIME;
typedef FTIME *PFTIME;
typedef struct _FDATE {
    USHORT day : 5;
    USHORT month : 4;
    USHORT year : 7;
} FDATE;
typedef FDATE *PFDATE;
#endif
typedef struct _VOLUMELABEL {
    BYTE cch;
    CHAR szVolLabel[12];
} VOLUMELABEL;
typedef VOLUMELABEL *PVOLUMELABEL;
typedef struct _FSINFO {
    FDATE fdateCreation;
    FTIME ftimeCreation;
    VOLUMELABEL vol;
} FSINFO;
typedef FSINFO *PFSINFO;
typedef struct _FILELOCK {
    LONG lOffset;
    LONG lRange;
} FILELOCK;
typedef FILELOCK *PFILELOCK;
typedef struct _FILELOCKL {
    LONGLONG4 lOffset;
    LONGLONG4 lRange;
} FILELOCKL;
typedef FILELOCKL *PFILELOCKL;
#if (!defined(__HEV__))
typedef ULONG HEV;
typedef HEV *PHEV;
#define __HEV__
#endif
typedef ULONG FHLOCK;
typedef PULONG PFHLOCK;
#if (!defined(INCL_SAADEFS))
typedef struct _FILEFINDBUF {
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    ULONG cbFile;
    ULONG cbFileAlloc;
    USHORT attrFile;
    UCHAR cchName;
    CHAR achName[CCHMAXPATHCOMP];
} FILEFINDBUF;
typedef FILEFINDBUF *PFILEFINDBUF;
#pragma pack(push, 2)
typedef struct _FILEFINDBUF2 {
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    ULONG cbFile;
    ULONG cbFileAlloc;
    USHORT attrFile;
    ULONG cbList;
    UCHAR cchName;
    CHAR achName[CCHMAXPATHCOMP];
} FILEFINDBUF2;
#pragma pack(pop)
typedef FILEFINDBUF2 *PFILEFINDBUF2;
#pragma pack(push, 2)
typedef struct _FILEFINDBUF3 {
    ULONG oNextEntryOffset;
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    ULONG cbFile;
    ULONG cbFileAlloc;
    ULONG attrFile;
    UCHAR cchName;
    CHAR achName[CCHMAXPATHCOMP];
} FILEFINDBUF3;
#pragma pack(pop)
typedef FILEFINDBUF3 *PFILEFINDBUF3;
#pragma pack(push, 2)
typedef struct _FILEFINDBUF4 {
    ULONG oNextEntryOffset;
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    ULONG cbFile;
    ULONG cbFileAlloc;
    ULONG attrFile;
    ULONG cbList;
    UCHAR cchName;
    CHAR achName[CCHMAXPATHCOMP];
} FILEFINDBUF4;
#pragma pack(pop)
typedef FILEFINDBUF4 *PFILEFINDBUF4;
#pragma pack(push, 2)
typedef struct _FILEFINDBUF3L {
    ULONG oNextEntryOffset;
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    LONGLONG4 cbFile;
    LONGLONG4 cbFileAlloc;
    ULONG attrFile;
    UCHAR cchName;
    CHAR achName[CCHMAXPATHCOMP];
} FILEFINDBUF3L;
#pragma pack(pop)
typedef FILEFINDBUF3L *PFILEFINDBUF3L;
#pragma pack(push, 2)
typedef struct _FILEFINDBUF4L {
    ULONG oNextEntryOffset;
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    LONGLONG4 cbFile;
    LONGLONG4 cbFileAlloc;
    ULONG attrFile;
    ULONG cbList;
    UCHAR cchName;
    CHAR achName[CCHMAXPATHCOMP];
} FILEFINDBUF4L;
#pragma pack(pop)
typedef FILEFINDBUF4L *PFILEFINDBUF4L;
#pragma pack(push, 2)
typedef struct _GEA {
    BYTE cbName;
    CHAR szName[1];
} GEA;
#pragma pack(pop)
typedef GEA *PGEA;
#pragma pack(push, 2)
typedef struct _GEALIST {
    ULONG cbList;
    GEA list[1];
} GEALIST;
#pragma pack(pop)
typedef GEALIST *PGEALIST;
#pragma pack(push, 2)
typedef struct _FEA {
    BYTE fEA;
    BYTE cbName;
    USHORT cbValue;
} FEA;
#pragma pack(pop)
typedef FEA *PFEA;
#pragma pack(push, 2)
typedef struct _FEALIST {
    ULONG cbList;
    FEA list[1];
} FEALIST;
#pragma pack(pop)
typedef FEALIST *PFEALIST;
#pragma pack(push, 2)
typedef struct _EAOP {
    PVOID32 fpGEAList;
    PVOID32 fpFEAList;
    ULONG oError;
} EAOP;
#pragma pack(pop)
typedef EAOP *PEAOP;
#pragma pack(push, 1)
typedef struct _FEA2 {
    ULONG oNextEntryOffset;
    BYTE fEA;
    BYTE cbName;
    USHORT cbValue;
    CHAR szName[1];
} FEA2;
#pragma pack(pop)
typedef FEA2 *PFEA2;
#pragma pack(push, 1)
typedef struct _FEA2LIST {
    ULONG cbList;
    FEA2 list[1];
} FEA2LIST;
#pragma pack(pop)
typedef FEA2LIST *PFEA2LIST;
#pragma pack(push, 1)
typedef struct _GEA2 {
    ULONG oNextEntryOffset;
    BYTE cbName;
    CHAR szName[1];
} GEA2;
#pragma pack(pop)
typedef GEA2 *PGEA2;
#pragma pack(push, 1)
typedef struct _GEA2LIST {
    ULONG cbList;
    GEA2 list[1];
} GEA2LIST;
#pragma pack(pop)
typedef GEA2LIST *PGEA2LIST;
#pragma pack(push, 1)
typedef struct _EAOP2 {
    PVOID32 fpGEA2List;
    PVOID32 fpFEA2List;
    ULONG oError;
} EAOP2;
#pragma pack(pop)
typedef EAOP2 *PEAOP2;
/* The 64-bit form (OS2_64BIT_ABI.md section 2): the two list pointers 8 bytes. */
#pragma pack(push, 1)
typedef struct _EAOP264 {
    PGEA2LIST fpGEA2List;
    PFEA2LIST fpFEA2List;
    ULONG oError;
} EAOP264;
#pragma pack(pop)
typedef EAOP264 *PEAOP264;
#endif
typedef struct _LISTIO_CB {
    HFILE hFile;
    ULONG CmdFlag;
    LONG Offset;
    PVOID32 pBuffer;
    ULONG NumBytes;
    ULONG Actual;
    ULONG RetCode;
    ULONG Reserved;
    ULONG Reserved2[3];
    ULONG Reserved3[2];
} LISTIO;
typedef LISTIO *PLISTIO;
typedef struct _LISTIO_CBL {
    HFILE hFile;
    ULONG CmdFlag;
    LONGLONG4 Offset;
    PVOID32 pBuffer;
    ULONG NumBytes;
    ULONG Actual;
    ULONG RetCode;
    ULONG Reserved;
    ULONG Reserved2[3];
    ULONG Reserved3[2];
} LISTIOL;
typedef LISTIOL *PLISTIOL;
/* The 64-bit form (OS2_64BIT_ABI.md section 2): LISTIOL's fields, the buffer pointer 8 bytes. */
typedef struct _LISTIO_CB64 {
    HFILE hFile;
    ULONG CmdFlag;
    LONGLONG Offset;
    PVOID pBuffer;
    ULONG NumBytes;
    ULONG Actual;
    ULONG RetCode;
    ULONG Reserved;
    ULONG Reserved2[3];
    ULONG Reserved3[2];
} LISTIO64;
typedef LISTIO64 *PLISTIO64;
typedef struct _FILESTATUS {
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    ULONG cbFile;
    ULONG cbFileAlloc;
    USHORT attrFile;
} FILESTATUS;
typedef FILESTATUS *PFILESTATUS;
typedef struct _FILESTATUS2 {
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    ULONG cbFile;
    ULONG cbFileAlloc;
    USHORT attrFile;
    ULONG cbList;
} FILESTATUS2;
typedef FILESTATUS2 *PFILESTATUS2;
typedef struct _FILESTATUS3 {
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    ULONG cbFile;
    ULONG cbFileAlloc;
    ULONG attrFile;
} FILESTATUS3;
typedef FILESTATUS3 *PFILESTATUS3;
typedef struct _FILESTATUS4 {
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    ULONG cbFile;
    ULONG cbFileAlloc;
    ULONG attrFile;
    ULONG cbList;
} FILESTATUS4;
typedef FILESTATUS4 *PFILESTATUS4;
typedef struct _FILESTATUS3L {
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    LONGLONG4 cbFile;
    LONGLONG4 cbFileAlloc;
    ULONG attrFile;
} FILESTATUS3L;
typedef FILESTATUS3L *PFILESTATUS3L;
typedef struct _FILESTATUS4L {
    FDATE fdateCreation;
    FTIME ftimeCreation;
    FDATE fdateLastAccess;
    FTIME ftimeLastAccess;
    FDATE fdateLastWrite;
    FTIME ftimeLastWrite;
    LONGLONG4 cbFile;
    LONGLONG4 cbFileAlloc;
    ULONG attrFile;
    ULONG cbList;
} FILESTATUS4L;
typedef FILESTATUS4L *PFILESTATUS4L;
typedef struct _FSALLOCATE {
    ULONG idFileSystem;
    ULONG cSectorUnit;
    ULONG cUnit;
    ULONG cUnitAvail;
    USHORT cbSector;
} FSALLOCATE;
typedef FSALLOCATE *PFSALLOCATE;
typedef LHANDLE HDIR;
typedef HDIR *PHDIR;
#pragma pack(push, 1)
typedef struct _DENA1 {
    UCHAR reserved;
    UCHAR cbName;
    USHORT cbValue;
    UCHAR szName[1];
} DENA1;
#pragma pack(pop)
typedef DENA1 *PDENA1;
typedef FEA2 DENA2;
typedef PFEA2 PDENA2;

APIRET DosCancelLockRequest(HFILE hFile, PFILELOCKL pflLock);
APIRET DosClose(HFILE hFile);
APIRET DosCopy(PSZ pszOld, PSZ pszNew, ULONG option);
APIRET DosCreateDir(PSZ pszDirName, PEAOP264 peaop2);
APIRET DosDelete(PSZ pszFile);
APIRET DosDeleteDir(PSZ pszDir);
APIRET DosDupHandle(HFILE hFile, PHFILE pHfile);
APIRET DosEditName(ULONG metalevel, PSZ pszSource, PSZ pszEdit, PBYTE pszTarget, ULONG cbTarget);
APIRET DosEnumAttribute(ULONG ulRefType, PVOID pvFile, ULONG ulEntry, PVOID pvBuf, ULONG cbBuf, PULONG pulCount, ULONG ulInfoLevel);
APIRET DosFSAttach(PSZ pszDevice, PSZ pszFilesystem, PVOID pData, ULONG cbData, ULONG flag);
APIRET DosFSCtl(PVOID pData, ULONG cbData, PULONG pcbData, PVOID pParms, ULONG cbParms, PULONG pcbParms, ULONG function, PSZ pszRoute, HFILE hFile, ULONG method);
APIRET DosFindClose(HDIR hDir);
APIRET DosFindFirst(PSZ pszFileSpec, PHDIR phdir, ULONG flAttribute, PVOID pfindbuf, ULONG cbBuf, PULONG pcFileNames, ULONG ulInfoLevel);
APIRET DosFindNext(HDIR hDir, PVOID pfindbuf, ULONG cbfindbuf, PULONG pcFilenames);
APIRET DosForceDelete(PSZ pszFile);
APIRET DosListIO(ULONG ulCmdMode, ULONG ulNumentries, PLISTIO64 pListIO);
APIRET DosMove(PSZ pszOld, PSZ pszNew);
APIRET DosOpen(PSZ pszFileName, PHFILE pHf, PULONG pulAction, LONGLONG cbFile, ULONG ulAttribute, ULONG fsOpenFlags, ULONG fsOpenMode, PEAOP264 peaop2);
APIRET DosProtectClose(HFILE hFile, FHLOCK fhFileHandleLockID);
APIRET DosProtectEnumAttribute(ULONG ulRefType, PVOID pvFile, ULONG ulEntry, PVOID pvBuf, ULONG cbBuf, PULONG pulCount, ULONG ulInfoLevel, FHLOCK fhFileHandleLockID);
APIRET DosProtectOpen(PSZ pszFileName, PHFILE phf, PULONG pulAction, LONGLONG cbFile, ULONG ulAttribute, ULONG fsOpenFlags, ULONG fsOpenMode, PEAOP264 peaop2, PFHLOCK pfhFileHandleLockID);
APIRET DosProtectQueryFHState(HFILE hFile, PULONG pMode, FHLOCK fhFileHandleLockID);
APIRET DosProtectQueryFileInfo(HFILE hf, ULONG ulInfoLevel, PVOID pInfo, ULONG cbInfoBuf, FHLOCK fhFileHandleLockID);
APIRET DosProtectRead(HFILE hFile, PVOID pBuffer, ULONGLONG cbRead, PULONGLONG pcbActual, FHLOCK fhFileHandleLockID);
APIRET DosProtectSetFHState(HFILE hFile, ULONG mode, FHLOCK fhFileHandleLockID);
APIRET DosProtectSetFileInfo(HFILE hf, ULONG ulInfoLevel, PVOID pInfoBuf, ULONG cbInfoBuf, FHLOCK fhFileHandleLockID);
APIRET DosProtectSetFileLocks(HFILE hFile, PFILELOCKL pflUnlock, PFILELOCKL pflLock, ULONG timeout, ULONG flags, FHLOCK fhFileHandleLockID);
APIRET DosProtectSetFilePtr(HFILE hFile, LONGLONG ib, ULONG method, PLONGLONG ibActual, FHLOCK fhFileHandleLockID);
APIRET DosProtectSetFileSize(HFILE hFile, LONGLONG cbSize, FHLOCK fhFileHandleLockID);
APIRET DosProtectWrite(HFILE hFile, PVOID pBuffer, ULONGLONG cbWrite, PULONGLONG pcbActual, FHLOCK fhFileHandleLockID);
APIRET DosQueryCurrentDir(ULONG disknum, PBYTE pBuf, PULONG pcbBuf);
APIRET DosQueryCurrentDisk(PULONG pdisknum, PULONG plogical);
APIRET DosQueryFHState(HFILE hFile, PULONG pMode);
APIRET DosQueryFSAttach(PSZ pszDeviceName, ULONG ulOrdinal, ULONG ulFSAInfoLevel, PFSQBUFFER2 pfsqb, PULONG pcbBuffLength);
APIRET DosQueryFSInfo(ULONG disknum, ULONG infolevel, PVOID pBuf, ULONG cbBuf);
APIRET DosQueryFileInfo(HFILE hf, ULONG ulInfoLevel, PVOID pInfo, ULONG cbInfoBuf);
APIRET DosQueryHType(HFILE hFile, PULONG pType, PULONG pAttr);
APIRET DosQueryPathInfo(PSZ pszPathName, ULONG ulInfoLevel, PVOID pInfoBuf, ULONG cbInfoBuf);
APIRET DosQueryVerify(PBOOL pBool);
APIRET DosRead(HFILE hFile, PVOID pBuffer, ULONGLONG cbRead, PULONGLONG pcbActual);
APIRET DosResetBuffer(HFILE hFile);
APIRET DosSetCurrentDir(PSZ pszDir);
APIRET DosSetDefaultDisk(ULONG disknum);
APIRET DosSetFHState(HFILE hFile, ULONG mode);
APIRET DosSetFSInfo(ULONG disknum, ULONG infolevel, PVOID pBuf, ULONG cbBuf);
APIRET DosSetFileInfo(HFILE hf, ULONG ulInfoLevel, PVOID pInfoBuf, ULONG cbInfoBuf);
APIRET DosSetFileLocks(HFILE hFile, PFILELOCKL pflUnlock, PFILELOCKL pflLock, ULONG timeout, ULONG flags);
APIRET DosSetFilePtr(HFILE hFile, LONGLONG ib, ULONG method, PLONGLONG ibActual);
APIRET DosSetFileSize(HFILE hFile, LONGLONG cbSize);
APIRET DosSetMaxFH(ULONG cFH);
APIRET DosSetPathInfo(PSZ pszPathName, ULONG ulInfoLevel, PVOID pInfoBuf, ULONG cbInfoBuf, ULONG flOptions);
APIRET DosSetRelMaxFH(PLONG pcbReqCount, PULONG pcbCurMaxFH);
APIRET DosSetVerify(BOOL);
APIRET DosShutdown(ULONG ulReserved);
APIRET DosWrite(HFILE hFile, PVOID pBuffer, ULONGLONG cbWrite, PULONGLONG pcbActual);
#endif

#if ((defined(INCL_DOSMEMMGR) || !defined(INCL_NOCOMMON)))
#include <bsememf.h>
#define DosSubAlloc                    DosSubAllocMem
#define DOSSUBALLOC                    DosSubAllocMem
#define DosSubFree                     DosSubFreeMem
#define DOSSUBFREE                     DosSubFreeMem
#define DosSubSet                      DosSubSetMem
#define DOSSUBSET                      DosSubSetMem
#define DosSubUnset                    DosSubUnsetMem
#define DOSSUBUNSET                    DosSubUnsetMem

APIRET DosAliasMem(PVOID pb, ULONGLONG cb, PPVOID ppbAlias, ULONG fl);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET DosAllocMem(PPVOID ppb, ULONGLONG cb, ULONG flag);
APIRET DosAllocSharedMem(PPVOID ppb, PSZ pszName, ULONGLONG cb, ULONG flag);
APIRET DosFreeMem(PVOID pb);
APIRET DosGetNamedSharedMem(PPVOID ppb, PSZ pszName, ULONG flag);
APIRET DosGetSharedMem(PVOID pb, ULONG flag);
APIRET DosGiveSharedMem(PVOID pb, PID pid, ULONG flag);
APIRET DosQueryMem(PVOID pb, PULONGLONG pcb, PULONG pFlag);
APIRET DosQueryMemState(PVOID pb, PULONGLONG cb, PULONG pFlag);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET DosSetMem(PVOID pb, ULONGLONG cb, ULONG flag);
APIRET DosSubAllocMem(PVOID pbBase, PPVOID ppb, ULONGLONG cb);
APIRET DosSubFreeMem(PVOID pbBase, PVOID pb, ULONGLONG cb);
APIRET DosSubSetMem(PVOID pbBase, ULONG flag, ULONGLONG cb);
APIRET DosSubUnsetMem(PVOID pbBase);
#endif

#if ((defined(INCL_DOSSEMAPHORES) || !defined(INCL_NOCOMMON)))
#define DC_SEM_SHARED                  0x01
#define DCMW_WAIT_ANY                  0x02
#define DCMW_WAIT_ALL                  0x04
#define DCE_AUTORESET                  0x1000
#define DCE_POSTONE                    0x0800
#define SEM_INDEFINITE_WAIT            -1
#define SEM_IMMEDIATE_RETURN           0

#if (!defined(__HSEM__))
typedef ULONG HSEM;
typedef HSEM *PHSEM;
#define __HSEM__
#endif
typedef struct _PSEMRECORD {
    PVOID32 hsemCur;
    ULONG ulUser;
} SEMRECORD;
typedef SEMRECORD *PSEMRECORD;
#endif

#if (defined(INCL_DOSSEMAPHORES))

#if (!defined(__HEV__))
typedef ULONG HEV;
typedef HEV *PHEV;
#define __HEV__
#endif
typedef ULONG HMTX;
typedef HMTX *PHMTX;
typedef ULONG HMUX;
typedef HMUX *PHMUX;

/* SEMRECORD's 64-bit form: the native HSEM. */
typedef struct _SEMRECORD64 {
    HSEM  hsemCur;
    ULONG ulUser;
} SEMRECORD64;
typedef SEMRECORD64 *PSEMRECORD64;

APIRET DosPMPostEventSem(HEV hev);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosPMRequestMutexSem(HEV hev, HMTX hmtx, ULONG ulTimeout);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosPMWaitEventSem(HEV pmhev, HEV hev, ULONG ulTimeout);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosPMWaitMuxWaitSem(HEV hev, HMUX hmux, ULONG ulTimeout, PULONG pulUser);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */

APIRET DosAddMuxWaitSem(HMUX hmux, PSEMRECORD64 pSemRec);
APIRET DosCloseEventSem(HEV hev);
APIRET DosCloseMutexSem(HMTX hmtx);
APIRET DosCloseMuxWaitSem(HMUX hmux);
APIRET DosCreateEventSem(PSZ pszName, PHEV phev, ULONG flAttr, BOOL fState);
APIRET DosCreateMutexSem(PSZ pszName, PHMTX phmtx, ULONG flAttr, BOOL fState);
APIRET DosCreateMuxWaitSem(PSZ pszName, PHMUX phmux, ULONG cSemRec, PSEMRECORD64 pSemRec, ULONG flAttr);
APIRET DosDeleteMuxWaitSem(HMUX hmux, HSEM hSem);
APIRET DosOpenEventSem(PSZ pszName, PHEV phev);
APIRET DosOpenMutexSem(PSZ pszName, PHMTX phmtx);
APIRET DosOpenMuxWaitSem(PSZ pszName, PHMUX phmux);
APIRET DosPostEventSem(HEV hev);
APIRET DosQueryEventSem(HEV hev, PULONG pulPostCt);
APIRET DosQueryMutexSem(HMTX hmtx, PID* ppid, TID* ptid, PULONG pulCount);
APIRET DosQueryMuxWaitSem(HMUX hmux, PULONG pcSemRec, PSEMRECORD64 pSemRec, PULONG pflAttr);
APIRET DosReleaseMutexSem(HMTX hmtx);
APIRET DosRequestMutexSem(HMTX hmtx, ULONG ulTimeout);
APIRET DosResetEventSem(HEV hev, PULONG pulPostCt);
APIRET DosWaitEventSem(HEV hev, ULONG ulTimeout);
APIRET DosWaitMuxWaitSem(HMUX hmux, ULONG ulTimeout, PULONG pulUser);
#endif

#if ((defined(INCL_DOSDATETIME) || !defined(INCL_NOCOMMON)))

typedef struct _DATETIME {
    UCHAR hours;
    UCHAR minutes;
    UCHAR seconds;
    UCHAR hundredths;
    UCHAR day;
    UCHAR month;
    USHORT year;
    SHORT timezone;
    UCHAR weekday;
} DATETIME;
typedef DATETIME *PDATETIME;

APIRET DosGetDateTime(PDATETIME pdt);
APIRET DosSetDateTime(PDATETIME pdt);
#endif

#if (defined(INCL_DOSDATETIME))
#define DosTimerAsync                  DosAsyncTimer
#define DosTimerStart                  DosStartTimer
#define DosTimerStop                   DosStopTimer

typedef LHANDLE HTIMER;
typedef HTIMER *PHTIMER;

APIRET DosAsyncTimer(ULONG msec, HSEM hsem, PHTIMER phtimer);
APIRET DosStartTimer(ULONG msec, HSEM hsem, PHTIMER phtimer);
APIRET DosStopTimer(HTIMER htimer);
#endif

#if (defined(INCL_DOSMODULEMGR))
#define PT_16BIT                       0
#define PT_32BIT                       1
#define HW_CFG_MCA                     0x00000001
#define HW_CFG_EISA                    0x00000002
#define HW_CFG_ABIOS_SUPPORTED         0x00000004
#define HW_CFG_ABIOS_PRESENT           0x00000008
#define HW_CFG_PCI                     0x00000010
#define HW_CFG_IBM_ABIOS               0x00000000
#define HW_CFG_OEM_ABIOS               0x00000020
#define HW_CFG_PENTIUM_CPU             0x00000040

#define PT_64BIT                       2   /* an entry of a 64-bit module */

APIRET DosFreeModule(HMODULE hmod);
APIRET DosLoadModule(PSZ pszObject, ULONG cbObject, PCSZ pszModname, PHMODULE phmod);
APIRET DosQueryABIOSSupport(ULONG reserved);
APIRET DosQueryModFromEIP(HMODULE* phMod, ULONG* pObjNum, ULONG BuffLen, PCHAR pBuff, ULONGLONG* pOffset, ULONG_PTR Address);
APIRET DosQueryModuleHandle(PCSZ pszModname, PHMODULE phmod);
APIRET DosQueryModuleName(HMODULE hmod, ULONG cbName, PCHAR pch);
APIRET DosQueryProcAddr(HMODULE hmod, ULONG ordinal, PCSZ pszName, PPFN64 ppfn);
APIRET DosQueryProcType(HMODULE hmod, ULONG ordinal, PSZ pszName, PULONG pulproctype);
APIRET DosReplaceModule(PSZ pszOldModule, PSZ pszNewModule, PSZ pszBackupModule);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
#endif

#if ((defined(INCL_DOSRESOURCES) || !defined(INCL_NOCOMMON)))
#define RT_POINTER                     1
#define RT_BITMAP                      2
#define RT_MENU                        3
#define RT_DIALOG                      4
#define RT_STRING                      5
#define RT_FONTDIR                     6
#define RT_FONT                        7
#define RT_ACCELTABLE                  8
#define RT_RCDATA                      9
#define RT_MESSAGE                     10
#define RT_DLGINCLUDE                  11
#define RT_VKEYTBL                     12
#define RT_KEYTBL                      13
#define RT_CHARTBL                     14
#define RT_DISPLAYINFO                 15
#define RT_FKASHORT                    16
#define RT_FKALONG                     17
#define RT_HELPTABLE                   18
#define RT_HELPSUBTABLE                19
#define RT_FDDIR                       20
#define RT_FD                          21
#define RT_MAX                         22
#define RT_RESNAMES                    255
#define RF_ORDINALID                   0x80000000
#endif

#if (defined(INCL_DOSRESOURCES))
#define DosGetResource2                DosGetResource

APIRET DosFreeResource(PVOID pb);
APIRET DosGetResource(HMODULE hmod, ULONG idType, ULONG idName, PPVOID ppb);
APIRET DosQueryResourceSize(HMODULE hmod, ULONG idt, ULONG idn, PULONG pulsize);
#endif

#if (defined(INCL_DOSNLS))
#define DosGetCtryInfo                 DosQueryCtryInfo
#define DosGetDBCSEv                   DosQueryDBCSEnv
#define DosCaseMap                     DosMapCase
#define DosGetCollate                  DosQueryCollate
#define DosGetCp                       DosQueryCp
#define DosSetProcCp                   DosSetProcessCp

typedef struct _COUNTRYCODE {
    ULONG country;
    ULONG codepage;
} COUNTRYCODE;
typedef COUNTRYCODE *PCOUNTRYCODE;
typedef struct _COUNTRYINFO {
    ULONG country;
    ULONG codepage;
    ULONG fsDateFmt;
    CHAR szCurrency[5];
    CHAR szThousandsSeparator[2];
    CHAR szDecimal[2];
    CHAR szDateSeparator[2];
    CHAR szTimeSeparator[2];
    UCHAR fsCurrencyFmt;
    UCHAR cDecimalPlace;
    UCHAR fsTimeFmt;
    USHORT abReserved1[2];
    CHAR szDataSeparator[2];
    USHORT abReserved2[5];
} COUNTRYINFO;
typedef COUNTRYINFO *PCOUNTRYINFO;

APIRET DosMapCase(ULONG cb, PCOUNTRYCODE pcc, PCHAR pch);
APIRET DosQueryCollate(ULONG cb, PCOUNTRYCODE pcc, PCHAR pch, PULONG pcch);
APIRET DosQueryCp(ULONG cb, PULONG arCP, PULONG pcCP);
APIRET DosQueryCtryInfo(ULONG cb, PCOUNTRYCODE pcc, PCOUNTRYINFO pci, PULONG pcbActual);
APIRET DosQueryDBCSEnv(ULONG cb, PCOUNTRYCODE pcc, PCHAR pBuf);
APIRET DosSetProcessCp(ULONG cp);
#endif

#if (defined(INCL_DOSEXCEPTIONS))
#include <bsexcpt.h>
#define SIG_UNSETFOCUS                 0
#define SIG_SETFOCUS                   1

APIRET DosAcknowledgeSignalException(ULONG ulSignalNum);
APIRET DosEnterMustComplete(PULONG pulNesting);
APIRET DosExitMustComplete(PULONG pulNesting);
APIRET DosQueryThreadContext(TID tid, ULONG level, PCONTEXTRECORD64 pcxt);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET DosRaiseException(PEXCEPTIONREPORTRECORD64 pexcept);
APIRET DosSendSignalException(PID pid, ULONG exception);
APIRET DosSetExceptionHandler(PEXCEPTIONREGISTRATIONRECORD64 pERegRec);
APIRET DosSetSignalExceptionFocus(BOOL flag, PULONG pulTimes);
APIRET DosUnsetExceptionHandler(PEXCEPTIONREGISTRATIONRECORD64 pERegRec);
APIRET DosUnwindException(PEXCEPTIONREGISTRATIONRECORD64 phandler, PVOID pTargetIP, PEXCEPTIONREPORTRECORD64 pERepRec);
#endif

#if (defined(INCL_DOSQUEUES))
#if ((defined(INCL_DOSFILEMGR) || !defined(INCL_NOCOMMON)))
#define QUE_FIFO                       0
#define QUE_LIFO                       1
#define QUE_PRIORITY                   2
#define QUE_NOCONVERT_ADDRESS          0
#define QUE_CONVERT_ADDRESS            4
#endif

#if ((defined(INCL_DOSFILEMGR) || !defined(INCL_NOCOMMON)))
typedef LHANDLE HQUEUE;
typedef HQUEUE *PHQUEUE;
typedef struct _REQUESTDATA {
    PID pid;
    ULONG ulData;
} REQUESTDATA;
typedef REQUESTDATA *PREQUESTDATA;
#endif
#if !((defined(INCL_DOSFILEMGR) || !defined(INCL_NOCOMMON)))
#error "this definition needs PHFILE: define INCL_DOSFILEMGR, or leave INCL_NOCOMMON undefined"
#endif

#if ((defined(INCL_DOSFILEMGR) || !defined(INCL_NOCOMMON)))
APIRET DosCloseQueue(HQUEUE hq);
APIRET DosCreatePipe(PHFILE phfRead, PHFILE phfWrite, ULONG cb);
APIRET DosCreateQueue(PHQUEUE phq, ULONG priority, PSZ pszName);
APIRET DosOpenQueue(PPID ppid, PHQUEUE phq, PSZ pszName);
APIRET DosPeekQueue(HQUEUE hq, PREQUESTDATA pRequest, PULONG pcbData, PPVOID ppbuf, PULONG element, BOOL nowait, PBYTE ppriority, HEV hsem);
APIRET DosPurgeQueue(HQUEUE hq);
APIRET DosQueryQueue(HQUEUE hq, PULONG pcbEntries);
APIRET DosReadQueue(HQUEUE hq, PREQUESTDATA pRequest, PULONG pcbData, PPVOID ppbuf, ULONG element, BOOL wait, PBYTE ppriority, HEV hsem);
APIRET DosWriteQueue(HQUEUE hq, ULONG request, ULONG cbData, PVOID pbData, ULONG priority);
#endif
#endif

#if (defined(INCL_DOSMISC))
#define DSP_IMPLIEDCUR                 1
#define DSP_PATHREF                    2
#define DSP_IGNORENETERR               4
#define QSV_MAX_PATH_LENGTH            1
#define Q_MAX_PATH_LENGTH              QSV_MAX_PATH_LENGTH
#define QSV_MAX_TEXT_SESSIONS          2
#define QSV_MAX_PM_SESSIONS            3
#define QSV_MAX_VDM_SESSIONS           4
#define QSV_BOOT_DRIVE                 5
#define QSV_DYN_PRI_VARIATION          6
#define QSV_MAX_WAIT                   7
#define QSV_MIN_SLICE                  8
#define QSV_MAX_SLICE                  9
#define QSV_PAGE_SIZE                  10
#define QSV_VERSION_MAJOR              11
#define QSV_VERSION_MINOR              12
#define QSV_VERSION_REVISION           13
#define QSV_MS_COUNT                   14
#define QSV_TIME_LOW                   15
#define QSV_TIME_HIGH                  16
#define QSV_TOTPHYSMEM                 17
#define QSV_TOTRESMEM                  18
#define QSV_TOTAVAILMEM                19
#define QSV_MAXPRMEM                   20
#define QSV_MAXSHMEM                   21
#define QSV_TIMER_INTERVAL             22
#define QSV_MAX_COMP_LENGTH            23
#define QSV_FOREGROUND_FS_SESSION      24
#define QSV_FOREGROUND_PROCESS         25
#define QSV_NUMPROCESSORS              26
#define QSV_MAXHPRMEM                  27
#define QSV_MAXHSHMEM                  28
#define QSV_MAXPROCESSES               29
#define QSV_VIRTUALADDRESSLIMIT        30
#define QSV_INT10ENABLED               31
#define QSV_MAX                        QSV_INT10ENABLED
#define FERR_DISABLEHARDERR            0x00000000
#define FERR_ENABLEHARDERR             0x00000001
#define FERR_ENABLEEXCEPTION           0x00000000
#define FERR_DISABLEEXCEPTION          0x00000002
#define DDP_DISABLEPROCDUMP            0x00000000
#define DDP_ENABLEPROCDUMP             0x00000001
#define DDP_PERFORMPROCDUMP            0x00000002
#define SPU_DISABLESUPPRESSION         0x00000000
#define SPU_ENABLESUPPRESSION          0x00000001
#define SPU_NOLOGCHANGE                0x00000002
#define SIS_MMIOADDR                   0
#define SIS_MEC_TABLE                  1
#define SIS_SYS_LOG                    2
#define SIS_PERF_MEC_TABLE             3
#define BEGIN_LIBPATH                  1
#define END_LIBPATH                    2
#define LIBPATHSTRICT                  3
#define DosInsMessage                  DosInsertMessage
#define DosQSysInfo                    DosQuerySysInfo

APIRET DosErrClass(ULONG code, PULONG pClass, PULONG pAction, PULONG pLocus);
APIRET DosError(ULONG error);
APIRET DosInsertMessage(PCHAR* pTable, ULONG cTable, PSZ pszMsg, ULONG cbMsg, PCHAR pBuf, ULONG cbBuf, PULONG pcbMsg);
APIRET DosPutMessage(HFILE hfile, ULONG cbMsg, PCHAR pBuf);
APIRET DosQueryExtLIBPATH(PSZ pszExtLIBPATH, ULONG flags);
APIRET DosQueryRASInfo(ULONG Index, PPVOID Addr);
APIRET DosQuerySysInfo(ULONG iStart, ULONG iLast, PVOID pBuf, ULONG cbBuf);
APIRET DosScanEnv(PSZ pszName, PSZ* ppszValue);
APIRET DosSearchPath(ULONG flag, PSZ pszPathOrName, PSZ pszFilename, PBYTE pBuf, ULONG cbBuf);
APIRET DosSetExtLIBPATH(PSZ pszExtLIBPATH, ULONG flags);
APIRET DosVerifyPidTid(PID Pid, TID Tid);
#endif

#if (defined(INCL_DOSSESMGR))
#define SSF_RELATED_INDEPENDENT        0
#define SSF_RELATED_CHILD              1
#define SSF_FGBG_FORE                  0
#define SSF_FGBG_BACK                  1
#define SSF_TRACEOPT_NONE              0
#define SSF_TRACEOPT_TRACE             1
#define SSF_TRACEOPT_TRACEALL          2
#define SSF_INHERTOPT_SHELL            0
#define SSF_INHERTOPT_PARENT           1
#define SSF_TYPE_DEFAULT               0
#define SSF_TYPE_FULLSCREEN            1
#define SSF_TYPE_WINDOWABLEVIO         2
#define SSF_TYPE_PM                    3
#define SSF_TYPE_VDM                   4
#define SSF_TYPE_GROUP                 5
#define SSF_TYPE_DLL                   6
#define SSF_TYPE_WINDOWEDVDM           7
#define SSF_TYPE_PDD                   8
#define SSF_TYPE_VDD                   9
#define SSF_CONTROL_VISIBLE            0x0000
#define SSF_CONTROL_INVISIBLE          0x0001
#define SSF_CONTROL_MAXIMIZE           0x0002
#define SSF_CONTROL_MINIMIZE           0x0004
#define SSF_CONTROL_NOAUTOCLOSE        0x0008
#define SSF_CONTROL_SETPOS             0x8000
#define SET_SESSION_UNCHANGED          0
#define SET_SESSION_SELECTABLE         1
#define SET_SESSION_NON_SELECTABLE     2
#define SET_SESSION_BOND               1
#define SET_SESSION_NO_BOND            2
#define STOP_SESSION_SPECIFIED         0
#define STOP_SESSION_ALL               1
#define DosQAppType                    DosQueryAppType

typedef struct _STARTDATA {
    USHORT Length;
    USHORT Related;
    USHORT FgBg;
    USHORT TraceOpt;
    PSZ32 PgmTitle;
    PSZ32 PgmName;
    PBYTE32 PgmInputs;
    PBYTE32 TermQ;
    PBYTE32 Environment;
    USHORT InheritOpt;
    USHORT SessionType;
    PSZ32 IconFile;
    ULONG PgmHandle;
    USHORT PgmControl;
    USHORT InitXPos;
    USHORT InitYPos;
    USHORT InitXSize;
    USHORT InitYSize;
    USHORT Reserved;
    PSZ32 ObjectBuffer;
    ULONG ObjectBuffLen;
} STARTDATA;
typedef STARTDATA *PSTARTDATA;
typedef struct _STATUSDATA {
    USHORT Length;
    USHORT SelectInd;
    USHORT BondInd;
} STATUSDATA;
typedef STATUSDATA *PSTATUSDATA;

/* STARTDATA's 64-bit form: IBM's fields in IBM's order, the pointers 8 bytes. */
typedef struct _STARTDATA64 {
    USHORT Length;
    USHORT Related;
    USHORT FgBg;
    USHORT TraceOpt;
    PSZ    PgmTitle;
    PSZ    PgmName;
    PBYTE  PgmInputs;
    PBYTE  TermQ;
    PBYTE  Environment;
    USHORT InheritOpt;
    USHORT SessionType;
    PSZ    IconFile;
    ULONG  PgmHandle;
    USHORT PgmControl;
    USHORT InitXPos;
    USHORT InitYPos;
    USHORT InitXSize;
    USHORT InitYSize;
    USHORT Reserved;
    PSZ    ObjectBuffer;
    ULONG  ObjectBuffLen;
} STARTDATA64;
typedef STARTDATA64 *PSTARTDATA64;

APIRET DosQueryAppType(PSZ pszName, PULONG pFlags);
APIRET DosSelectSession(ULONG idSession);
APIRET DosSetSession(ULONG idSession, PSTATUSDATA psd);
APIRET DosStartSession(PSTARTDATA64 psd, PULONG pidSession, PPID ppid);
APIRET DosStopSession(ULONG scope, ULONG idSession, ULONG ulReserved);
#endif

#if ((defined(INCL_DOSSESMGR) || defined(INCL_DOSFILEMGR)))
#define FAPPTYP_NOTSPEC                0x0000
#define FAPPTYP_NOTWINDOWCOMPAT        0x0001
#define FAPPTYP_WINDOWCOMPAT           0x0002
#define FAPPTYP_WINDOWAPI              0x0003
#define FAPPTYP_BOUND                  0x0008
#define FAPPTYP_DLL                    0x0010
#define FAPPTYP_DOS                    0x0020
#define FAPPTYP_PHYSDRV                0x0040
#define FAPPTYP_VIRTDRV                0x0080
#define FAPPTYP_PROTDLL                0x0100
#define FAPPTYP_WINDOWSREAL            0x0200
#define FAPPTYP_WINDOWSPROT            0x0400
#define FAPPTYP_WINDOWSPROT31          0x1000
#define FAPPTYP_32BIT                  0x4000
#define FAPPTYP_64BIT                  0x8000   /* a 64-bit module (OS2_64BIT_ABI.md section 7), in place of FAPPTYP_32BIT */
#define FAPPTYP_EXETYPE                FAPPTYP_WINDOWAPI
#define FAPPTYP_RESERVED               ~(FAPPTYP_WINDOWAPI | FAPPTYP_BOUND | FAPPTYP_DLL | FAPPTYP_DOS | FAPPTYP_PHYSDRV | FAPPTYP_VIRTDRV | FAPPTYP_PROTDLL | FAPPTYP_32BIT)
#if (defined(INCL_DOSFILEMGR))
#define EAT_APPTYP_PMAPI               0x00
#define EAT_APPTYP_DOS                 0x01
#define EAT_APPTYP_PMW                 0x02
#define EAT_APPTYP_NOPMW               0x03
#define EAT_APPTYP_EXETYPE             0x03
#define EAT_APPTYP_RESERVED            ~(EAT_APPTYP_EXETYPE)
#endif
#endif

#if (defined(INCL_DOSDEVICES))
#define DosDevIOCtl2                   DosDevIOCtl
#define DEVINFO_PRINTER                0
#define DEVINFO_RS232                  1
#define DEVINFO_FLOPPY                 2
#define DEVINFO_COPROCESSOR            3
#define DEVINFO_SUBMODEL               4
#define DEVINFO_MODEL                  5
#define DEVINFO_ADAPTER                6
#define INFO_COUNT_PARTITIONABLE_DISKS 1
#define INFO_GETIOCTLHANDLE            2
#define INFO_FREEIOCTLHANDLE           3

APIRET DosDevConfig(PVOID pdevinfo, ULONG item);
APIRET DosDevIOCtl(HFILE hDevice, ULONG category, ULONG function, PVOID pParams, ULONG cbParmLenMax, PULONG pcbParmLen, PVOID pData, ULONG cbDataLenMax, PULONG pcbDataLen);
APIRET DosPhysicalDisk(ULONG function, PVOID pBuf, ULONG cbBuf, PVOID pParams, ULONG cbParams);
#endif

#if (defined(INCL_DOSNMPIPES))
#define NP_INDEFINITE_WAIT             -1
#define NP_DEFAULT_WAIT                0
#define NP_STATE_DISCONNECTED          0x0001
#define NP_STATE_LISTENING             0x0002
#define NP_STATE_CONNECTED             0x0003
#define NP_STATE_CLOSING               0x0004
#define NP_ACCESS_INBOUND              0x0000
#define NP_ACCESS_OUTBOUND             0x0001
#define NP_ACCESS_DUPLEX               0x0002
#define NP_INHERIT                     0x0000
#define NP_NOINHERIT                   0x0080
#define NP_WRITEBEHIND                 0x0000
#define NP_NOWRITEBEHIND               0x4000
#define NP_READMODE_BYTE               0x0000
#define NP_READMODE_MESSAGE            0x0100
#define NP_TYPE_BYTE                   0x0000
#define NP_TYPE_MESSAGE                0x0400
#define NP_END_CLIENT                  0x0000
#define NP_END_SERVER                  0x4000
#define NP_WAIT                        0x0000
#define NP_NOWAIT                      0x8000
#define NP_UNLIMITED_INSTANCES         0x00FF
#define NPSS_EOI                       0
#define NPSS_RDATA                     1
#define NPSS_WSPACE                    2
#define NPSS_CLOSE                     3
#define NPSS_WAIT                      0x01
#define NP_NBLK                        0x8000
#define NP_SERVER                      0x4000
#define NP_WMESG                       0x0400
#define NP_RMESG                       0x0100
#define NP_ICOUNT                      0x00FF
#define NP_DISCONNECTED                1
#define NP_LISTENING                   2
#define NP_CONNECTED                   3
#define NP_CLOSING                     4

typedef LHANDLE HPIPE;
typedef HPIPE *PHPIPE;
typedef struct _AVAILDATA {
    USHORT cbpipe;
    USHORT cbmessage;
} AVAILDATA;
typedef AVAILDATA *PAVAILDATA;
typedef struct _PIPEINFO {
    USHORT cbOut;
    USHORT cbIn;
    BYTE cbMaxInst;
    BYTE cbCurInst;
    BYTE cbName;
    CHAR szName[1];
} PIPEINFO;
typedef PIPEINFO *PPIPEINFO;
typedef struct _PIPESEMSTATE {
    BYTE fStatus;
    BYTE fFlag;
    USHORT usKey;
    USHORT usAvail;
} PIPESEMSTATE;
typedef PIPESEMSTATE *PPIPESEMSTATE;

APIRET DosCallNPipe(PSZ pszName, PVOID pInbuf, ULONG cbIn, PVOID pOutbuf, ULONG cbOut, PULONG pcbActual, ULONG msec);
APIRET DosConnectNPipe(HPIPE hpipe);
APIRET DosCreateNPipe(PSZ pszName, PHPIPE pHpipe, ULONG openmode, ULONG pipemode, ULONG cbInbuf, ULONG cbOutbuf, ULONG msec);
APIRET DosDisConnectNPipe(HPIPE hpipe);
APIRET DosPeekNPipe(HPIPE hpipe, PVOID pBuf, ULONG cbBuf, PULONG pcbActual, PAVAILDATA pAvail, PULONG pState);
APIRET DosQueryNPHState(HPIPE hpipe, PULONG pState);
APIRET DosQueryNPipeInfo(HPIPE hpipe, ULONG infolevel, PVOID pBuf, ULONG cbBuf);
APIRET DosQueryNPipeSemState(HSEM hsem, PPIPESEMSTATE pnpss, ULONG cbBuf);
APIRET DosRawReadNPipe(HPIPE hPipe, PVOID pBuffer, ULONG cbRead, PULONG pcbActual);
APIRET DosRawWriteNPipe(HPIPE hPipe, PVOID pBuffer, ULONG cbWrite, PULONG pcbActual);
APIRET DosSetNPHState(HPIPE hpipe, ULONG state);
APIRET DosSetNPipeSem(HPIPE hpipe, HSEM hsem, ULONG key);
APIRET DosTransactNPipe(HPIPE hpipe, PVOID pOutbuf, ULONG cbOut, PVOID pInbuf, ULONG cbIn, PULONG pcbRead);
APIRET DosWaitNPipe(PSZ pszName, ULONG msec);
#endif

#if (defined(INCL_DOSPROFILE))
#define PROF_ORDINAL                   133
#define PROF_SYSTEM                    0
#define PROF_USER                      1
#define PROF_USEDD                     2
#define PROF_KERNEL                    4
#define PROF_VERBOSE                   8
#define PROF_ENABLE                    16
#define PROF_ALLOC                     0
#define PROF_CLEAR                     1
#define PROF_ON                        2
#define PROF_OFF                       3
#define PROF_DUMP                      4
#define PROF_FREE                      5
#define PROF_SHIFT                     2
#define PROF_MOD_NAME_SIZE             10
#define PROF_END_OF_DATA               13
#define QS_PROCESS                     0x0001
#define QS_SEMAPHORE                   0x0002
#define QS_MTE                         0x0004
#define QS_FILESYS                     0x0008
#define QS_SHMEMORY                    0x0010
#define QS_DISK                        0x0020
#define QS_HWCONFIG                    0x0040
#define QS_NAMEDPIPE                   0x0080
#define QS_THREAD                      0x0100
#define QS_MODVER                      0x0200
#define QS_SUPPORTED                   (QS_PROCESS|QS_SEMAPHORE|QS_MTE|QS_FILESYS|QS_SHMEMORY|QS_MODVER)
#define PADSHORT                       USHORT pad_sh
#define PADCHAR                        UCHAR pad_ch
#define QS_END                         0
#define QS_SYSSEM_WAITING              0x01
#define QS_SYSSEM_MUXWAITING           0x02
#define QS_SYSSEM_OWNER_DIED           0x04
#define QS_SYSSEM_EXCLUSIVE            0x08
#define QS_SYSSEM_NAME_CLEANUP         0x10
#define QS_SYSSEM_THREAD_OWNER_DIED    0x20
#define QS_SYSSEM_EXITLIST_OWNER       0x40
#define QS_DC_SEM_SHARED               0x0001 // Shared Mutex, Event or MUX semaphore
#define QS_DCMW_WAIT_ANY               0x0002 // Wait on any event/mutex to occur
#define QS_DCMW_WAIT_ALL               0x0004 // Wait on all events/mutexs to occur
#define QS_DCM_MUTEX_SEM               0x0008 // Mutex semaphore
#define QS_DCE_EVENT_SEM               0x0010 // Event semaphore
#define QS_DCMW_MUX_SEM                0x0020 // Muxwait semaphore
#define QS_DC_SEM_PM                   0x0040 // PM Shared Event Semphore
#define QS_DE_POSTED                   0x0040 // event sem is in the posted state
#define QS_DM_OWNER_DIED               0x0080 // The owning process died
#define QS_DMW_MTX_MUX                 0x0100 // MUX contains mutex sems
#define QS_DHO_SEM_OPEN                0x0200 // Device drivers have opened this semaphore
#define QS_DE_16BIT_MW                 0x0400 // Part of a 16-bit MuxWait
#define QS_DCE_POSTONE                 0x0800 // Post one flag event semaphore
#define QS_DCE_AUTORESET               0x1000 // Auto-reset event semaphore

typedef struct _QSGREC {
    ULONG cThrds;
    ULONG c32SSem;
    ULONG cMFTNodes;
} QSGREC;
typedef struct _QSTREC {
    ULONG RecType;
    USHORT tid;
    USHORT slot;
    ULONG sleepid;
    ULONG priority;
    ULONG systime;
    ULONG usertime;
    UCHAR state;
     PADCHAR;
     PADSHORT;
} QSTREC;
typedef struct _QSPREC {
    ULONG RecType;
    PVOID32 pThrdRec;
    USHORT pid;
    USHORT ppid;
    ULONG type;
    ULONG stat;
    ULONG sgid;
    USHORT hMte;
    USHORT cTCB;
    ULONG c32PSem;
    PVOID32 p32SemRec;
    USHORT c16Sem;
    USHORT cLib;
    USHORT cShrMem;
    USHORT cFH;
    PVOID32 p16SemRec;
    PVOID32 pLibRec;
    PVOID32 pShrMemRec;
    PVOID32 pFSRec;
} QSPREC;
typedef struct _QSS16REC {
    ULONG NextRec;
    USHORT SysSemOwner;
    UCHAR SysSemFlag;
    UCHAR SysSemRefCnt;
    UCHAR SysSemProcCnt;
    UCHAR SysSemPad;
    USHORT pad_sh;
    USHORT SemPtr;
    CHAR SemName;
} QSS16REC;
typedef struct _QSS16HEADREC {
    ULONG SRecType;
    ULONG SpNextRec;
    ULONG S32SemRec;
    ULONG S16TblOff;
    ULONG pSem16Rec;
} QSS16HEADREC;
typedef struct _QSMREC {
    ULONG MemNextRec;
    USHORT hmem;
    USHORT sel;
    USHORT refcnt;
    CHAR Memname;
} QSMREC;
typedef struct _QSOPENQ {
    USHORT pidOpener;
    USHORT OpenCt;
} QSOPENQ;
typedef struct _QSEVENT {
    PULONG32 pMuxQ;
    USHORT PostCt;
} QSEVENT;
typedef struct _QSMUTEX {
    PULONG32 pMuxQ;
    USHORT ReqCt;
    USHORT SlotNum;
} QSMUTEX;
typedef struct _QSMUX {
    PVOID32 pSemRec;
    USHORT cSemRec;
    USHORT WaitCt;
} QSMUX;
typedef union _QSHUN { QSEVENT qsSEvt; QSMUTEX qsSMtx; QSMUX qsSMux; } QSHUN;
typedef struct _QSS32REC {
    PVOID32 pNextRec;
    USHORT flags;
     PADSHORT;
    PVOID32 pName;
    QSHUN qsh;
    ULONG blockid;
    USHORT index;
    USHORT OpenCt;
    QSOPENQ OpenQ[1];
} QSS32REC;
typedef struct _QSLOBJREC {
    ULONG oaddr;
    ULONG osize;
    ULONG oflags;
} QSLOBJREC;
typedef struct _QSLREC {
    PVOID32 pNextRec;
    USHORT hmte;
    USHORT fFlat;
    ULONG ctImpMod;
    ULONG ctObj;
    PVOID32 pObjInfo;
    PVOID32 pName;
} QSLREC;
typedef struct _QSEXLREC {
    PVOID32 next;
    USHORT hndmod;
    USHORT pid;
    USHORT type;
    ULONG refcnt;
    ULONG segcnt;
    PVOID32 _reserved_;
    PVOID32 name;
    ULONG ModuleVersion;
    PVOID32 ShortModName;
    ULONG modref;
} QSEXLREC;
typedef struct _QSSFT {
    USHORT sfn;
    USHORT refcnt;
    USHORT flags;
    USHORT flags2;
    USHORT mode;
    USHORT mode2;
    ULONG size;
    USHORT hVPB;
    USHORT attr;
     PADSHORT;
} QSSFT;
typedef struct _QSFREC {
    ULONG RecType;
    PVOID32 pNextRec;
    ULONG ctSft;
    PVOID32 pSft;
} QSFREC;
typedef struct _QSPTRREC {
    PVOID32 pGlobalRec;
    PVOID32 pProcRec;
    PVOID32 p16SemRec;
    PVOID32 p32SemRec;
    PVOID32 pMemRec;
    PVOID32 pLibRec;
    PVOID32 pShrMemRec;
    PVOID32 pFSRec;
} QSPTRREC;
/* DosQuerySysState's 64-bit records (OS2_64BIT_ABI.md section 2): IBM's records field for field, packed as IBM's,
 * every pointer - and the two ULONG fields holding addresses, MemNextRec and oaddr - 8 bytes. QSGREC, QSTREC,
 * QSOPENQ, QSS16HEADREC and QSSFT carry no pointer and have one form. */
#pragma pack(push, 1)
typedef struct _QSPREC64 {
    ULONG RecType;
    PVOID pThrdRec;
    USHORT pid;
    USHORT ppid;
    ULONG type;
    ULONG stat;
    ULONG sgid;
    USHORT hMte;
    USHORT cTCB;
    ULONG c32PSem;
    PVOID p32SemRec;
    USHORT c16Sem;
    USHORT cLib;
    USHORT cShrMem;
    USHORT cFH;
    PVOID p16SemRec;
    PVOID pLibRec;
    PVOID pShrMemRec;
    PVOID pFSRec;
} QSPREC64;
typedef struct _QSS16REC64 {
    ULONGLONG NextRec;
    USHORT SysSemOwner;
    UCHAR SysSemFlag;
    UCHAR SysSemRefCnt;
    UCHAR SysSemProcCnt;
    UCHAR SysSemPad;
    USHORT pad_sh;
    USHORT SemPtr;
    CHAR SemName;
} QSS16REC64;
typedef struct _QSMREC64 {
    ULONGLONG MemNextRec;
    USHORT hmem;
    USHORT sel;
    USHORT refcnt;
    CHAR Memname;
} QSMREC64;
typedef struct _QSEVENT64 {
    PULONG pMuxQ;
    USHORT PostCt;
} QSEVENT64;
typedef struct _QSMUTEX64 {
    PULONG pMuxQ;
    USHORT ReqCt;
    USHORT SlotNum;
} QSMUTEX64;
typedef struct _QSMUX64 {
    PVOID pSemRec;
    USHORT cSemRec;
    USHORT WaitCt;
} QSMUX64;
typedef union _QSHUN64 { QSEVENT64 qsSEvt; QSMUTEX64 qsSMtx; QSMUX64 qsSMux; } QSHUN64;
typedef struct _QSS32REC64 {
    PVOID pNextRec;
    USHORT flags;
    USHORT pad;
    PVOID pName;
    QSHUN64 qsh;
    ULONG blockid;
    USHORT index;
    USHORT OpenCt;
    QSOPENQ OpenQ[1];
} QSS32REC64;
typedef struct _QSLOBJREC64 {
    ULONGLONG oaddr;
    ULONG osize;
    ULONG oflags;
} QSLOBJREC64;
typedef struct _QSLREC64 {
    PVOID pNextRec;
    USHORT hmte;
    USHORT fFlat;
    ULONG ctImpMod;
    ULONG ctObj;
    PVOID pObjInfo;
    PVOID pName;
} QSLREC64;
typedef struct _QSEXLREC64 {
    PVOID next;
    USHORT hndmod;
    USHORT pid;
    USHORT type;
    ULONG refcnt;
    ULONG segcnt;
    PVOID _reserved_;
    PVOID name;
    ULONG ModuleVersion;
    PVOID ShortModName;
    ULONG modref;
} QSEXLREC64;
typedef struct _QSFREC64 {
    ULONG RecType;
    PVOID pNextRec;
    ULONG ctSft;
    PVOID pSft;
} QSFREC64;
typedef struct _QSPTRREC64 {
    PVOID pGlobalRec;
    PVOID pProcRec;
    PVOID p16SemRec;
    PVOID p32SemRec;
    PVOID pMemRec;
    PVOID pLibRec;
    PVOID pShrMemRec;
    PVOID pFSRec;
} QSPTRREC64;
#pragma pack(pop)

APIRET DosAliasPerfCtrs(ULONG ulRangeType, ULONG ulInfo, PBYTE* ppbRangeStart, ULONG* pulRangeSize);
APIRET DosConfigurePerf(ULONG ulEntityType, ULONG ulConfigType, ULONG ulInfo1, ULONG ulInfo2, PCSZ pszConfigSpec, BOOL32 fExclude);
APIRET DosDeconPerf(void);
APIRET DosQuerySysState(ULONG EntityList, ULONG EntityLevel, PID pid, TID tid, PVOID pDataBuf, ULONG cbBuf);
APIRET DosRegisterPerfCtrs(PBYTE pbDataBlk, PBYTE pbTextBlk, ULONG flFlags);
APIRET DosTmrQueryFreq(PULONG pulTmrFreq);
APIRET DosTmrQueryTime(PQWORD pqwTmrTime);
#endif

#if (defined(INCL_DOSMVDM))

typedef LHANDLE HVDD;
typedef HVDD *PHVDD;

APIRET DosCloseVDD(HVDD hvdd);
APIRET DosOpenVDD(PSZ pszVDD, PHVDD phvdd);
APIRET DosQueryDOSProperty(SGID sgid, PSZ pszName, ULONG cb, PSZ pch);
APIRET DosRequestVDD(HVDD hvdd, SGID sgid, ULONG cmd, ULONG cbInput, PVOID pInput, ULONG cbOutput, PVOID pOutput);
APIRET DosSetDOSProperty(SGID sgid, PSZ pszName, ULONG cb, PSZ pch);
#endif

#if (defined(INCL_DOSSPINLOCK))
#define PROC_OFFLINE                   0x00000000
#define PROC_ONLINE                    0x00000001

typedef ULONG HSPINLOCK;
typedef HSPINLOCK FAR *PHSPINLOCK;

VOID DosAcquireSpinLock(HSPINLOCK hSpinLock);
APIRET DosCreateSpinLock(PHSPINLOCK pHandle);
APIRET DosFreeSpinLock(HSPINLOCK Handle);
APIRET DosGetProcessorStatus(ULONG procid, PULONG status);
VOID DosReleaseSpinLock(HSPINLOCK hSpinLock);
APIRET DosSetProcessorStatus(ULONG procid, ULONG status);
APIRET DosTestPSD(PCSZ pszPSDFileName);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
#endif

/* ---- 64-bit entries IBM's 32-bit bsedos.h does not declare: calls IBM gives in its 16-bit API, or undocumented ---- */

/* DosSMInitialize's block, 64-bit form: IBM declares no type for it. */
typedef struct _SMINITBLOCK64 {
   USHORT cb;
   ULONG  hevShellRedraw;
   ULONG  hevShellTerm;
   USHORT usReserved1;
   USHORT usReserved2;
   USHORT usFlag;
} SMINITBLOCK64;
typedef SMINITBLOCK64 *PSMINITBLOCK64;

/* IBM's 16-bit DosGetPID record (DDK bsedos16.h). */
typedef struct _PIDINFO {
   USHORT pid;
   USHORT tid;
   USHORT pidParent;
} PIDINFO;
typedef PIDINFO *PPIDINFO;

/* IBM's 16-bit file-system RAM semaphore; its layout is not given here. */
typedef struct _DOSFSRSEM *PDOSFSRSEM;

/* DosRegisterNotification's block, 64-bit form: IBM's 16-bit REGISTERDATA (DDK bsedos16.h), the name pointer 8 bytes. */
typedef struct _REGISTERDATA64 {
   USHORT Length;
   USHORT NotifType;
   PSZ    DDName;
} REGISTERDATA64;
typedef REGISTERDATA64 *PREGISTERDATA64;

/* Change notification records (DDK bsedos.h), packed. */
#pragma pack(push, 1)
typedef struct _CNPATH {
   ULONG  oNextEntryOffset;
   ULONG  wFlags;
   USHORT cbName;
   CHAR   szName[1];
} CNPATH;
typedef struct _CNINFO {
   ULONG  oNextEntryOffset;
   CHAR   bAction;
   USHORT cbName;
   CHAR   szName[1];
} CNINFO;
#pragma pack(pop)
typedef CNPATH *PCNPATH;
typedef CNINFO *PCNINFO;
/* CNINFO's bAction values (DDK bsedos16.h, "Equates for ChangeNotifyInfo baction field"). */
#define RCNF_FILE_ADDED                0x0001
#define RCNF_FILE_DELETED              0x0002
#define RCNF_DIR_ADDED                 0x0003
#define RCNF_DIR_DELETED               0x0004
#define RCNF_MOVED_IN                  0x0005
#define RCNF_MOVED_OUT                 0x0006
#define RCNF_CHANGED                   0x0007
#define RCNF_OLDNAME                   0x0008
#define RCNF_NEWNAME                   0x0009
#define RCNF_DEVICE_ATTACHED           0x000A
#define RCNF_DEVICE_DETACHED           0x000B
#define RCNF_DEVICE_MOUNTED            0x000C

/* The info segments DosGetInfoSeg points to (OS2_64BIT_ABI.md section 6), IBM's layouts at IBM's widths: the global
 * segment and the local one as OS/2 Toolkit 4.5 driver.h gives them, the local one's tail - its three selectors and
 * the SMP kernel's two pointers - as the DDK's infoseg.h (InfoSegLDT) gives it. Every field is at its natural
 * alignment, so no packing is needed. */
typedef struct _GINFOSEG {
   ULONG  time;
   ULONG  msecs;
   UCHAR  hour;
   UCHAR  minutes;
   UCHAR  seconds;
   UCHAR  hundredths;
   USHORT timezone;
   USHORT cusecTimerInterval;
   UCHAR  day;
   UCHAR  month;
   USHORT year;
   UCHAR  weekday;
   UCHAR  uchMajorVersion;
   UCHAR  uchMinorVersion;
   UCHAR  chRevisionLetter;
   UCHAR  sgCurrent;
   UCHAR  sgMax;
   UCHAR  cHugeShift;
   UCHAR  fProtectModeOnly;
   USHORT pidForeground;
   UCHAR  fDynamicSched;
   UCHAR  csecMaxWait;
   USHORT cmsecMinSlice;
   USHORT cmsecMaxSlice;
   USHORT bootdrive;
   UCHAR  amecRAS[32];
   UCHAR  csgWindowableVioMax;
   UCHAR  csgPMMax;
} GINFOSEG;
typedef GINFOSEG *PGINFOSEG;
typedef struct _LINFOSEG {
   USHORT pidCurrent;
   USHORT pidParent;
   USHORT prtyCurrent;
   USHORT tidCurrent;
   USHORT sgCurrent;
   UCHAR  rfProcStatus;
   UCHAR  dummy1;
   USHORT fForeground;
   UCHAR  typeProcess;
   UCHAR  dummy2;
   USHORT selEnvironment;
   USHORT offCmdLine;
   USHORT cbDataSegment;
   USHORT cbStack;
   USHORT cbHeap;
   USHORT hmod;
   USHORT selDS;
   USHORT LIS_PackSel;
   USHORT LIS_PackShrSel;
   USHORT LIS_PackPckSel;
   ULONG  LIS_pTIB;
   ULONG  LIS_pPIB;
} LINFOSEG;
typedef LINFOSEG *PLINFOSEG;
OS2_64_ASSERT(sizeof(GINFOSEG) == 72 && __builtin_offsetof(GINFOSEG, timezone) == 12 &&
              __builtin_offsetof(GINFOSEG, sgCurrent) == 24 && __builtin_offsetof(GINFOSEG, pidForeground) == 28 &&
              __builtin_offsetof(GINFOSEG, bootdrive) == 36 && __builtin_offsetof(GINFOSEG, amecRAS) == 38 &&
              __builtin_offsetof(GINFOSEG, csgPMMax) == 71, "GINFOSEG");
OS2_64_ASSERT(sizeof(LINFOSEG) == 44 && __builtin_offsetof(LINFOSEG, rfProcStatus) == 10 &&
              __builtin_offsetof(LINFOSEG, selEnvironment) == 16 && __builtin_offsetof(LINFOSEG, selDS) == 28 &&
              __builtin_offsetof(LINFOSEG, LIS_PackSel) == 30 && __builtin_offsetof(LINFOSEG, LIS_pTIB) == 36 &&
              __builtin_offsetof(LINFOSEG, LIS_pPIB) == 40, "LINFOSEG");

APIRET Dos32PMR3PostEventSem(PVOID pSem);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET Dos32PMR3WaitEventSem(PVOID pSem, ULONG ulPTid, ULONG ulTimeout);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosAllocProtectedMem(PPVOID, PSZ, ULONG, ULONG);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET DosCloseChangeNotify(HDIR hdir);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosCreateVDM(void);
APIRET DosDumpProcess(ULONG Flag, ULONG Drive, PID Pid);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET DosDynamicTrace(USHORT, PVOID, PVOID);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosFSRamSemClear(PDOSFSRSEM);
APIRET DosFSRamSemRequest(PDOSFSRSEM, LONG);
APIRET DosFlagProcess(PID, USHORT, USHORT, USHORT);
APIRET DosForceSystemDump(ULONG reserved);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET DosGetHugeShift(PUSHORT);
APIRET DosGetInfoSeg(PPVOID ppGlobal, PPVOID ppLocal);
APIRET DosGetLogBuffer(void);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosGetMachineMode(PBYTE);
APIRET DosGetPID(PPIDINFO);
APIRET DosGetPPID(USHORT, PUSHORT);
APIRET DosGetPrty(USHORT, PUSHORT, USHORT);
APIRET DosGetVersion(PUSHORT);
APIRET DosHoldSignal(USHORT);
APIRET DosICacheModule(PSZ);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET DosIQAppType(PSZ pszName, PUSHORT pFlags);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosIQueryMessageCp(PVOID, ULONG, PVOID, PULONG, PVOID);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosLogMode(void);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosMemAvail(PULONG);
APIRET DosOpenChangeNotify(PCNPATH PathBuf, ULONG LogSize, PHDIR hdir, ULONG ulReserved);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosProfile(ULONG, ULONG, PVOID, PVOID);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosQFileMode(PSZ, PUSHORT, ULONG);
APIRET DosQueryPageUsage(ULONG, PSZ, PULONG);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET DosRegisterNotification(PREGISTERDATA64);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosResetChangeNotify(PCNINFO LogBuf, ULONG BufferSize, PULONG LogCount, HDIR hdir);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSGQueryTopmost(void);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSGSwitch(USHORT, USHORT, USHORT, USHORT);
APIRET DosSGSwitchMe(USHORT, USHORT);
APIRET DosSGSwitchProc2(USHORT, USHORT, USHORT);
APIRET DosSMDoAppReq(PVOID pBlock);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSMGetAppReq(PVOID *ppBlock);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSMGetSGCB(PPVOID, USHORT, USHORT);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSMGetStatus(USHORT, PVOID);
APIRET DosSMInitialize(PSMINITBLOCK64 pInitBlock);
APIRET DosSMOpenDD(void);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSMPMPresent(PUSHORT);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSMParentSwitch(USHORT sgid, USHORT usCX);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSMPause(USHORT);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSMServeAppReq(void);
APIRET DosSMSetSessionType(USHORT, USHORT);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSMSetTitle(PSZ);
APIRET DosSMStart(USHORT, USHORT, USHORT, PVOID, PVOID, PVOID, PVOID, ULONG);
APIRET DosSMSwitch(USHORT, USHORT, ULONG);
APIRET DosSMTerminate(USHORT usAction);
APIRET DosSendSignal(USHORT, USHORT);
APIRET DosSetCp(ULONG ulCodePage);
APIRET DosSetFgnd(USHORT, USHORT);
APIRET DosSetFileMode(PSZ pszFileName, USHORT usAttribute, ULONG ulReserved);
APIRET DosSetMNLockTime(USHORT, USHORT);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSuppressPopUps(ULONG Flag, ULONG Drive);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */
APIRET DosSysCtl(ULONG function, PVOID parameter);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET DosSysTrace(USHORT major, USHORT cpBuf, USHORT minor, PCHAR pBuf);
APIRET DosSystemService(ULONG usCategory, PVOID pRequest, PVOID pResponse);
APIRET DosTrueGetMessage(PVOID msgSeg, PCHAR* pTable, ULONG cTable, PCHAR pBuf, ULONG cbBuf, ULONG msgnumber, PSZ pszFile, PULONG pcbMsg);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
VOID DosSMInitSGCB(void);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */

/* ---- layouts of the 64-bit forms and the records above ---- */
OS2_64_ASSERT(sizeof(PIDINFO) == 6, "PIDINFO");
OS2_64_ASSERT(sizeof(CNPATH) == 11 && sizeof(CNINFO) == 8, "CNPATH, CNINFO");
OS2_64_ASSERT(sizeof(SMINITBLOCK64) == 20 && __builtin_offsetof(SMINITBLOCK64, hevShellRedraw) == 4 &&
              __builtin_offsetof(SMINITBLOCK64, hevShellTerm) == 8 && __builtin_offsetof(SMINITBLOCK64, usReserved1) == 12 &&
              __builtin_offsetof(SMINITBLOCK64, usFlag) == 16, "SMINITBLOCK64");
OS2_64_ASSERT(sizeof(REGISTERDATA64) == 16 && __builtin_offsetof(REGISTERDATA64, DDName) == 8, "REGISTERDATA64");
#ifdef INCL_DOSSEMAPHORES
OS2_64_ASSERT(sizeof(SEMRECORD64) == 16, "SEMRECORD64");
#endif
#ifdef INCL_DOSSESMGR
OS2_64_ASSERT(sizeof(STARTDATA64) == 96 && __builtin_offsetof(STARTDATA64, PgmTitle) == 8 &&
              __builtin_offsetof(STARTDATA64, PgmName) == 16 && __builtin_offsetof(STARTDATA64, InheritOpt) == 48 &&
              __builtin_offsetof(STARTDATA64, IconFile) == 56 && __builtin_offsetof(STARTDATA64, PgmHandle) == 64 &&
              __builtin_offsetof(STARTDATA64, ObjectBuffer) == 80 && __builtin_offsetof(STARTDATA64, ObjectBuffLen) == 88,
              "STARTDATA64");
#endif

/* ---- converting between native and 4-byte pointers ----
 * To the 4-byte form: a pointer at or above 4 GB is never truncated; the conversion raises the access violation
 * 32-bit code would take, not continuable. Back: zero-extension. */
APIRET DosRaiseException(PEXCEPTIONREPORTRECORD64 pexcept);
static inline uint32_t os2_ptr32(const void *p) {
   if ((uintptr_t)p >> 32) {
      EXCEPTIONREPORTRECORD64 av;
      __builtin_memset(&av, 0, sizeof av);
      av.ExceptionNum = XCPT_ACCESS_VIOLATION;
      av.fHandlerFlags = EH_NONCONTINUABLE;
      av.cParameters = 2;
      av.ExceptionInfo[0] = XCPT_UNKNOWN_ACCESS;
      av.ExceptionInfo[1] = (ULONG_PTR)p;
      DosRaiseException(&av);
      __builtin_trap();
   }
   return (uint32_t)(uintptr_t)p;
}
static inline PVOID32  pvoid32_from(const void *p)  { PVOID32 v;  v.p = os2_ptr32(p); return v; }
static inline void    *pvoid32_to(PVOID32 v)        { return (void *)(uintptr_t)v.p; }
static inline PCHAR32  pchar32_from(const CHAR *p)  { PCHAR32 v;  v.p = os2_ptr32(p); return v; }
static inline CHAR    *pchar32_to(PCHAR32 v)        { return (CHAR *)(uintptr_t)v.p; }
static inline PULONG32 pulong32_from(const ULONG *p){ PULONG32 v; v.p = os2_ptr32(p); return v; }
static inline ULONG   *pulong32_to(PULONG32 v)      { return (ULONG *)(uintptr_t)v.p; }
static inline PSZ32    psz32_from(const CHAR *p)    { PSZ32 v;    v.p = os2_ptr32(p); return v; }
static inline PSZ      psz32_to(PSZ32 v)            { return (PSZ)(uintptr_t)v.p; }
static inline PBYTE32  pbyte32_from(const BYTE *p)  { PBYTE32 v;  v.p = os2_ptr32(p); return v; }
static inline BYTE    *pbyte32_to(PBYTE32 v)        { return (BYTE *)(uintptr_t)v.p; }

/* Entries of the 64-bit range IBM declares in no Toolkit header (OS2_64BIT_ABI.md section 2, Contracts): the
 * logging service and the lazy writer's start. */
APIRET LogOpen(PHFILE phf);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET LogClose(HFILE hf);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET LogAddEntries(HFILE hf, ULONG ulService, PVOID pLogEntries);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET LogGetEntries(HFILE hf, ULONG ulService, ULONG ulType, PVOID pLogBuffer, ULONG ulBufferLen);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET LogSetState(HFILE hf, ULONG ulService, ULONG ulState);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET LogSetName(HFILE hf, ULONG ulService, PSZ pszName, ULONG ulArg);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET LogQueryState(HFILE hf, ULONG ulService, PVOID pState);   /* not yet specified: not built (OS2_64BIT_ABI.md section 2) */
APIRET StartLazyWriter(void);   /* contract not yet recorded (OS2_64BIT_ABI.md section 2) */

#ifdef __cplusplus
}
#endif

#endif /* __BSEDOS__ */
