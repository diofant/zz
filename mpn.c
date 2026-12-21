/*
    Copyright (C) 2024-2026 Sergey B Kirpichev

    This file is part of the ZZ Library.

    The ZZ Library is free software: you can redistribute it and/or modify it
    under the terms of the GNU Lesser General Public License (LGPL) as
    published by the Free Software Foundation; either version 3 of the License,
    or (at your option) any later version.  See
    <https://www.gnu.org/licenses/>.
*/

#include "config.h"

#if defined(__MINGW32__) && defined(__GNUC__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wconversion"
#endif
#ifdef __GNUC__
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wsign-conversion"
#endif
#include <gmp.h>
#ifdef __GNUC__
#  pragma GCC diagnostic pop
#endif
#if defined(__MINGW32__) && defined(__GNUC__)
#  pragma GCC diagnostic pop
#endif

extern void __gmpn_powm(mp_limb_t *rp, const mp_limb_t *bp, mp_size_t bn,
                        const mp_limb_t *ep, mp_size_t en, const mp_limb_t *mp,
                        mp_size_t n, mp_limb_t *tp);
extern mp_size_t __gmpn_binvert_itch(mp_size_t n);
extern void __gmpn_powlo(mp_limb_t *rp, const mp_limb_t *bp,
                         const mp_limb_t *ep, mp_size_t en, mp_size_t n,
                         mp_limb_t *tp);
extern void __gmpn_binvert(mp_limb_t *rp, const mp_limb_t *up, mp_size_t n,
                           mp_limb_t *scratch);
extern void __gmpn_mullo_n(mp_limb_t *rp, const mp_limb_t *xp,
                           const mp_limb_t *yp, mp_size_t n);

void mpn_powm(mp_limb_t *rp, const mp_limb_t *bp, mp_size_t bn,
              const mp_limb_t *ep, mp_size_t en, const mp_limb_t *mp,
              mp_size_t n, mp_limb_t *tp)
{
    __gmpn_powm(rp, bp, bn, ep, en, mp, n, tp);
}

mp_size_t mpn_binvert_itch(mp_size_t n)
{
    return __gmpn_binvert_itch(n);
}

void mpn_powlo(mp_limb_t *rp, const mp_limb_t *bp,
               const mp_limb_t *ep, mp_size_t en, mp_size_t n,
               mp_limb_t *tp)
{
    __gmpn_powlo(rp, bp, ep, en, n, tp);
}

void mpn_binvert(mp_limb_t *rp, const mp_limb_t *up, mp_size_t n,
                 mp_limb_t *scratch)
{
    __gmpn_binvert(rp, up, n, scratch);
}

void mpn_mullo_n(mp_limb_t *rp, const mp_limb_t *xp,
                 const mp_limb_t *yp, mp_size_t n)
{
    __gmpn_mullo_n(rp, xp, yp, n);
}

extern double __gmpn_get_d(const mp_limb_t *up, mp_size_t size,
                           mp_size_t sign, long exp);

double
mpn_get_d(const mp_limb_t *up, mp_size_t size, mp_size_t sign, long exp)
{
    return __gmpn_get_d(up, size, sign, exp);
}
