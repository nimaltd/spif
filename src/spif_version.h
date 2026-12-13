/**
 * @file        spif_version.h
 * @brief       The version of spif, written by libNIMA from libnima.yml.
 *
 * Change version: in libnima.yml, not this file. libNIMA writes it again on every
 * install, and its editor whenever it saves libnima.yml.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef SPIF_VERSION_H
#define SPIF_VERSION_H

#define SPIF_VERSION_MAJOR      3
#define SPIF_VERSION_MINOR      0
#define SPIF_VERSION_PATCH      0

/** The version as one number, for #if SPIF_VERSION >= SPIF_VERSION_OF(1, 2, 0). */
#define SPIF_VERSION_OF(major, minor, patch)  ((major) * 65536UL + (minor) * 256UL + (patch))
#define SPIF_VERSION            SPIF_VERSION_OF(SPIF_VERSION_MAJOR, SPIF_VERSION_MINOR, SPIF_VERSION_PATCH)

/** The version as text, such as "1.2.0", made from the three numbers. */
#define SPIF_VERSION_STRING     SPIF_VERSION_TEXT(SPIF_VERSION_MAJOR) "." \
                                SPIF_VERSION_TEXT(SPIF_VERSION_MINOR) "." \
                                SPIF_VERSION_TEXT(SPIF_VERSION_PATCH)
#define SPIF_VERSION_TEXT(x)    SPIF_VERSION_TEXT_(x)
#define SPIF_VERSION_TEXT_(x)   #x

#endif /* SPIF_VERSION_H */
