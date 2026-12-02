# 64-bit OS/2: executables, libraries and their runtime contract

**This is not a finalized specification.** Any part of it - structures, values, versions, ordinals - may change.

A specification of 64-bit OS/2 programs and libraries, written so that any system - LKOS2, osFree or another - can
build, load and run them from it alone. 64-bit OS/2 extends IBM's 16/32-bit OS/2 to a third width: IBM's names,
values, layouts and behaviour are kept, and only what a 64-bit process needs is added.

## What is here

| Path | What it is |
| --- | --- |
| `specs/ELF64_EXECUTABLE_AND_LIBRARY.md` | The file format: ELF-64 as the container for OS/2's module model - the header note, segments and their flags, the export, import and resource tables, what makes a file valid. |
| `specs/OS2_64BIT_ABI.md` | What a loaded module relies on and a system provides: entry state, the thread and process blocks, the system API and its forwarder modules, exceptions, threads, the info segments, placement and binding. |
| `include/os2def.h`, `include/bse*.h` | The 64-bit headers: IBM's types, structures, constants, prototypes and the ordinals of the 64-bit system API (`bseord.h`). |

The headers follow IBM's Toolkit file split and selection: include `os2def.h`, then `bse.h`, with IBM's `INCL_`
names choosing what is declared (`INCL_BASE` for everything; `INCL_ORDINALS` adds the ordinals). They need only
`<stdint.h>` and compile as C and C++. There is no 64-bit Presentation Manager in this set: none is specified yet.

The specifications cite IBM's OS/2 documentation by name, and `os2ref/` - the OS/2 reference of the
[claude-os2-toolkit](https://github.com/phaelonimaire/claude-os2-toolkit) - for OS/2 behaviour IBM's documentation
does not state.

## Licences

- The headers (`include/`): MIT, in `LICENSE`.
- The specifications (`specs/`): Creative Commons Attribution 4.0 International (CC BY 4.0), in `specs/LICENSE`.

Each file carries its SPDX line.
