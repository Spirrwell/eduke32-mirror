// "Build Engine & Tools" Copyright (c) 1993-1997 Ken Silverman
// Ken Silverman's official web site: "http://www.advsys.net/ken"
// See the included license file "BUILDLIC.TXT" for license info.
//
// This file has been modified from Ken Silverman's original release.

/* Routines for generation of pseudo-random integer sequences. */

#pragma once

#ifndef random_h
#define random_h

#include "compat.h"

#define WRAND_MAX 32767u

#ifdef engine_c_
int32_t randomseed;
uint32_t wrandomseed = 1;
#else
extern int32_t randomseed;
extern uint32_t wrandomseed;
#endif

// krand() is the game's random number generator: a demo plays back the same on another build only if that build
// calls it in the same order. C++ leaves the order of a call's arguments, and of most operators' operands,
// to the compiler: GCC evaluates a call's arguments last to first, clang first to last, and they differ on some sums
// too. So the game doesn't call krand() twice in one expression whose order is open. Where it would, it calls krand()
// beforehand, in the order the GCC builds have always played in (for a call's arguments: last argument first).
#if !KRANDDEBUG
static FORCE_INLINE int32_t krand(void)
{
    randomseed = (randomseed * 1664525ul) + 221297ul;
    return ((uint32_t) randomseed)>>16;
}
#else
int32_t    krand(void);
#endif

static FORCE_INLINE int32_t seed_krand(int32_t* seed)
{
    *seed = (*seed * 1664525ul) + 221297ul;
    return ((uint32_t)*seed) >> 16;
}

// This aims to mimic Watcom C's implementation of rand
static FORCE_INLINE int32_t wrand(void)
{
    wrandomseed = 1103515245 * wrandomseed + 12345;
    return (wrandomseed >> 16) & 0x7FFF;
}

static FORCE_INLINE void wsrand(int seed)
{
    wrandomseed = seed;
}

#endif
