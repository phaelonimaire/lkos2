<!-- SPDX-License-Identifier: CC-BY-4.0 -->
# 64-bit OS/2 Application Binary Interface

**This is not a finalized specification.** Any part of it, including its structures, values and ordinals, may change.

This specification is for x86-64 only; another architecture would get a supplement of its own.

This document specifies what a 64-bit OS/2 program or library can rely on once it is loaded, and what a system must
provide: the entry state, the thread and process blocks, the system API and its forwarder modules, exceptions, threads
and ending, the info segments and environment, where the 64-bit API differs from IBM's, placement, the link base and
binding, and calling 16-bit and 32-bit code. The file format is the *ELF-64 Executable and Library Specification for
64-bit OS/2* (`ELF64_EXECUTABLE_AND_LIBRARY.md`). Structure layouts and prototypes are in the 64-bit headers. How a
particular system implements the API is not part of this document.

The calling convention is the System V x86-64 psABI's. IBM's names, values and layouts are cited to the OS/2 Toolkit
4.5 headers and keep IBM's meanings.

`os2ref/` names the OS/2 reference of the claude-os2-toolkit (https://github.com/phaelonimaire/claude-os2-toolkit),
where an OS/2 behaviour this document relies on and IBM's documentation does not state is recorded with its source.

**Mixed width.** Running 16-bit and 32-bit code is the implementer's choice. A system may run 64-bit programs only;
its loader then refuses a module with a non-empty 16-bit or 32-bit segment, with an error the system chooses. These
parts are the mixed-width part, which only a system that runs 16-bit or 32-bit code provides:

- the 16-bit and 32-bit segments, `.shared16`, the `PF_OS2_ALIAS16` and `PF_OS2_BIGDEF` flags, and the export flags
  `0x0008` and `0x03E0` (`ELF64_EXECUTABLE_AND_LIBRARY.md` sections 3 and 4);
- exceptions across widths (section 4);
- the info segments and the environment below 4 GB, and the 32-bit TIB and PIB (section 6);
- `OBJ_LOW32` and `OBJ_TILE`, the flat forms of selector results, and `PT_16BIT`/`PT_32BIT` (section 7);
- the 4 GB placement rule, and resources below 4 GB and tiled (section 8);
- calling 16-bit and 32-bit code (section 9).

A system that runs 16-bit or 32-bit programs at all, even in processes of their own, provides memory below 4 GB that
programs of both widths can share - `OBJ_TILE` and `OBJ_LOW32` (section 7) - as IBM's `OBJ_TILE` lets a 32-bit
program share memory with a 16-bit one (*Control Program Programming Reference*, `DosAllocMem` and
`DosAllocSharedMem`).

## 1. Entry state and the thread and process blocks

Every entry point is an ordinary SysV function.

| Entry | `rdi` | `rsi` | `rdx` | `rcx` | `[rsp]` returns to | Result |
| --- | --- | --- | --- | --- | --- | --- |
| Program (`e_entry`) | Module handle | `0` (reserved) | Environment | Command line | A routine that calls `DosExit(EXIT_PROCESS, eax)` | `eax` = exit code |
| Library initialisation (`e_entry`) | Module handle | `0` | - | - | The system | `eax`: nonzero = success |
| Library termination (`e_entry`) | Module handle | `1` | - | - | The system | `eax` |
| Thread start (`DosCreateThread`) | The thread parameter, pointer-wide | - | - | - | A routine that calls `DosExit(EXIT_THREAD, eax)` | - |
| Replacement subsystem's entry (`KbdRegister`, `MouRegister`, `VioRegister`) | The function's index | The call's arguments, in its 64-bit order, from `rsi` on | | | The subsystem router | `eax`: `0` handled; `0xFFFFFFFF` the base subsystem is called; any other value is the call's result |

Beyond the SysV entry state, in every case the `GS` base is the thread's `TIB64`; the head of the exception chain is at
`GS:[0]`. At program entry and at library initialisation and termination, every general register the table does not
name is zero.

IBM's 32-bit program and library entries have the same arguments in the same order, every other general register
zero, and the same returns (*OS/2 16/32-bit Linear eXecutable Module Format*, "Program (EXE) startup registers and
Library entry registers"). Two things differ, both deliberately: IBM passes the arguments on the stack, `[ESP+4]`
onward, where the 64-bit entry passes them in the SysV argument registers; and IBM's thread block is at `FS`, with `GS`
0, where the 64-bit `TIB64` is at `GS`.

- **Program:** thread 1, on the stack the header note sizes. The `FS` base is 0, and the x87, SSE and every other
  extended register state are in their initial state (`MXCSR` `0x1F80`). The program is entered only after every
  library initialisation its load owes has returned nonzero; one that returns 0 ends the process with
  `ERROR_INIT_ROUTINE_FAILED` (295) before any program code runs.
- **Library initialisation and termination:** the thread whose call loads or frees the library (thread 1 at the
  process's start and end), on that thread's stack. Termination is called only for a library flagged `E32LIBTERM`
  (section 5).
- **Thread start:** the new thread, on its own stack (section 5), with the `FS` base 0.

A call to the system keeps the caller's `FS` base. OS/2's thread-local storage is `DosAllocThreadLocalMemory`, and
this ABI keeps it: per-thread data is the `TIB64` and `DosAllocThreadLocalMemory`, as IBM's is the TIB and
`DosAllocThreadLocalMemory`. ELF's thread-local storage (`PT_TLS`) is not part of the ABI
(`ELF64_EXECUTABLE_AND_LIBRARY.md` section 7): the system gives `FS` no meaning, offers no way to set it, and runs
nothing on a new thread before its own function. A C runtime keeps its own per-thread state, as IBM's runtimes did -
through its own start routine passed to `DosCreateThread`, its `_beginthread`, or on first use - and a compiler's
thread-local variables (`__thread`, `thread_local`) are the toolchain's, through emulated thread-local storage.

**`TIB64` and `PIB64`.** The 64-bit blocks keep IBM's field order (OS/2 Toolkit 4.5 `bsetib.h`), widen pointers to
8 bytes, and keep `ULONG`s at 4 bytes. `TIB2` is IBM's, unchanged (16 bytes).

| `TIB64` field | Offset |  | `PIB64` field | Offset |
| --- | --- | --- | --- | --- |
| `tib_pexchain` | `0x00` |  | `pib_ulpid` | `0x00` |
| `tib_pstack` | `0x08` |  | `pib_ulppid` | `0x04` |
| `tib_pstacklimit` | `0x10` |  | `pib_hmte` | `0x08` |
| `tib_ptib2` | `0x18` |  | padding | `0x0C` |
| `tib_version` | `0x20` |  | `pib_pchcmd` | `0x10` |
| `tib_ordinal` | `0x24` |  | `pib_pchenv` | `0x18` |
| size | `0x28` |  | `pib_flstatus` | `0x20` |
|  |  |  | `pib_ultype` | `0x24` |
|  |  |  | size | `0x28` |

- `tib_version` is `0x40` in a `TIB64`, so a 64-bit TIB can be told apart from IBM's 32-bit one. `tib2_version` is
  IBM's value, `0x14`, as IBM's kernel sets it (`os2ref/process-thread.md`, the TIB).
- `tib_ordinal` is the system-wide thread slot; `tib2_ultid` is the per-process thread ID.
- `PIB64` has 4 bytes of padding after `pib_hmte`, so the pointers that follow are aligned.

## 2. The system API

A 64-bit program or library calls the system through `DOSCALLS`, the module OS/2's own programs import the system
from. Its 64-bit entries are a range of their own, beside IBM's 16-bit and 32-bit entries: **ordinals above 4096**,
clear of every ordinal IBM assigns (OS/2 Toolkit 4.5 `bseord.h`, whose highest is 999). Each entry is the 64-bit
version of an IBM function, so a 64-bit module makes every system call the same way: it imports the entry from
`DOSCALLS` by ordinal and calls it. An entry of the range is for 64-bit callers only: a 16-bit or 32-bit module's
import of one fails with `ERROR_BAD_EXE_FORMAT` (193).

- **Imports.** A module imports the range by ordinal (`ELF64_EXECUTABLE_AND_LIBRARY.md` section 5), as programs import
  IBM's 32-bit entries. The range has no names, so an import of `DOSCALLS` by name finds no entry, and section 8's
  binding rule applies to it. The slot receives the entry's address, and the call is an ordinary SysV call through
  the slot.
- **Names.** Each entry's name follows IBM's `DOS32` pattern with `64`: `DOS64WRITE`, as IBM's 32-bit form is
  `DOS32WRITE`; for another subsystem, `64` follows the subsystem prefix (`VIO64WRTTTY`, `KBD64CHARIN`). Source code
  calls the function by IBM's name (`DosWrite`), as IBM's headers do.
- **Contracts.** An entry's contract is IBM's for that function, in its 64-bit form. Error codes are IBM's. The
  range covers the whole system, the functions IBM kept to its own components (the session manager, the subsystems)
  included; where IBM published no contract, the entry's contract is the one recorded for it in the toolkit reference
  (`os2ref/`), and an entry whose contract is not yet recorded is marked so in the 64-bit headers.
- **One entry per function.** Where IBM has a 16-bit and a 32-bit entry for one function (`DosWrite`, for instance),
  the range has one: the function's 64-bit version. The range holds every system function a 64-bit caller can use
  with flat pointers. A function whose use requires a 16:16 pointer, a selector or a segment (the 16-bit semaphore
  handles, `DosAllocSeg` and its family, `DosGetProcAddr`, `VioGetPSAddress`) has no entry in the range, and its
  ordinal is unused.
- **Stability.** Until this specification is stable, an entry's ordinal can change; after that, entries are only
  added. An ordinal space will be set aside for experimental entries; its numbers are not chosen yet.

**Types.** The prototypes below use IBM's type names, with these widths in 64-bit code:

- `ULONG`, `APIRET`, `BOOL` and every `LHANDLE`-based handle (`HFILE`, `HMODULE`, `HEV`, ...) are 32-bit. The 16-bit
  handles (`HVIO`, `HKBD`, `HMOU`, `SEL`) are 16-bit. `LONG` is 32-bit. A quantity that is 64-bit in this API is
  `ULONGLONG` or `LONGLONG`; `ULONG_PTR` is pointer-wide.
- Plain pointer types (`PVOID`, `PSZ`, `PULONG`, ...) are 8 bytes. Their 4-byte forms are `PVOID32`, `PSZ32`, ....
- Plain `char` is unsigned, as OS/2's compilers make it, so `CHAR` and `BYTE` (IBM's `char`) hold 0 to 255
  (`os2ref/calling-convention.md`, plain `char`).
- A structure or procedure type keeps IBM's name and IBM's 32-bit layout. Its 64-bit form, where one exists, takes the
  `64` suffix: `TIB64` and `PIB64` (section 1), `CONTEXTRECORD64`, `EXCEPTIONREPORTRECORD64`,
  `EXCEPTIONREGISTRATIONRECORD64`, `EAOP264`, `THREADCREATE64`, `LISTIO64`, `STARTDATA64`, `REGISTERDATA64`,
  `SEMRECORD64`, `SMINITBLOCK64`, `VIOMODEINFO64`, `VIOFONTINFO64`, `VIOPHYSBUF64`, `DosQuerySysState`'s records
  (`QSPTRREC64` and the records it points to, `QSPREC64` to `QSFREC64`), and the procedure types `PFN64`, `PFNTHREAD64`,
  `PFNEXITLIST64`. A 64-bit form widens every pointer field to 8 bytes and keeps IBM's field order. The layouts of these
  64-bit forms are in the 64-bit headers: `bsetib.h`, `bsexcpt.h`, `bsedos.h` and `bsesub.h`.

**Signatures.** Each prototype is IBM's, with memory pointers, memory and file sizes, and returned addresses and sizes
widened to 64 bits. Counts and values that are not memory or file widths keep IBM's widths, and limits stay IBM's.
The large-file pairs collapse into one entry, under IBM's plain name with the large-file signature: `DosOpen`,
`DosSetFilePtr` and the protected-file calls (`DosProtectOpen`, `DosProtectSetFilePtr`, `DosProtectSetFileSize`,
`DosProtectSetFileLocks`) take IBM's `...L` signatures, and `DosListIO` takes `LISTIO64`. `DosRead`, `DosWrite`,
`DosProtectRead` and `DosProtectWrite` take a `ULONGLONG` count; the memory calls, the suballocation calls included,
take `ULONGLONG` sizes.

**The entries.** Each entry's ordinal is in the 64-bit headers' `bseord.h`, as `ORD_` followed by the entry's name
(`ORD_DOS64WRITE`), and its prototype in `bsedos.h` (the `Dos` calls) or `bsesub.h` (the console calls). Where a
forwarder module exports an entry (section 3), `bseord.h` gives that module's ordinal, the one a program imports.

## 3. The forwarder modules

A program imports a subsystem's calls from that subsystem's 64-bit forwarder module, as a 32-bit OS/2 program imports
them from IBM's `VIOCALLS`, `NLS` or `MSG` rather than from `DOSCALLS`. Each forwarder module is the 64-bit twin of
one of IBM's modules:

- It has its own name, never IBM's.
- Its entries are at the IBM module's ordinals. Each is a forwarder (`ELF64_EXECUTABLE_AND_LIBRARY.md` section 4, flag
  `0x0010`) into `DOSCALLS`'s 64-bit range.
- An entry is exported by name where IBM's module has the name in its resident name table, and by ordinal only where
  it does not.
- An IBM entry has a twin entry only where its function has an entry in the range: the console twins carry IBM's
  16-bit console API with flat pointers; `QUECAL64`, `NLS64`, `MSG64` and `SESMGR64` carry only the IBM entries that
  have a 32-bit form.

A program imports a function from the twin of the module whose entry IBM's modules give it, and everything else from
`DOSCALLS`.

**`VIOCAL64`**, the twin of `VIOCALLS`:

| Ordinal | Name | Exported by name | Forwards to |
| --- | --- | --- | --- |
| 1 | `VIOENDPOPUP` | yes | `DOSCALLS.4478` |
| 2 | `VIOGETPHYSBUF` | yes | `DOSCALLS.4479` |
| 3 | `VIOGETANSI` | yes | `DOSCALLS.4480` |
| 4 | `VioFree` | no | `DOSCALLS.4481` |
| 5 | `VIOSETANSI` | yes | `DOSCALLS.4482` |
| 6 | `VIODEREGISTER` | yes | `DOSCALLS.4483` |
| 7 | `VIOSCROLLUP` | yes | `DOSCALLS.4484` |
| 8 | `VIOPRTSC` | yes | `DOSCALLS.4485` |
| 9 | `VIOGETCURPOS` | yes | `DOSCALLS.4486` |
| 10 | `VIOWRTCELLSTR` | yes | `DOSCALLS.4487` |
| 11 | `VIOPOPUP` | yes | `DOSCALLS.4488` |
| 12 | `VIOSCROLLRT` | yes | `DOSCALLS.4489` |
| 13 | `VIOWRTCHARSTR` | yes | `DOSCALLS.4490` |
| 15 | `VIOSETCURPOS` | yes | `DOSCALLS.4491` |
| 18 | `VIOSCRUNLOCK` | yes | `DOSCALLS.4492` |
| 19 | `VIOWRTTTY` | yes | `DOSCALLS.4493` |
| 21 | `VIOGETMODE` | yes | `DOSCALLS.4494` |
| 22 | `VIOSETMODE` | yes | `DOSCALLS.4495` |
| 23 | `VIOSCRLOCK` | yes | `DOSCALLS.4496` |
| 24 | `VIOREADCELLSTR` | yes | `DOSCALLS.4497` |
| 25 | `VIOSAVREDRAWWAIT` | yes | `DOSCALLS.4498` |
| 26 | `VIOWRTNATTR` | yes | `DOSCALLS.4499` |
| 27 | `VIOGETCURTYPE` | yes | `DOSCALLS.4500` |
| 28 | `VIOSAVREDRAWUNDO` | yes | `DOSCALLS.4501` |
| 29 | `VIOGETFONT` | yes | `DOSCALLS.4502` |
| 30 | `VIOREADCHARSTR` | yes | `DOSCALLS.4503` |
| 31 | `VIOGETBUF` | yes | `DOSCALLS.4504` |
| 32 | `VIOSETCURTYPE` | yes | `DOSCALLS.4505` |
| 33 | `VIOSETFONT` | yes | `DOSCALLS.4506` |
| 35 | `VIOMODEUNDO` | yes | `DOSCALLS.4508` |
| 37 | `VIOMODEWAIT` | yes | `DOSCALLS.4510` |
| 40 | `VIOGETCP` | yes | `DOSCALLS.4511` |
| 42 | `VIOSETCP` | yes | `DOSCALLS.4512` |
| 43 | `VIOSHOWBUF` | yes | `DOSCALLS.4513` |
| 44 | `VIOSCROLLLF` | yes | `DOSCALLS.4514` |
| 45 | `VIOREGISTER` | yes | `DOSCALLS.4515` |
| 46 | `VIOGETCONFIG` | yes | `DOSCALLS.4516` |
| 47 | `VIOSCROLLDN` | yes | `DOSCALLS.4517` |
| 48 | `VIOWRTCHARSTRATT` | yes | `DOSCALLS.4518` |
| 49 | `VIOGETSTATE` | yes | `DOSCALLS.4519` |
| 50 | `VIOPRTSCTOGGLE` | yes | `DOSCALLS.4520` |
| 51 | `VIOSETSTATE` | yes | `DOSCALLS.4521` |
| 52 | `VIOWRTNCELL` | yes | `DOSCALLS.4522` |
| 53 | `VIOWRTNCHAR` | yes | `DOSCALLS.4523` |
| 54 | `VioShellInit` | no | `DOSCALLS.4524` |
| 55 | `VIOASSOCIATE` | yes | `DOSCALLS.4525` |
| 56 | `VIOCREATEPS` | yes | `DOSCALLS.4526` |
| 57 | `VIODELETESETID` | yes | `DOSCALLS.4527` |
| 58 | `VIOGETDEVICECELLSIZE` | yes | `DOSCALLS.4528` |
| 59 | `VIOGETORG` | yes | `DOSCALLS.4529` |
| 60 | `VIOCREATELOGFONT` | yes | `DOSCALLS.4530` |
| 61 | `VIODESTROYPS` | yes | `DOSCALLS.4531` |
| 62 | `VIOQUERYSETIDS` | yes | `DOSCALLS.4532` |
| 63 | `VIOSETORG` | yes | `DOSCALLS.4533` |
| 64 | `VIOQUERYFONTS` | yes | `DOSCALLS.4534` |
| 65 | `VIOSETDEVICECELLSIZE` | yes | `DOSCALLS.4535` |
| 66 | `VIOSHOWPS` | yes | `DOSCALLS.4536` |
| 68 | `VioQueryConsole` | no | `DOSCALLS.4538` |
| 69 | `VioRedrawSize` | no | `DOSCALLS.4539` |
| 70 | `VIOGLOBALREG` | yes | `DOSCALLS.4540` |
| 72 | `XVIOCHECKCHARTYPE` | yes | `DOSCALLS.4544` |
| 75 | `VIOCHECKCHARTYPE` | yes | `DOSCALLS.4544` |

**Deferred:** ordinals 55-66, IBM's AVIO entries (`VioAssociate` to `VioShowPS`, OS/2 Toolkit 4.5 `pmavio.h`), work
on a Presentation Manager presentation space. They are deferred until a 64-bit Presentation Manager is specified.

**`KBDCAL64`**, the twin of `KBDCALLS`:

| Ordinal | Name | Exported by name | Forwards to |
| --- | --- | --- | --- |
| 1 | `KBDSETCUSTXT` | yes | `DOSCALLS.4453` |
| 3 | `KBDGETCP` | yes | `DOSCALLS.4455` |
| 4 | `KBDCHARIN` | yes | `DOSCALLS.4456` |
| 5 | `KBDSETCP` | yes | `DOSCALLS.4457` |
| 6 | `KBDLOADINSTANCE` | yes | `DOSCALLS.4458` |
| 7 | `KBDSYNCH` | yes | `DOSCALLS.4459` |
| 8 | `KBDREGISTER` | yes | `DOSCALLS.4460` |
| 9 | `KBDSTRINGIN` | yes | `DOSCALLS.4461` |
| 10 | `KBDGETSTATUS` | yes | `DOSCALLS.4462` |
| 11 | `KBDSETSTATUS` | yes | `DOSCALLS.4463` |
| 12 | `KBDGETFOCUS` | yes | `DOSCALLS.4464` |
| 13 | `KBDFLUSHBUFFER` | yes | `DOSCALLS.4465` |
| 14 | `KBDXLATE` | yes | `DOSCALLS.4466` |
| 15 | `KBDSWITCHFGND` | yes | `DOSCALLS.4467` |
| 16 | `KBDSHELLINIT` | yes | `DOSCALLS.4468` |
| 17 | `KBDCLOSE` | yes | `DOSCALLS.4469` |
| 18 | `KBDFREEFOCUS` | yes | `DOSCALLS.4470` |
| 19 | `KBDFREE` | yes | `DOSCALLS.4471` |
| 20 | `KBDDEREGISTER` | yes | `DOSCALLS.4472` |
| 21 | `KBDSETFGND` | yes | `DOSCALLS.4473` |
| 22 | `KBDPEEK` | yes | `DOSCALLS.4474` |
| 23 | `KBDOPEN` | yes | `DOSCALLS.4475` |
| 24 | `KBDGETHWID` | yes | `DOSCALLS.4476` |
| 25 | `KBDSETHWID` | no | `DOSCALLS.4477` |

**`MOUCAL64`**, the twin of `MOUCALLS`:

| Ordinal | Name | Exported by name | Forwards to |
| --- | --- | --- | --- |
| 1 | `MOUGETPTRSHAPE` | yes | `DOSCALLS.4427` |
| 2 | `MOUSETPTRSHAPE` | yes | `DOSCALLS.4428` |
| 3 | `MOUGETNUMMICKEYS` | yes | `DOSCALLS.4429` |
| 5 | `MouShellInit` | no | `DOSCALLS.4431` |
| 6 | `MOUGETSCALEFACT` | yes | `DOSCALLS.4432` |
| 7 | `MOUFLUSHQUE` | yes | `DOSCALLS.4433` |
| 8 | `MOUGETNUMBUTTONS` | yes | `DOSCALLS.4434` |
| 9 | `MOUCLOSE` | yes | `DOSCALLS.4435` |
| 11 | `MOUSETSCALEFACT` | yes | `DOSCALLS.4437` |
| 13 | `MOUGETNUMQUEEL` | yes | `DOSCALLS.4438` |
| 14 | `MOUDEREGISTER` | yes | `DOSCALLS.4439` |
| 15 | `MOUGETEVENTMASK` | yes | `DOSCALLS.4440` |
| 16 | `MOUSETEVENTMASK` | yes | `DOSCALLS.4441` |
| 17 | `MOUOPEN` | yes | `DOSCALLS.4442` |
| 18 | `MOUREMOVEPTR` | yes | `DOSCALLS.4443` |
| 19 | `MOUGETPTRPOS` | yes | `DOSCALLS.4444` |
| 20 | `MOUREADEVENTQUE` | yes | `DOSCALLS.4445` |
| 21 | `MOUSETPTRPOS` | yes | `DOSCALLS.4446` |
| 22 | `MOUGETDEVSTATUS` | yes | `DOSCALLS.4447` |
| 23 | `MOUSYNCH` | yes | `DOSCALLS.4448` |
| 24 | `MOUREGISTER` | yes | `DOSCALLS.4449` |
| 25 | `MOUSETDEVSTATUS` | yes | `DOSCALLS.4450` |
| 26 | `MOUDRAWPTR` | yes | `DOSCALLS.4451` |
| 27 | `MOUINITREAL` | yes | `DOSCALLS.4452` |
| 29 | `MOUGETTHRESHOLD` | yes | `DOSCALLS.4430` |
| 30 | `MOUSETTHRESHOLD` | yes | `DOSCALLS.4436` |

**`QUECAL64`**, the twin of `QUECALLS`:

| Ordinal | Name | Exported by name | Forwards to |
| --- | --- | --- | --- |
| 9 | `DosReadQueue` | no | `DOSCALLS.4392` |
| 10 | `DosPurgeQueue` | no | `DOSCALLS.4393` |
| 11 | `DosCloseQueue` | no | `DOSCALLS.4394` |
| 12 | `DosQueryQueue` | no | `DOSCALLS.4395` |
| 13 | `DosPeekQueue` | no | `DOSCALLS.4396` |
| 14 | `DosWriteQueue` | no | `DOSCALLS.4397` |
| 15 | `DosOpenQueue` | no | `DOSCALLS.4398` |
| 16 | `DosCreateQueue` | no | `DOSCALLS.4399` |

**`NLS64`**, the twin of `NLS`:

| Ordinal | Name | Exported by name | Forwards to |
| --- | --- | --- | --- |
| 5 | `DosQueryCtryInfo` | no | `DOSCALLS.4350` |
| 6 | `DosQueryDBCSEnv` | no | `DOSCALLS.4351` |
| 7 | `DosMapCase` | no | `DOSCALLS.4352` |
| 8 | `DosQueryCollate` | no | `DOSCALLS.4353` |

**`MSG64`**, the twin of `MSG`:

| Ordinal | Name | Exported by name | Forwards to |
| --- | --- | --- | --- |
| 4 | `DosInsertMessage` | no | `DOSCALLS.4347` |
| 5 | `DosPutMessage` | no | `DOSCALLS.4348` |
| 6 | `DosTrueGetMessage` | no | `DOSCALLS.4576` |
| 8 | `DosIQueryMessageCp` | no | `DOSCALLS.4349` |

**`SESMGR64`**, the twin of `SESMGR`:

| Ordinal | Name | Exported by name | Forwards to |
| --- | --- | --- | --- |
| 36 | `DosSMSetSessionType` | no | `DOSCALLS.4426` |
| 37 | `DosStartSession` | no | `DOSCALLS.4400` |
| 38 | `DosSelectSession` | no | `DOSCALLS.4401` |
| 39 | `DosSetSession` | no | `DOSCALLS.4402` |
| 40 | `DosStopSession` | no | `DOSCALLS.4403` |

## 4. Exceptions

A 64-bit thread's exceptions work as IBM's 32-bit ones do (OS/2 Toolkit 4.5 `bsexcpt.h`; *Control Program Programming
Guide*, "Exception Management"): a chain of registration records per thread, walked newest first, each handler
returning a disposition. IBM's exception numbers, handler flags (`EH_*`), dispositions and `ExceptionInfo` meanings
are unchanged. What changes is the width of the records and where the chain starts.

**The chain.** The head of a thread's chain is the `TIB64`'s `tib_pexchain`, at `GS:[0]` (section 1). Each link is an
`EXCEPTIONREGISTRATIONRECORD64`: `prev_structure`, the next-older record, then `ExceptionHandler`. The chain ends at
`END_OF_CHAIN64`, `-1`.

- `DosSetExceptionHandler` links the record at the head and returns 0, with no check.
- `DosUnsetExceptionHandler` unlinks the record wherever it is on the chain and returns 0; it returns 87
  (`ERROR_INVALID_PARAMETER`) for `-1`, for an empty chain, and for a record not on the chain.

**The records.** Their layouts are the 64-bit headers' `bsexcpt.h`.

- `EXCEPTIONREPORTRECORD64` has IBM's fields in IBM's order, with `NestedExceptionReportRecord`, `ExceptionAddress`
  and each `ExceptionInfo` entry 8 bytes. Addresses in `ExceptionInfo` are linear 64-bit addresses.
- `CONTEXTRECORD64` has IBM's sections in IBM's order, selected by IBM's `CONTEXT_*` flags:
  - `CONTEXT_FLOATING_POINT`: the 512-byte `FXSAVE` area (x87, SSE, MXCSR);
  - `CONTEXT_SEGMENTS`: the `GS`, `FS`, `ES` and `DS` selectors, then the `FS` and `GS` bases;
  - `CONTEXT_INTEGER`: IBM's six in IBM's order (`RDI`, `RSI`, `RAX`, `RBX`, `RCX`, `RDX`), then `R8` to `R15`;
  - `CONTEXT_CONTROL`: `RBP`, `RIP`, `CS`, `RFLAGS`, `RSP`, `SS`.

**The handler** is an ordinary SysV function:

```c
ULONG handler(PEXCEPTIONREPORTRECORD64, PEXCEPTIONREGISTRATIONRECORD64, PCONTEXTRECORD64, PVOID);
```

It is called with the report, its own registration record, the context, and 0. IBM's fourth parameter is the dispatcher
context (OS/2 Toolkit 4.5 `bsexcpt.h`); what IBM passes there is not established. It returns `XCPT_CONTINUE_SEARCH` or
`XCPT_CONTINUE_EXECUTION`; any other value is IBM's invalid disposition, which raises `XCPT_INVALID_DISPOSITION`.
`XCPT_CONTINUE_STOP` (OS/2 Toolkit 4.5 `bsexcpt.h`) is `DosDebug`'s `DBG_C_Continue` value, a debugger's answer, not a
handler's (*Control Program Programming Reference*, `DosDebug`); a handler that returns it raises
`XCPT_INVALID_DISPOSITION`, as IBM's documentation gives for any value but the two.

**The walk** is OS/2's, as a program observes it:

- Each handler is called in turn, newest first, until one returns `XCPT_CONTINUE_EXECUTION`. A report flagged
  `EH_SIGFTERM` goes to every handler: a handler's `XCPT_CONTINUE_EXECUTION` counts as `XCPT_CONTINUE_SEARCH`
  (`os2ref/exceptions.md`, handler flags).
- A record is used only if it lies on the thread's stack, or else can be read, and its handler can be read. A record
  that fails this ends the walk.
- Within the stack, and within everything outside it, the chain ascends. A chain out of order ends the thread.
- `EH_NONCONTINUABLE` is kept across each call. `XCPT_CONTINUE_EXECUTION` from a handler of a noncontinuable exception,
  or during an unwind, counts as `XCPT_CONTINUE_SEARCH`.
- A handler may not change the context of `XCPT_ASYNC_PROCESS_TERMINATE` or `XCPT_SIGNAL`: whatever it writes there is
  discarded.

**A fault** is delivered on the faulting thread itself, on its stack, below its 128-byte red zone.

- The number, `ExceptionInfo` and `ExceptionAddress` are IBM's for the exception. `ExceptionAddress` is the faulting
  instruction for a fault; for a trap - `XCPT_BREAKPOINT`, `XCPT_SINGLE_STEP` - it is the instruction after, where the
  context's `RIP` also points; for an x87 error, it is the waiting instruction at which the error was reported
  (`os2ref/exceptions.md`, floating-point and breakpoint exceptions).
- The context has control, integer and segments (`ContextFlags` 7), as IBM's fault context has.
- An x87 error is reported as one of IBM's seven `XCPT_FLOAT_*` exceptions, chosen from the status word as IBM's is
  (`os2ref/exceptions.md`, floating-point and breakpoint exceptions). Its context adds the floating-point section
  (`ContextFlags` `0xF`): the `FXSAVE` area at the error, the exception bits still set in the status word, as IBM's
  `FNSAVE` image has them. The handler runs with the x87 reinitialised, as IBM's does; the rest of the floating-point
  and vector state is as it was.
- An unmasked SSE floating-point exception is `XCPT_ILLEGAL_INSTRUCTION` at the SSE instruction, with no
  floating-point section, as on OS/2, which leaves the processor's SSE exceptions undelivered as such.
- Otherwise, the thread's floating-point and vector state, at whatever width the processor has, is preserved by the
  system across the handlers and not carried in the context, as IBM's system restores a thread's floating-point state
  itself (`os2ref/exceptions.md`, how dispatch runs): the thread resumes with it as it was at the exception.
- Handlers are entered with the direction flag clear.

**`DosRaiseException`** raises on the calling thread:

- `ExceptionAddress` is set to the call's return address, and `fHandlerFlags` is kept to `EH_NONCONTINUABLE`,
  `EH_STACK_INVALID` and `EH_SIGFTERM` (`0x29`).
- The context has control, integer and segments (`ContextFlags` `7`), with `RAX` 0. A raise captures no
  floating-point section, so a handler's `CONTEXT_FLOATING_POINT` is ignored for it.
- A report flagged `EH_STACK_INVALID` reaches no handler: the default action follows.
- Continued, the call returns 0.
- A report the call cannot write raises a continuable write access violation at the call, as a
  32-bit caller's `DosRaiseException` does on OS/2; it is not answered with 87.

**Resuming.** On `XCPT_CONTINUE_EXECUTION`, the thread resumes from its state at the exception, overlaid with only
the sections the context's `ContextFlags` select:

- `CONTEXT_CONTROL`: `RIP`, `RSP`, `RBP` and `RFLAGS`; of `RFLAGS`, only the bits in `0xCD5` (`CF`, `PF`, `AF`, `ZF`,
  `SF`, `DF`, `OF`) come from the context, as IBM merges `EFLAGS`;
- `CONTEXT_INTEGER`: the other general registers, `R8` to `R15` included;
- `CONTEXT_SEGMENTS`: the `FS` and `GS` bases;
- `CONTEXT_FLOATING_POINT`: the `FXSAVE` area, where the exception captured one (an x87 error's). A handler clears
  the exception bits it has dealt with in the area's status word, leaves the flag set, and continues; with the flag
  cleared, the thread resumes with the x87 as the handler found it, reinitialised.

A section whose flag is clear keeps the state at the exception, the floating-point state included (for an x87 error,
the reinitialised x87). Continuing an
`XCPT_SIGNAL` acknowledges the signal, as IBM's does.

**`DosUnwindException(phandler, pTargetIP, pERepRec)`** follows IBM's unwind:

- Every handler above `phandler` is called with the report and `EH_UNWINDING` set, then unlinked. `phandler` 0
  (`UNWIND_ALL`) unwinds the whole chain with `EH_EXIT_UNWIND` set as well, and the thread ends. `phandler`
  `END_OF_CHAIN64` also unwinds the whole chain, with `EH_UNWINDING` alone, and control then passes to `pTargetIP`, as
  IBM's does for `END_OF_CHAIN` (`os2ref/exceptions.md`, what `DosUnwindException` resumes).
- With `pERepRec` NULL the report is `XCPT_UNWIND`, its `ExceptionAddress` the call's return address.
- Control then passes to `pTargetIP` in the caller's context: its registers, `RBP` and `RSP` after the call, with
  `RAX` 0. The arithmetic flags are not the caller's: `ZF` and `PF` are set, and `CF`, `AF`, `SF` and `OF` clear, as
  IBM's unwind leaves them (measured on OS/2 4.50: `AH` 0x46 at the target).
- A `phandler` not on the chain unwinds nothing and raises `XCPT_INVALID_UNWIND_TARGET`, noncontinuable.
- A report flagged `EH_STACK_INVALID` unwinds nothing; the call returns 1.

**When no handler continues**, IBM's default action applies:

- A continuable exception whose number does not have both severity bits set continues: the thread resumes from the
  context as the handlers left it (`os2ref/exceptions.md`, when no handler takes the fault).
- `XCPT_PROCESS_TERMINATE`, or a report flagged `EH_STACK_INVALID`, ends the thread (`TC_EXIT`, 0); the last thread's
  ending ends the process.
- `XCPT_ASYNC_PROCESS_TERMINATE` ends the thread; the last thread out ends the process with the code the terminating
  thread recorded.
- `XCPT_SIGNAL` for `XCPT_SIGNAL_KILLPROC`, `XCPT_SIGNAL_INTR` or `XCPT_SIGNAL_BREAK` ends the process with
  `TC_KILLPROCESS`; its exit lists run.
- Anything else ends the process with `TC_EXCEPTION`, its result the exception number's low word.

Before the process ends in the last two cases, the dying thread's chain is offered `XCPT_PROCESS_TERMINATE`,
noncontinuable. An unhandled `XCPT_PROCESS_TERMINATE` or `XCPT_ASYNC_PROCESS_TERMINATE` runs the exit unwind
(`XCPT_UNWIND` with `EH_UNWINDING`, `EH_EXIT_UNWIND` and `EH_NESTED_CALL`) before the thread ends. A thread that calls
`DosExit` offers its chain `XCPT_PROCESS_TERMINATE` the same way before it ends; a thread running the exit list
offers nothing.

**Across widths** (the mixed-width part, introduction). A call that crosses widths leaves a crossing record on the
called side's chain, as IBM's thunks do. A fault in the called code goes first to the handlers registered since the
crossing. If a search reaches the crossing record, the records registered since the crossing are unwound
(`EH_UNWINDING`), the call is ended, and the exception is raised again on the calling side, noncontinuable, with
`ExceptionAddress` the crossing's. No context is converted between widths. An unwind across a crossing, a `longjmp`
included, unwinds the records on both sides.

## 5. Threads and ending

Threads, `DosExit` and the exit list keep IBM's contracts (*Control Program Programming Reference*, `DosCreateThread`,
`DosExit`, `DosExitList`). What follows is what the 64-bit forms add or fix.

**`DosCreateThread(PTID ptid, PFNTHREAD64 pfn, ULONG_PTR param, ULONG flag, ULONG cbStack)`**

- The thread function is `VOID APIENTRY fn(ULONG_PTR)` (`FNTHREAD64`): `param` is pointer-wide, and is passed to it
  unchanged.
- `flag` takes `CREATE_READY` or `CREATE_SUSPENDED`, with `STACK_SPARSE` or `STACK_COMMITTED`; any other bit is 87
  (`ERROR_INVALID_PARAMETER`).
- `cbStack` 0 is 87, as on OS/2, which does not apply the documented 4 KB default. The size is rounded up to a whole
  page, and the stack is a memory object of its own.
- The new thread's `TIB64` has an empty exception chain (`tib_pexchain` -1), `tib_pstack` and `tib_pstacklimit` the
  stack's bounds, and `tib_ordinal` its system-wide slot. Its `TIB2` has its thread ID, its creator's priority, and
  must-complete count and force flag 0.
- The thread starts in `pfn` with the entry state of section 1, `param` in `RDI`. Its return address is a routine that
  calls `DosExit(EXIT_THREAD, eax)`.

**`DosExit(ULONG action, ULONG result)`**

- The calling thread's exception chain is first offered `XCPT_PROCESS_TERMINATE` (section 4).
- `EXIT_THREAD` ends the calling thread; thread 1's ending ends the process.
- `EXIT_PROCESS` ends the process with `result`. Thread 1 runs the exit list once every other thread has ended.

**The exit list.** `DosExitList(ULONG ordercode, PFNEXITLIST64 pfn)`.

- The routine is `VOID APIENTRY routine(ULONG)` (`FNEXITLIST64`), called with the termination code in `EDI`.
- It starts on the program's initial stack, reset, with every other general register zero and the direction flag
  clear. Its return address continues the list, as `DosExitList(EXLST_EXIT)` does.
- The order byte (`ordercode`'s high byte) sorts the routines, lowest first, and among routines of one order the one
  added last runs first. A routine added with `0x80` set in the function code runs before every routine added
  without it.
- After the last routine, the termination of each loaded library flagged `E32LIBTERM` (`TERMINSTANCE`) runs (its
  entry with `RSI` 1, section 1), dependants first, as IBM's (`os2ref/module-dll.md`, which DLLs get a termination
  call); a library without the flag gets no call, at the process's end or at `DosFreeModule`.
- `DosExitList(EXLST_EXIT)` inside the list ends the running routine, and the list goes on; outside the list it
  returns 1 (`ERROR_INVALID_FUNCTION`).
- A routine that ends otherwise - by `DosExit`, or by an exception no handler continues - ends that routine only: the
  list goes on, and the process keeps the code of its first ending.

## 6. The info segments, the environment and system values

**The info segments.** Every process, 64-bit included, has IBM's global info segment and IBM's 44-byte SMP local info
segment, with IBM's layouts - below 4 GB in a system that runs 16-bit or 32-bit code (the mixed-width part,
introduction). The 64-bit `DosGetInfoSeg(PPVOID ppGlobal, PPVOID ppLocal)` returns flat
pointers to the two, where IBM's returns two selectors. In a 64-bit process:

