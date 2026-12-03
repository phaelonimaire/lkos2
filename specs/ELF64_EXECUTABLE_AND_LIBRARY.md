<!-- SPDX-License-Identifier: CC-BY-4.0 -->
# ELF-64 Executable and Library Specification for 64-bit OS/2

**This is not a finalized specification.** Any part of it, including its structures, values and versions, may
change.

This specification is for x86-64 only; another architecture would get a supplement of its own.

This document specifies the file format of a 64-bit OS/2 executable or library: what a valid file contains, and how
to read it. A 64-bit OS/2 module carries OS/2's module model, as an LX module does: objects and their flags, module
flags, an entry table, imports qualified by module, and resources. ELF-64 (gABI), with the System V x86-64 psABI, is
only the container for that model: a well-understood format, used because extending LX to 64 bits would be more work,
and many of LX's features are no longer needed on a modern computer. It brings no ELF or POSIX semantics with it. Only
the ELF structures this document names have meaning; nothing else of ELF is part of the format.

This document covers the file only. What a loaded module can rely on - entry state, the thread and process blocks, and
the system API - is the *64-bit OS/2 Application Binary Interface* (`OS2_64BIT_ABI.md`); the structures and prototypes
are in the 64-bit headers.

`os2ref/` names the OS/2 reference of the claude-os2-toolkit (https://github.com/phaelonimaire/claude-os2-toolkit),
where an OS/2 behaviour this document relies on and IBM's documentation does not state is recorded with its source.

IBM's values (LX module flags, LX object flags, the entry parameter-word count) are cited to the OS/2 Toolkit 4.5
header `exe386.h` and IBM's *OS/2 16/32-bit Linear eXecutable Module Format (LX)* specification, and keep IBM's
meanings. The other values are this format's own.

**Self-relative fields.** A field described as self-relative holds the distance, in bytes, from the field's own
address to its target: the target's address is the field's address plus the stored value. Addresses are virtual
addresses in the module's `PT_LOAD` segments; a reader working from the file maps them to file offsets through the
program headers. A self-relative field needs no relocation, so the tables below are the same for a module at a fixed
address or one loaded anywhere.

## 1. Identification

A 64-bit OS/2 module is an ELF file with:

- `EI_CLASS` = `ELFCLASS64` and `e_machine` = `EM_X86_64`;
- `e_type` = `ET_DYN`, for a program and a library alike: the module's link address is its preferred address
  (section 7, relocations);
- the module header note (section 2).

The header note is an ELF note with owner `"OS2"` and type `1`, in a `PT_NOTE` segment. A reader finds it through
the program headers, not the section headers, because section headers can be stripped. The note lies inside a
loaded, read-only segment.

An ELF file without the header note is not a 64-bit OS/2 module.

## 2. The header note

The note's descriptor is 64 bytes. It is 4-aligned, as every ELF note descriptor is, but holds 8-byte fields: a
reader copies it out before reading those fields.

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0 | u32 | `version` | Note format version: `1` |
| 4 | u32 | `flags` | LX module flags (`e32_mflags`), IBM's values (below) |
| 8 | u64 | `reserved` | A writer writes `0`; a reader ignores it |
| 16 | u32 | `module_version` | The module's version |
| 20 | u32 | `stacksize` | LX `e32_stacksize`: the size of the stack |
| 24 | i64 | `enttab` | Self-relative location of the export table (section 4) |
| 32 | i64 | `import` | Self-relative location of the import table (section 5); `0` = none |
| 40 | i64 | `rsrctab` | Self-relative location of the resource table (section 6); `0` = none |
| 48 | u32 | `enttab_size` | Size of the export table, in bytes |
| 52 | u32 | `import_size` | Size of the import table, in bytes |
| 56 | u32 | `rsrctab_size` | Size of the resource table, in bytes |
| 60 | u32 | `flags2` | Module attributes LX keeps outside `e32_mflags` (below) |

A self-relative location is relative to its own field: a table's address is the descriptor's address, plus the
field's offset, plus the stored value.

**`flags`.** The LX module flags, with IBM's values and meanings (OS/2 Toolkit 4.5 `exe386.h`):

| Value | Name | `exe386.h` |
| --- | --- | --- |
| `0x00000000` | `E32MODEXE` | :219 |
| `0x00008000` | `E32MODDLL` | :220 |
| `0x00020000` | `E32MODPDEV` | :222 |
| `0x00038000` | `E32MODMASK` (the module kind) | :224 |
| `0x00000004` | `E32LIBINIT` | :201 |
| `0x40000000` | `E32LIBTERM` | :202 |
| `0x00000100` | `E32NOPMW` | :197 |
| `0x00000200` | `E32PMW` | :196 |
| `0x00000300` | `E32PMAPI` | :195 |
| `0x00000300` | `E32APPMASK` (the application type) | :203 |
| `0x00002000` | `E32NOLOAD` | :194 |
| `0x00080000` | `E32NOTMPSAFE` | :226 |

The module kinds are a program (`E32MODEXE`), a library (`E32MODDLL`) and a physical device driver (`E32MODPDEV`).

There is no entry-point field: ELF's `e_entry` is the module's entry point. An `e_entry` of 0 means the module has no
entry point: valid for a library, which then has no initialisation or termination routine, and invalid for a
program. A non-zero `e_entry` lies in an executable segment. A file that breaks either rule fails to load with
`ERROR_BAD_EXE_FORMAT` (193).

**`flags2`.**

| Value | Meaning |
| --- | --- |
| `0x00000001` | `DATA SINGLE`: the module's automatic data is one copy, shared |

## 3. Segments

Each `PT_LOAD` segment starts on a 64 KB boundary (`p_vaddr` a multiple of `0x10000`).

**Segment flags.** In the operating-system-specific range of `p_flags`:

| Value | Name | Meaning |
| --- | --- | --- |
| `0x00100000` | `PF_OS2_SHARED` | The segment's data is one copy for every process |
| `0x00200000` | `PF_OS2_ALIAS16` | IBM's `OBJALIAS16`: a 16:16 alias is required (OS/2 Toolkit 4.5 `exe386.h`) |
| `0x00400000` | `PF_OS2_BIGDEF` | IBM's `OBJBIGDEF`: the Big/Default bit setting (OS/2 Toolkit 4.5 `exe386.h`) |
| `0x00800000` | `PF_OS2_IOPL` | IBM's `OBJIOPL`: object I/O privilege level (OS/2 Toolkit 4.5 `exe386.h`) |
| `0x01000000` | `PF_OS2_CONFORM` | IBM's `OBJCONFORM`: conforming code (OS/2 Toolkit 4.5 `exe386.h`) |

**Segment kinds.**

| Segment | Access | Holds |
| --- | --- | --- |
| read-only | r | The ELF and program headers, constants, the header note, the export, import and resource tables (`.enttab`, `.import`, `.rsrctab`) |
| text | r-x | 64-bit code |
| data | rw- | Data and bss; a program's import slots |
| shared (library only) | rw-, `PF_OS2_SHARED` | `.shared`, and a library's import slots: one copy for every process |
| shared, 16-bit-addressable (library only) | rw-, `PF_OS2_SHARED` + `PF_OS2_ALIAS16` | `.shared16`: one copy for every process, with a 16-bit alias on each 64 KB tile |
| 16-bit code | r-x, `PF_OS2_ALIAS16` | `.text16`: 16-bit code |
| 32-bit code | r-x, `PF_OS2_BIGDEF` | `.text32`: 32-bit code |
| resources | r | Resource data (section 6) |

The 16-bit and 32-bit segments are for compatibility with legacy 16- and 32-bit OS/2 code, and are intended primarily
for building thunks. As an LX module carries code of another width in objects of that width, flagged `OBJALIAS16` or
`OBJBIGDEF`, a 64-bit module carries its 16-bit and 32-bit code - thunks that call 16/32-bit code, and entry points
for 16/32-bit callers - in these segments, which the segment flags mark. A program or a library may have them; a
module with a non-empty one is placed below 4 GB (*64-bit OS/2 Application Binary Interface*, section 8). They are
the mixed-width part, which a system that runs no 16-bit or 32-bit code leaves out (*64-bit OS/2 Application Binary
Interface*, introduction).

An x86-64 processor runs 16-bit or 32-bit code only from a code segment whose descriptor is a 16-bit or 32-bit one,
so that code is in segments of its own, which the segment flags mark:

- `PF_OS2_ALIAS16`: the segment needs a 16:16 alias, a 16-bit descriptor on each 64 KB tile, so that 16-bit code can
  run in it, or, for data, address it through a selector.
- `PF_OS2_BIGDEF`: the segment needs a 32-bit (Big/Default) code descriptor, so that 32-bit code can run in it.

A code segment with neither flag is 64-bit code.

**Objects.** Each non-empty `PT_LOAD` segment other than the resource segment (section 6) is one object of the module,
as each LX object is one. The objects are numbered in program-header order.

## 4. Exports: `.enttab`

The exports mirror LX's entry table: entries keyed by a 16-bit ordinal, optionally exported by name, qualified by
module name. ELF's dynamic symbols play no part in OS/2 binding.

A module has one export table, and every module has it, a program included, even with no entries: its `module`
field is the module's name, as the first entry of an LX module's resident name table is. A loader checks the name
against the module file's name as OS/2's loader checks an LX module's internal name. The table is a header, `count`
entries sorted by ordinal, then a string table of NUL-terminated names.

Table header (40 bytes):

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0 | char[8] | `magic` | `"ENTTAB"` followed by two NULs |
| 8 | u16 | `version` | `1` |
| 10 | u16 | `count` | Entries that follow |
| 12 | u32 | `strtab_off` | From the header's start to its string table |
| 16 | u32 | `table_size` | Header, entries and strings, 8-aligned; the next table starts here |
| 20 | u32 | `reserved` | `0` |
| 24 | char[16] | `module` | The module's name, NUL-padded |

Entry (16 bytes):

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0 | u16 | `ordinal` | 16-bit, as in LX |
| 2 | u16 | `flags` | Below |
| 4 | u32 | `name_off` | Into the string table; `0` if not exported by name |
| 8 | i64 | `offset` | Self-relative: the target's distance from this field. For a constant, the value itself; for a forwarder, its target's string-table offset |

Entry flags:

| Value | Meaning |
| --- | --- |
| `0x0001` | By name: `name_off` is valid |
| `0x0006` (bits 1-2) | The kind: `3` constant: `offset` is the value; `2` data; any other value code. For every kind but `3`, `offset` is the self-relative address of the entry. A toolchain building an import library gives a code entry a call stub under its name and a data entry none |
| `0x0008` | Uses shared data: IBM's `E32SHARED` (OS/2 Toolkit 4.5 `exe386.h`), in this format's bit position. Valid only on an entry in a library's 16-bit segment. When the system places the library, each exported entry so flagged whose first three bytes are `1E 58 90` (`push ds; pop ax; nop`) or `8C D8 90` (`mov ax,ds; nop`) has them replaced by `B8` and the selector of the library's 16-bit-addressable shared segment (`.shared16`), as OS/2's loader edits an NE library's entry prologues for its automatic data segment (`os2ref/executable-formats.md`, NE entry table). A library with no `.shared16` segment is left alone |
| `0x0010` | Forwarder: `offset` is the string-table offset of the target, `MODULE.name` or `MODULE.#n`, and `name_off`, when the entry is by name, its own name. A reader ignores the kind of a forwarder |
| `0x03E0` (bits 5-9) | IBM's parameter-word count (`E32PARAMS`, OS/2 Toolkit 4.5 `exe386.h`), for a 16-bit entry, in this format's bit positions |
| `0x0400` | Value: an entry whose import is the 32-bit value stored at the address the entry names |
| `0x0800` | Reserved: a writer sets it to 0; a reader ignores it |

## 5. Imports: `.import`

Every import a module makes is an entry of `.import`. An import names a module and an entry in that module, by
name, by ordinal, or both. `A.Foo` and `B.Foo` are different entries. Each entry has an 8-byte slot that receives
the entry's address.

**Binding.** An import with a name binds by name; when it also carries its ordinal, by ordinal if the name is not
found. An import with an ordinal only binds by ordinal.

The table is a header, then one entry per import, each carrying its own names. The entries follow the header
directly; their count is the note's `import_size` less the header, divided by 32.

Table header (24 bytes):

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0 | char[8] | `magic` | `"IMPORT"` followed by two NULs |
| 8 | u16 | `version` | `1` |
| 10 | u16 | `count` | `0` |
| 12 | u32 | `strtab_off` | `0` |
| 16 | u32 | `table_size` | `0` |
| 20 | u32 | `reserved` | `0` |

Entry (32 bytes):

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0 | u16 | `ordinal` | `0` when not known |
| 2 | u16 | `flags` | Below |
| 4 | u32 | `reserved` | `0` |
| 8 | i64 | `module` | Self-relative location of the NUL-terminated module name |
| 16 | i64 | `name` | Self-relative location of the NUL-terminated entry name; `0` if by ordinal only |
| 24 | i64 | `slot` | Self-relative location of the 8-byte slot |

Import flags:

| Value | Meaning |
| --- | --- |
| `0x0001` | By name: the entry name is valid |
| `0x0002` | By ordinal: `ordinal` is valid |
| `0x0004` | Reserved: a writer sets it to 0; a reader ignores it |

## 6. Resources: `.rsrctab`

Resources keep LX's table fields and OS/2's resource content formats: dialog templates, menus, string tables, bitmaps
and pointers keep their binary layouts.

The resource data is in the resource segment: a `PT_LOAD` segment of its own, read-only, referenced by no code. The
resources are packed into **resource objects of at most 64 KB**, in order; a preload resource goes into a preload
object, apart from the others; a resource larger than 64 KB has an object of its own. Every object starts on a 64 KB
boundary of the resource segment. The table lies in the read-only segment, where the note's `rsrctab` points.

Header (24 bytes):

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0 | char[8] | `magic` | `"RSRCTAB"` followed by one NUL |
| 8 | u16 | `version` | `1` |
| 10 | u16 | `count` | Resource entries that follow the header |
| 12 | u16 | `objects` | Object entries that follow the resource entries |
| 14 | u16 | `reserved` | `0` |
| 16 | i64 | `seg` | Self-relative start of the resource segment |

Resource entry (16 bytes), sorted by type, then name:

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0 | u16 | `type` | The resource type (`RT_*`) |
| 2 | u16 | `name` | The resource ID |
| 4 | u32 | `size` | Bytes |
| 8 | u16 | `object` | Its object, 1-based |
| 10 | u16 | `flags` | The `.RES` entry's memory flags |
| 12 | u32 | `offset` | From the start of its object |

Object entry (16 bytes):

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0 | u32 | `offset` | From the start of the resource segment; a multiple of 64 KB |
| 4 | u32 | `size` | Bytes; at most 64 KB, except for an object holding a single resource larger than that |
| 8 | u32 | `flags` | IBM's object flags: `OBJRSRC` `0x8` (OS/2 Toolkit 4.5 `exe386.h`), with `OBJPRELOAD` `0x40` for a preload object |
| 12 | u32 | `reserved` | `0` |

A resource's address is its object's address plus the entry's `offset`.

## 7. A valid file

A valid file contains only what this specification names:

1. **Program headers.** `PT_LOAD` segments (section 3), one `PT_NOTE` holding the header note (section 1), and, where the
   module has relocations, a `PT_DYNAMIC` that locates them. A reader ignores the other program header types a
   toolchain emits (`PT_GNU_STACK`, `PT_GNU_RELRO`, `PT_GNU_EH_FRAME`, `PT_PHDR`). A file with `PT_INTERP` or
   `PT_TLS` is invalid.
2. **The dynamic section** holds only `DT_RELA`, `DT_RELASZ`, `DT_RELAENT` and `DT_NULL`.
3. **Relocations.** A module's relocations are `R_X86_64_RELATIVE` only, each inside the module's own segments, and
   stay in the file. The module's link address is its preferred address: a system loads it there where it can, and
   otherwise places it elsewhere and applies the relocations - LX's shape, where each object has a preferred load
   address and the relocation records retained in the file are applied when it cannot be loaded there (*OS/2 16/32-bit
   Linear eXecutable Module Format*, module flag `00000010h`). A module's 16-bit and 32-bit code is position-independent
   - 16-bit code reaches memory through selectors, 32-bit code through the i386 position-independent conventions - so
   no other relocation kind is needed.
4. **Imports.** Every import is an entry of `.import`. ELF symbols and section headers play no part; a reader does not
   need them.
5. **Not loadable.** A module with `E32NOLOAD` set is invalid.
6. **Stack.** A program with `stacksize` `0` is invalid.
7. **Versions.** A note or table whose version is not one this document states is invalid: the note `1`, the export
   table `1`, the import table `1`, the resource table `1`.
8. **Name.** A module without an export table is invalid (section 4).

A file that breaks a rule fails to load: with `ERROR_INVALID_EXE_SIGNATURE` (191) if it is not an x86-64 ELF-64
file, `ERROR_INVALID_MODULETYPE` (190) if its module kind is not the one asked for (a library loaded as a program),
`ERROR_EXE_MARKED_INVALID` (192) for `E32NOLOAD`, `ERROR_INVALID_STACKSEG` (189) for a program's `stacksize` of 0, and
`ERROR_BAD_EXE_FORMAT` (193) for any other.

## 8. Constants

| Name | Value | Where |
| --- | --- | --- |
| Note owner | `"OS2"` | Section 1 |
| Note type | `1` | Section 1 |
| Note descriptor size | 64 bytes | Section 2 |
| Note version | `1` | Section 2 |
| `flags2` `DATA SINGLE` | `0x00000001` | Section 2 |
| Segment alignment | `0x10000` | Section 3 |
| `PF_OS2_SHARED` | `0x00100000` | Section 3 |
| `PF_OS2_ALIAS16` | `0x00200000` | Section 3 |
| `PF_OS2_BIGDEF` | `0x00400000` | Section 3 |
| `PF_OS2_IOPL` | `0x00800000` | Section 3 |
| `PF_OS2_CONFORM` | `0x01000000` | Section 3 |
| Export magic, version | `"ENTTAB\0\0"`, `1` | Section 4 |
| Export table header, entry size | 40, 16 bytes | Section 4 |
| Export flags | `0x0001`, `0x0006`, `0x0008`, `0x0010`, `0x03E0`, `0x0400`, `0x0800` | Section 4 |
| Import magic, version | `"IMPORT\0\0"`, `1` | Section 5 |
| Import header, entry size | 24, 32 bytes | Section 5 |
| Import flags | `0x0001`, `0x0002`, `0x0004` | Section 5 |
| Resource magic, version | `"RSRCTAB\0"`, `1` | Section 6 |
| Resource header, entry, object entry size | 24, 16, 16 bytes | Section 6 |
| Resource object size and alignment | `0x10000` | Section 6 |
| `OBJRSRC`, `OBJPRELOAD` | `0x8`, `0x40` | Section 6 |
