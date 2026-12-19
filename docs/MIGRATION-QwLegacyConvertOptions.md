# Migration: legacy `QwConvertOptions` becomes `QwLegacyConvertOptions`

## Summary

`quirewise/types/format.h` historically declared a `QwConvertOptions` struct for
the legacy conversion pipelines. `quirewise/core/api.h` declares a different
`QwConvertOptions` for `qw_read`/`qw_convert`. Because both public headers used
the same type name, including them in one translation unit failed with a
redefinition error.

The legacy type is now named **`QwLegacyConvertOptions`** and its initializer
macro is **`QW_LEGACY_CONVERT_OPTIONS_INIT`**. Core's **`QwConvertOptions`**
(and `qw_convert_options_init`, `qw_convert`, ...) is unchanged.

This is a source-compatibility break for code that used the legacy type; the
struct layout, field names/order and field semantics are unchanged, so no data
or binary layout change is involved. The rename ships with the upcoming release.

## What to change

| Before | After |
|---|---|
| `QwConvertOptions` from `quirewise/types/format.h` (or `quirewise/convert.h`) | `QwLegacyConvertOptions` |
| `QW_CONVERT_OPTIONS_INIT` | `QW_LEGACY_CONVERT_OPTIONS_INIT` |

Do **not** rename Core's `QwConvertOptions`; that type continues to be used
with `qw_convert_options_init()` and `qw_convert()` from
`quirewise/core/core.h`.

## Examples

Legacy writer / consumer:

```c
#include <quirewise/convert.h>   /* includes quirewise/types/format.h */

QwLegacyConvertOptions options = QW_LEGACY_CONVERT_OPTIONS_INIT;
options.sheet_index = 1u;
```

Core API:

```c
#include <quirewise/core/core.h>

QwConvertOptions convert;
qw_convert_options_init(&convert);
convert.format_hint = "docx";
```

Both kinds of headers can be included together, in either order:

```c
#include <quirewise/core/core.h>
#include <quirewise/convert.h>
#include <quirewise/types/format.h>

static QwConvertOptions core_options;
static QwLegacyConvertOptions legacy_options = QW_LEGACY_CONVERT_OPTIONS_INIT;
```

## Scope

- Public headers: `quirewise/types/format.h` (declaration) and
  `quirewise/convert.h` (re-exports `quirewise/types/format.h`).
- Legacy writer/extractor internals and the tests that exchange the legacy
  options struct were updated in the same change. Core and its `qw_*` API were
  not modified.
- Existing binaries remain ABI-compatible because only the C type name and the
  initializer macro name changed; the object layout is identical.