- the local segment's seven fields IBM derives from the program file - `selEnvironment`, `offCmdLine`,
  `cbDataSegment`, `cbStack`, `cbHeap`, `hmod`, `selDS` - are 0;
- `LIS_pTIB` and `LIS_pPIB` are the thread's 32-bit TIB and the process's 32-bit PIB, which every thread and process
  has from its start, beside its `TIB64` and `PIB64`.

**The environment and command line** are IBM's block: the environment strings, an empty string, the program name, then
the arguments. They are one memory object of their own, below 4 GB, read/write, its size the block's rounded up to
64 KB, only the block's pages committed: a program grows its environment by committing inside the object.
`pib_pchenv` and `pib_pchcmd` point into it, and so do the program entry's `rdx` and `rcx` (section 1).

**`DosQuerySysInfo(ULONG iStart, ULONG iLast, PVOID pBuf, ULONG cbBuf)`** keeps IBM's indices, but each value is a
`ULONGLONG`: `pBuf` receives `iLast - iStart + 1` 8-byte values, and `cbBuf`, in bytes, must hold them all, or the call
returns `ERROR_BUFFER_OVERFLOW` (111). IBM's values are `ULONG`s (*Control Program Programming Reference*,
`DosQuerySysInfo`); the 64-bit values are 8 bytes, deliberately, so that values describing the 64-bit address space fit.
The indices, the byte count in `cbBuf` and `ERROR_BUFFER_OVERFLOW` are IBM's. In a 64-bit program's process three
indices describe its address space (section 8), as IBM's describe a 32-bit program's: `QSV_MAXHPRMEM` the free space
for its private memory, `QSV_MAXHSHMEM` the free space for shared memory, and `QSV_VIRTUALADDRESSLIMIT` the top of the
address space it can use, in MB - values the system chooses, as IBM's limit is a per-machine value
(`os2ref/infoseg.md`, `QSV_VIRTUALADDRESSLIMIT`). Every other index keeps IBM's meaning.

