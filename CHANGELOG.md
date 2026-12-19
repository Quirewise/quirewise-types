# Changelog

All notable public changes to the shared vocabulary are recorded here.

## Unreleased

### Breaking changes (source compatibility)

- Renamed the legacy conversion options struct in `quirewise/types/format.h`
  from `QwConvertOptions` to **`QwLegacyConvertOptions`**, and its initializer
  macro from `QW_CONVERT_OPTIONS_INIT` to **`QW_LEGACY_CONVERT_OPTIONS_INIT`**.
  Core's `QwConvertOptions` (in `quirewise/core/api.h`, used with
  `qw_convert_options_init` and `qw_convert`) keeps its name and is unchanged.
  The rename removes the duplicate public declaration that made
  `quirewise/core/core.h` fail to compile together with
  `quirewise/convert.h` or `quirewise/types/format.h`. Struct layout, field
  order and field semantics are unchanged. See
  [docs/MIGRATION-QwLegacyConvertOptions.md](docs/MIGRATION-QwLegacyConvertOptions.md).
