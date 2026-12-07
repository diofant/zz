/*
    Copyright (C) 2024-2026 Sergey B Kirpichev

    This file is part of the ZZ Library.

    The ZZ Library is free software: you can redistribute it and/or modify it
    under the terms of the GNU Lesser General Public License (LGPL) as
    published by the Free Software Foundation; either version 3 of the License,
    or (at your option) any later version.  See
    <https://www.gnu.org/licenses/>.
*/

#include "tests/tests.h"

void
check_bytes_roundtrip(void)
{
    zz_bitcnt_t bs = 512;

    for (size_t i = 0; i < nsamples; i++) {
        zz_t u, v;

        if (zz_init(&u) || zz_init(&v) || zz_random(bs, true, &u)) {
            abort();
        }

        size_t len = (zz_bitlen(&u) + 7)/8 + 1;
        unsigned char *buf = malloc(len);

        if (!buf || zz_get_bytes(&u, len, zz_isneg(&u), &buf)) {
            abort();
        }
        if (zz_set_bytes(buf, len, zz_isneg(&u), &v)) {
            abort();
        }
        free(buf);
        if (zz_cmp(&u, &v) != ZZ_EQ) {
            abort();
        }
        len = 8*((size_t)u.size + 1);
        buf = malloc(len);
        if (!buf || zz_get_bytes(&u, len, zz_isneg(&u), &buf)) {
            abort();
        }
        if (zz_set_bytes(buf, len, zz_isneg(&u), &v)) {
            abort();
        }
        free(buf);
        if (zz_cmp(&u, &v) != ZZ_EQ) {
            abort();
        }
        zz_clear(&u);
        zz_clear(&v);
    }
}

void
check_bytes_examples(void)
{
    zz_t u, v;

    if (zz_init(&u) || zz_init(&v) || zz_set_bytes(NULL, 0, false, &u)
        || zz_cmp(&u, 0) != ZZ_EQ)
    {
        abort();
    }

    size_t len = 1;
    unsigned char *buf = malloc(len);

    if (!buf || zz_set(1, &u) || zz_mul_2exp(&u, 64, &u) || zz_neg(&u, &u)
        || zz_get_bytes(&u, len, true, &buf) != ZZ_BUF)
    {
        abort();
    }
    if (zz_get_bytes(&u, len, false, &buf) != ZZ_BUF) {
        abort();
    }
    if (zz_set(1, &u) || zz_mul_2exp(&u, 64, &u)
        || zz_get_bytes(&u, len, true, &buf) != ZZ_BUF)
    {
        abort();
    }
    free(buf);
    len = 8;
    buf = malloc(len);
    if (zz_set(-1, &u) || zz_get_bytes(&u, len, true, &buf)
        || zz_set_bytes(buf, len, true, &v) || zz_cmp(&u, &v) != ZZ_EQ)
    {
        abort();
    }
    free(buf);
    len = 16;
    buf = malloc(len);
    if (zz_set(-1, &u) || zz_mul_2exp(&u, 64, &u)
        || zz_get_bytes(&u, len, true, &buf)
        || zz_set_bytes(buf, len, true, &v) || zz_cmp(&u, &v) != ZZ_EQ)
    {
        abort();
    }
    free(buf);
    if (zz_set_str("-627710173538668076383578942320"
                   "7666416102355444464034512895", 10, &u))
    {
        abort();
    }
    len = (size_t)(u.size + 1)*8;
    buf = malloc(len);
    if (!buf || zz_get_bytes(&u, len, true, &buf)
        || zz_set_bytes(buf, len, true, &v) || zz_cmp(&u, &v) != ZZ_EQ)
    {
        abort();
    }
    free(buf);
    zz_clear(&u);
    zz_clear(&v);
}

int main(void)
{
    srand((unsigned int)time(NULL));
    zz_testinit();
    zz_setup(NULL, NULL, NULL);
    check_bytes_roundtrip();
    check_bytes_examples();
    zz_finish();
    zz_testclear();
    return 0;
}