## 7. Where the 64-bit API differs from IBM's

Section 2's rule (IBM's contract in its 64-bit form) has these additions. Memory placement and the address-space
values follow the process's kind, not the width of the calling code: they are this document's in a 64-bit program's
process, and IBM's - the arenas below 4 GB - in a 16-bit or 32-bit program's process, 64-bit code running there (a
64-bit library serving it) included.

**Memory.**

- In a 64-bit program's process, `DosAllocMem` places an object where the system chooses; `OBJ_ANY` changes nothing.
- `OBJ_LOW32` (`0x1000`, new; the mixed-width part, introduction) places it below 4 GB, in the low private arena,
  where every 64 KB tile has its selector, so 16/32-bit code can use it; it is a flag of the 64-bit API, and a call
  through IBM's 16-bit or 32-bit entries that passes it gets 87. `OBJ_TILE` in the 64-bit API does the same. `OBJ_ANY`
  with `OBJ_TILE` is 87 (`ERROR_INVALID_PARAMETER`).
- In a 64-bit program's process, `DosAllocSharedMem` places an object at the same address in every process that holds
  it; with `OBJ_TILE` or `OBJ_LOW32`, below 4 GB, tiled.

**Module entries.** `DosQueryProcType` returns `PT_64BIT` (2, new) for an entry in a 64-bit module's 64-bit code, and
`PT_16BIT` or `PT_32BIT` for an entry in its 16-bit or 32-bit code (section 9).

