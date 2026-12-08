#ifndef QUIREWISE_TYPES_API_H
#define QUIREWISE_TYPES_API_H

/*
 * Quirewise types: the shared vocabulary.
 *
 * This package has no dependencies and every other package depends on it. It
 * owns the status taxonomy, the format identifiers, the page/document contract
 * and the runtime buffer types. It contains no format knowledge and no I/O.
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Version of the type vocabulary. Bumped only for incompatible changes. */
#define QUIREWISE_TYPES_VERSION_MAJOR 0
#define QUIREWISE_TYPES_VERSION_MINOR 1
#define QUIREWISE_TYPES_VERSION_PATCH 0

/* 0 is success for every status-returning entry point. */
#define QW_OK 0

#if defined(_WIN32)
#  if defined(QW_TYPES_BUILD_SHARED)
#    if defined(QW_TYPES_EXPORTS)
#      define QW_API __declspec(dllexport)
#    else
#      define QW_API __declspec(dllimport)
#    endif
#  else
#    define QW_API
#  endif
#elif defined(QW_TYPES_BUILD_SHARED)
#  define QW_API __attribute__((visibility("default")))
#else
#  define QW_API
#endif

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_TYPES_API_H */
