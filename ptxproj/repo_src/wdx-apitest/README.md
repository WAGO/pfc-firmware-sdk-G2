# wdx-linux-apitest

APITest client for the WAGO Parameter Service (WDx).

The `apitest` binary registers the `APITest` model with `paramd` and provides a
large set of parameters, files, methods and callbacks that exercise the public
WDx API. It is used by the API test suites to verify parameter service
behaviour on a target.

This project was extracted from
[wdx-linux](https://svgithub01001.wago.local/BU-Automation/wdx-linux) and
consumes its libraries as an external dependency.

## Contents

| Path | Description |
|---|---|
| `src/apitest/` | APITest client implementation and its parameter/file/method providers |
| `config/apitest/` | `APITest` model (`.wdm.json`) and device definitions (`.wdd.json`) |
| `test-src/` | unit tests |

## Dependencies

Provided by [wdx-core](https://svgithub01001.wago.local/BU-Automation/wdx-core):

- `libwdxcore` — core library for parameter provider development

Provided by [wdx-linux](https://svgithub01001.wago.local/BU-Automation/wdx-linux):

- `libwdxlinuxosclient` — client library for parameter providers
- `libwdxlinuxosfile` — utility functions for file providers
- `libwdxlinuxoscom` — IPC communication library

Transitively required: `libcommonheader`, `wstd`, `libwagologging`,
`libwagoprivileges`, `libwtrace`, and `wdxtest` + GoogleTest for the unit tests.

## Build

```bash
cmake --preset debug
cmake --build build/debug
```

By default dependencies are resolved via `pkg-config` from the sysroot.
Configure with `-DFETCH_DEPENDENCIES=ON` to fetch and build `wdx-linux` (and its
own dependencies) via `FetchContent` instead.

## Test

```bash
cmake --build build/debug --target check
```

or run `ctest` in the build directory. Valgrind results are produced by the
`memcheck` target, coverage by the `coverage` target (`--preset coverage`).

