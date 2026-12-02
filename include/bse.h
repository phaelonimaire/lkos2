/* SPDX-License-Identifier: MIT */
/*
 * bse.h - 64-bit OS/2: the base API.
 *
 * Part of the 64-bit OS/2 headers (see os2def.h). Includes the base headers under IBM's selection (OS/2 Toolkit 4.5
 * bse.h): INCL_BASE selects the Dos and console API and the error codes; INCL_DOSDEVIOCTL adds bsedev.h,
 * INCL_ORDINALS bseord.h.
 * Not a finalized specification: any of it may change.
 */
#ifndef __BSE__
#define __BSE__
#define INCL_BASEINCLUDED

#ifdef INCL_BASE
#define INCL_DOS
#define INCL_SUB
#define INCL_DOSERRORS
#endif

#include <bsedos.h>
#ifdef INCL_DOSDEVIOCTL
#include <bsedev.h>
#endif
#include <bsesub.h>
#include <bseerr.h>
#ifdef INCL_ORDINALS
#include <bseord.h>
#endif

#endif /* __BSE__ */