**Module type.** `DosQueryAppType` reports a 64-bit module from its header note's module flags, as it reports an LX
module from its own, with `FAPPTYP_64BIT` (`0x8000`, new; unused in IBM's `FAPPTYP_*` set) in place of
`FAPPTYP_32BIT`, as `PT_64BIT` takes the place of `PT_32BIT`.

**Module objects.** `DosQueryModFromEIP` and `DosQuerySysState` report a 64-bit module's objects
(`ELF64_EXECUTABLE_AND_LIBRARY.md` section 3): `DosQueryModFromEIP` numbers them from 0, as IBM's does, and
`DosQuerySysState` lists them in that order, each segment's flags given as IBM's object flags (`OBJREAD`, `OBJWRITE`,
`OBJEXEC`, `OBJSHARED` from `PF_OS2_SHARED`, `OBJALIAS16`, `OBJBIGDEF`).

**Deferred.** `DosDebug` for a 64-bit debuggee: IBM's debug buffer (`uDB`) has 32-bit registers only, and its 64-bit
form is not yet specified.

**Flat forms of selector results** (the mixed-width part, introduction). Where IBM's function returns a selector or a
16:16 address, its 64-bit form returns a flat pointer to the same thing, below 4 GB:

| Function | IBM returns | The 64-bit form returns |
| --- | --- | --- |
| `DosGetInfoSeg` | Two selectors | Two flat pointers (section 6) |
| `VioGetBuf` | A 16:16 address of the logical video buffer, in a `ULONG` | A flat pointer to it |
| `DosSMGetSGCB` | A 16:16 address of the screen group control block | A flat pointer to it |

`DosSMInitialize` takes one flat pointer to an `SMINITBLOCK64`, and no saved-frame parameter.

**64-bit structure forms.** The VIO calls that take a structure with an embedded pointer take its 64-bit form:
`VioGetPhysBuf` (`VIOPHYSBUF64`), `VioGetMode` and `VioSetMode` (`VIOMODEINFO64`), `VioGetFont` and `VioSetFont`
(`VIOFONTINFO64`), `VioGetState` and `VioSetState` for request type 3 (`VIOCOLORREG64`). Their layouts are in
`bsesub.h`.

## 8. Placement, the link base and binding

**Placement is the system's.** Where modules, stacks and memory lie, the boundaries between arenas, and the top of the
address space are the system's to choose. What a module relies on is:

- a library is loaded once for the whole system, at the same address in every process: its shared segments are one
  copy, and they hold pointers into the library and into each other;
- shared memory is at the same address in every process that holds it;
- memory that 16-bit or 32-bit code reaches is below 4 GB (the mixed-width part, introduction).

**Preferred addresses.** A module is linked at its preferred address (`ELF64_EXECUTABLE_AND_LIBRARY.md` section 7): a
program with 16-bit or 32-bit code at `0x10000`, the bottom of OS/2's private arena, where an LX program's first
object is (*OS/2 Debugging Handbook*, Volume 1, "Private arenas are assigned an initial address range from 64K to
64MB", and its `.lmo` displays of `PMSHELL.EXE`, object 1 at `00010000`); a program without at `0x1_0000_0000`; a
library at `0`. The system loads each module at its preferred address where it can, and otherwise places it.

**The 4 GB rule** (the mixed-width part, introduction). A module that crosses widths carries its crossing code itself:
its 16-bit and 32-bit code - thunks to call 16/32-bit code, and entry points for 16/32-bit callers - is in its own
16-bit and 32-bit segments (`PF_OS2_ALIAS16`, `PF_OS2_BIGDEF`), as an LX module's is in objects of that width. A
module with a non-empty segment flagged `PF_OS2_ALIAS16` or `PF_OS2_BIGDEF` - its 16/32-bit code, or `.shared16` data
16-bit code addresses - is placed whole below 4 GB, where 16/32-bit code can reach it; any other module is placed
above 4 GB.

Every segment starts on a 64 KB boundary (`ELF64_EXECUTABLE_AND_LIBRARY.md` section 3), so each 16-bit or 32-bit
segment below 4 GB is on tiles of its own.

**Resources** (below 4 GB: the mixed-width part, introduction). The resource segment's objects
(`ELF64_EXECUTABLE_AND_LIBRARY.md` section 6) are not used at the segment's address. The system places each object
below 4 GB, read-only and tiled, as IBM places its resource objects (`OBJRSRC`): a library's once, in the low shared
arena, at the same address in every process; a program's in its low private arena. A preload object is placed when the
module loads, any other when `DosGetResource` first asks for a resource in it; `DosGetResource` returns the resource's
address within its object.

**Binding.** An import whose module is found but whose entry is not does not fail the load: the import's first use
ends the process with `TC_HARDERROR`, result 14, as OS/2's loader ends a process when it first applies such a fixup
(`os2ref/module-dll.md`, `DosLoadModule`). A module that cannot be found fails the load with
`ERROR_FILE_NOT_FOUND` (2).

## 9. Calling 16-bit and 32-bit code

This section is the mixed-width part (introduction).

A 64-bit module may import an entry of a 16-bit or 32-bit (NE or LX) module. Its slot receives the entry's flat
address - for a 16-bit entry, the flat address of its tile's selector and offset - and that address is 16/32-bit code:
a 64-bit caller reaches it only through a thunk, and `DosQueryProcType` reports `PT_16BIT` or `PT_32BIT` for it. How
thunks are built is not part of this document.

A 16-bit or 32-bit module's import of a 64-bit module's entry gets: for an entry in a 16-bit segment, its tile's
selector and offset; for one in a 32-bit segment, or data below 4 GB, its flat address; for a constant, its value.
An entry in 64-bit code, or anywhere above 4 GB, fails with `ERROR_BAD_EXE_FORMAT` (193).

A 64-bit library serves 16-bit or 32-bit callers from its `.text16` and `.text32` segments, which place it below 4 GB
(section 8).

## 10. Constants

| Name | Value | Where |
| --- | --- | --- |
| `TIB64`, `PIB64` size | `0x28`, `0x28` | Section 1 |
| `TIB2` size | 16 bytes | Section 1 |
| `TIB64` `tib_version` | `0x40` | Section 1 |
| `TIB2` `tib2_version` | `0x14` (IBM's) | Section 1 |
| System API: module, its 64-bit range | `DOSCALLS`, ordinals above `4096` | Section 2 |
| `END_OF_CHAIN64` | `-1` | Section 4 |
| Fault and raise context flags | `7` | Section 4 |
| `RFLAGS` bits a handler may change | `0xCD5` | Section 4 |
| Forwarder modules | `VIOCAL64`, `KBDCAL64`, `MOUCAL64`, `QUECAL64`, `NLS64`, `MSG64`, `SESMGR64` | Section 3 |
| `DosQuerySysInfo` value size | 8 bytes | Section 6 |
| `OBJ_LOW32` | `0x1000` | Section 7 |
| `PT_64BIT` | `2` | Section 7 |
| `FAPPTYP_64BIT` | `0x8000` | Section 7 |
| Preferred link addresses | `0x10000` (a program with 16/32-bit code), `0x1_0000_0000` (without), `0` (a library) | Section 8 |
