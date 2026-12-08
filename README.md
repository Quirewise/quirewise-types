# Quirewise Types

The shared vocabulary of the Quirewise codec family: **status taxonomy, format
identifiers, the page/document contract, and the runtime buffer types**.

This package has **no dependencies**. Every other package depends on it, which
is what keeps the repository graph a strict DAG: shared types live in exactly
one place, and nothing here knows about a concrete format, a codec, or I/O.

## Contents

| Header | What it defines |
|---|---|
| `quirewise/types/api.h` | `QW_API` visibility macro, `QW_OK`, version macros |
| `quirewise/types/status.h` | `QwStatus`, `QwError`, `QwErrorCategory`, the error-text helpers |
| `quirewise/types/format.h` | `QwFormatId` (input/output format ids), conversion options and report |
| `quirewise/types/page.h` | `QwPageImage`, `QwPageAcquireFn`, `QwPageReleaseFn`, `QwPageDocument` |
| `quirewise/types/runtime.h` | `QwRuntimeBuffer` and its allocation helpers |

## Build

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

## Use

```cmake
find_package(QuirewiseTypes CONFIG REQUIRED)
target_link_libraries(my_tool PRIVATE Quirewise::Types)
```

```c
#include "quirewise/types/status.h"

QwError error;
qw_error_clear(&error);
if (!qw_error_is_set(&error)) { /* ok */ }
```

## Versioning

`QUIREWISE_TYPES_VERSION_*` describes the vocabulary. The status values,
format ids and struct layouts are part of the public ABI; incompatible changes
bump the major version, and no compatibility layer is provided.

## Licence

MIT. See [LICENSE](LICENSE).
