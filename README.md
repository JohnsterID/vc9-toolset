# VC9 SP1 Installer

Installs Visual C++ 2008 SP1 (`PlatformToolset=v90`) for use with Visual Studio 2010 and later.

## Quick Start

```powershell
# Run as Administrator
.\install-vc9.ps1
```

## What It Does

1. Downloads **Windows SDK 7.0** and installs VC9 SP1 compiler (15.0.30729.1), the SDK headers and libraries, and
   the SDK's `rc.exe` and `mt.exe`
2. Installs MSBuild v90 toolset files (bundled in this repository). For VS2017 and later they put SDK 7.0's `Bin`
   ahead of `PATH`, so resources and manifests don't use a newer SDK's `rc.exe` and `mt.exe`; with
   `/p:UseEnv=true` MSBuild takes the tools from `PATH`, so put SDK 7.0's `Bin` first there
3. Sets up registry keys and environment for MSBuild (works with all VS versions)

## GitHub Action

```yaml
- uses: JohnsterID/vc9-toolset@v1   # or a full commit SHA
  id: vc9
  with:
    debug-crt: false   # true: also the debug CRT (/MDd, /MTd) from VS2008 SP1
```

| Input | Default | Description |
|-------|---------|-------------|
| `debug-crt` | `false` | `true`: also install the debug CRT (`/MDd`, `/MTd`) from the VS2008 SP1 ISO (832 MB more to download) |
| `cache` | `true` | cache the verified setup files with `actions/cache`, so later runs skip the downloads |
| `destination` | `$RUNNER_TEMP/vc9sp1` | Linux/macOS only: where to extract the toolchain |

- **Windows runners:** installs VC9 SP1 and the MSBuild v90 toolset files, so `msbuild /p:PlatformToolset=v90`
  works (see the `action-windows` job in `.github/workflows/ci.yml` for a complete build step).
- **Linux runners (macOS untested):** extracts the toolchain into a folder for clang cross-builds
  (`--target=i686-pc-windows-msvc`), see [Clang Cross-Compilation from Linux](#clang-cross-compilation-from-linux).
  The extraction itself needs no admin rights; when `7z` or `msiextract` is missing, the action installs them with
  `sudo apt-get` (Linux) or `brew` (macOS).

Downloads are verified by size and SHA-256 (a mirror that answers with an HTML page fails the check and the next
URL is tried), and only the setup files that get installed are cached (`cache: false` to turn that off), so later
runs do not download the 1.48 GB ISO again.

| Output | Windows | Linux |
|--------|---------|-------|
| `root` | `C:\Program Files (x86)\Microsoft Visual Studio 9.0` | the extraction folder (`destination`, default `$RUNNER_TEMP/vc9sp1`) |
| `vc-dir` | `<root>\VC` | `<root>/VC` |
| `sdk-dir` | `C:\Program Files (x86)\Microsoft SDKs\Windows\v7.0` | `<root>/WinSDK` |
| `cmake-module` | path to `vc9-toolset.cmake` | same |
| `compat-include-dir` | path to `compat\include` ([`stdint.h` for `cl.exe`](#cannot-open-include-file-stdinth)) | same |
| `msbuild` | full path of the newest `MSBuild.exe` (vswhere); no `vcvars32.bat` needed for `PlatformToolset=v90` | empty |
| `cache-hit` | `true` when the setup files came from the cache | same |

`VC9_ROOT` is also set for the following steps.

### Build log analysis

```yaml
- uses: JohnsterID/vc9-toolset/analyze-build-log@v1
  if: always()
  with:
    logs: |
      MSVC Debug=msvc_debug_msbuild.log
      MSVC Release=msvc_release_msbuild.log
```

| Input | Description |
|-------|-------------|
| `logs` (required) | one `Label=path/to/build.log` per line; a missing log is reported as "not run" |

| Output | Description |
|--------|-------------|
| `warnings` | distinct warnings in all logs |
| `errors` | distinct errors in all logs |

Annotates every warning and error in MSBuild and Clang logs, including the ones without a file and line
(`LINK : fatal error LNK1104`, `EXEC : warning`, `lld-link: warning`) and `fatal error` lines, counts each once
(MSBuild repeats them in its summary, and the v90 toolset links twice when it embeds a manifest), writes a table to
the job summary, sets the `warnings` and `errors` outputs, and fails when there are errors.

Outside GitHub Actions, `fetch-vc9.sh <dir>` downloads and verifies the same setup files, and
`install-vc9.ps1 -SetupDir <dir>` / `extract-vc9.sh --setup-dir=<dir>` install from them.

## Requirements

- Windows 10/11
- For the v90 MSBuild toolset only: Visual Studio 2010 or later (any edition, including Build Tools); CI builds with
  VS 2022 and VS 2026 (MSBuild 17 and 18), earlier versions are untested. Without Visual Studio, `install-vc9.ps1`
  still installs the VC9 compiler, libraries and SDK 7.0 (enough for clang builds) and skips the toolset files
- PowerShell 5.1+
- `curl.exe` (part of Windows 10 1803 and later)
- [7-Zip](https://www.7-zip.org/) in PATH (required on headless/Server; desktop falls back to Mount-DiskImage)
- ~1.5 GB free disk space for download (can be cleaned up after)

## Pre-downloaded ISO

If you already have the ISO, place it next to the script to skip downloading:

```
install-vc9.ps1
GRMSDK_EN_DVD.iso      (1.48 GB - SDK 7.0)
```

The script checks for local files first, then cached downloads, then downloads fresh.

## What Gets Installed

| Component | Version | Source | Installed Size |
|-----------|---------|--------|----------------|
| VC9 x86 compiler + tools | 15.0.30729.1 | SDK 7.0 | 25 MB |
| VC9 x64 cross-compiler | 15.0.30729.1 | SDK 7.0 | 7 MB |
| VC9 CRT/STL/TR1 headers | SP1 | SDK 7.0 | 5 MB |
| VC9 libs (x86 + x64) | SP1 | SDK 7.0 | 161 MB |
| Windows SDK 7.0 headers | 7.0 | SDK 7.0 | 91 MB |
| Windows SDK 7.0 libs (x86 + x64) | 7.0 | SDK 7.0 | 53 MB |
| CRT runtime DLLs (release) | 9.0.30729.1 | SDK 7.0 | 2 MB |
| MSBuild v90 toolset | 4.0 | bundled | 8 KB |
| **Total (base)** | | | **~343 MB** |
| Debug CRT libs + DLLs *(optional)* | SP1 | VS2008 SP1 | 23 MB |

## Installation Paths

```
C:\Program Files (x86)\Microsoft Visual Studio 9.0\
├── Common7\Tools\
│   └── vsvars32.bat         # Environment setup script
└── VC\
    ├── bin\cl.exe           # Compiler
    ├── include\             # Headers (with TR1)
    └── lib\                 # Libraries

C:\Program Files (x86)\Microsoft SDKs\Windows\v7.0\
├── Include\                 # Windows SDK headers (windows.h, etc.)
└── Lib\                     # Windows SDK libs (kernel32.lib, user32.lib, etc.)
```

MSBuild toolset files are installed to **both** legacy and modern paths:

```
# Legacy (VS2010-2015):
C:\Program Files (x86)\MSBuild\Microsoft.Cpp\v4.0\Platforms\Win32\PlatformToolsets\v90\
├── Microsoft.Cpp.Win32.v90.props
└── Microsoft.Cpp.Win32.v90.targets

# VS2017+ (per install, found via vswhere; every VC\v* folder, v150 to v180):
<VS Install>\MSBuild\Microsoft\VC\v*\Platforms\Win32\PlatformToolsets\v90\
├── Toolset.props            # Generated with v170-specific properties
└── Toolset.targets          # Generated with CppCommon.targets import
```

## Environment Variables

The script sets:

| Variable | Value |
|----------|-------|
| `VS90COMNTOOLS` | `C:\Program Files (x86)\Microsoft Visual Studio 9.0\Common7\Tools\` |

Registry keys for MSBuild:
- `HKLM\SOFTWARE\Wow6432Node\Microsoft\VisualStudio\9.0\Setup\VC\ProductDir`
- `HKLM\SOFTWARE\Wow6432Node\Microsoft\VisualStudio\9.0\Setup\VS\ProductDir`

## Sources

| File | Size | Provides | Download |
|------|------|----------|----------|
| SDK 7.0 | 1.48 GB | VC9 SP1 compiler, CRT/STL, x64 cross-compiler, WinSDK | Wayback Machine captures, see `downloads.txt` |
| VS2008 SP1 | 832 MB | Debug CRT (optional `--include-debug-crt`) | microsoft.com, see `downloads.txt` |
| MSBuild v90 | 8 KB | `.props` + `.targets` for `PlatformToolset=v90` | bundled in `MSBuild/v90/` |

Microsoft's original SDK 7.0 download link is no longer available; the ISO is sourced
from the Wayback Machine. `downloads.txt` holds every URL with the file's size and SHA-256; the scripts
and CI read it from there.

### Why these ISOs?

**Windows SDK 7.0** bundles the VC9 SP1 compiler (cl.exe 15.0.30729.1) with the full
Windows SDK — headers, libs, x64 cross-compiler, PGO, and OpenMP — all in one
1.48 GB download.  The alternative (VS2008 Express SP1, 749 MB) uses the same x86
compiler binary but is missing x64/IA64 cross-compilers, PGO tools, OpenMP, and
ships fewer libs (23 vs 29 in `VC/lib`).  Express also lacks a Windows SDK —
you'd need a second download.

**VS2008 SP1 ISO** is only needed for debug CRT (`/MDd`, `/MTd`).  The base SDK
ships release CRT only.  The SP1 ISO contains a `.msp` patch with the debug libs
(`msvcrtd.lib`, `libcmtd.lib`, etc.) and debug runtime DLLs (`MSVCR90D.dll`).

**MSBuild v90 toolset files** are the stock `.props` and `.targets` from Visual
Studio 2010 (byte-identical to the originals in `vs_setup.cab`, dated 2009-11-11).
These enable MSBuild to locate the VC9 compiler via registry keys when a project
sets `<PlatformToolset>v90</PlatformToolset>`. For VS2017 and later, `install-vc9.ps1`
generates `Toolset.props` and `Toolset.targets` from them, which set the VC9 and SDK 7.0
paths directly (no `vcvars32.bat` needed) and turn off the compiler and linker switches
that are newer than VC9.

**Warning**: The [archive.org GRMSDK**X** item](https://archive.org/download/grmsdkx-en-dvd/GRMSDK_EN_DVD.iso) is SDK **7.1** (VC**10**/cl 16.0, 568 MB); do **not** use it. The correct SDK 7.0 ISO is 1.48 GB from the Wayback Machine URLs in `downloads.txt`.

## Optional Add-ons (from VS2008 SP1)

The base install (Windows SDK 7.0) includes the compiler and release CRT libs.
The optional debug CRT comes from a single additional download — the **VS2008 SP1**
ISO (832 MB, see [Sources](#sources) for the URL).

### Debug CRT

```powershell
.\install-vc9.ps1 -IncludeDebugCRT
```

Adds debug CRT libs (`msvcrtd.lib`, `libcmtd.lib`, etc.) and debug runtime DLLs
(`MSVCR90D.dll`, `MSVCP90D.dll`).  Enables `/MDd` and `/MTd` configurations for
debug heap validation, CRT assertions, and iterator debugging (~23 MB installed).
See [CRT configuration](#crt-configuration).

## Troubleshooting

### "Platform Toolset v90 cannot be found"
Re-run `install-vc9.ps1` as Administrator.

### "Cannot open include file: 'array'"
VC9 not installed correctly. Check that `cl.exe` exists:
```cmd
dir "C:\Program Files (x86)\Microsoft Visual Studio 9.0\VC\bin\cl.exe"
```

### "Cannot open include file: 'stdint.h'"
Visual C++ has this header only since 2010. For code that needs it, add `compat\include` of this repository to the
include path of the project (nothing here does that by itself):
```cmd
cl /I vc9-toolset\compat\include ...
```
In a `.vcxproj` it goes into `AdditionalIncludeDirectories`; the action has the path as the output `compat-include-dir`,
the CMake module as `VC9_COMPAT_INCLUDE_DIR`. It has all types, limits and constants of C99, for C and C++, x86 and x64.
clang brings its own `stdint.h` and does not need it.

### cl.exe crashes with STATUS_DLL_NOT_FOUND (0xC0000135)
`cl.exe` depends on `mspdb80.dll`, `mspdbcore.dll`, `msobj80.dll`, and `mspdbsrv.exe`, which the SDK MSI installs to `Common7\IDE` instead of `VC\bin`. The install script automatically copies these to `VC\bin` (Step 2). If you installed VC9 manually, copy them yourself:
```cmd
copy "%ProgramFiles(x86)%\Microsoft Visual Studio 9.0\Common7\IDE\mspdb80.dll" "%ProgramFiles(x86)%\Microsoft Visual Studio 9.0\VC\bin\"
```

### 7-Zip not found
Install 7-Zip and ensure it's in your PATH:
```powershell
winget install 7zip.7zip
```

## Linux / Cross-Platform Extraction

For Linux or WSL (no Windows required; macOS is untested). The extraction runs as a normal user; only
installing the prerequisites needs root:

```bash
# Prerequisites (plus bash, curl and sha256sum or shasum)
sudo apt install p7zip-full msitools   # Debian/Ubuntu
# brew install 7-zip msitools           # macOS (untested)

./extract-vc9.sh ~/vc9sp1
```

This extracts the full toolchain to a portable directory (~343 MB, ~2950 files) and
automatically creates case-insensitive symlinks so headers resolve correctly on Linux:

```
vc9sp1/
├── VC/bin/           cl.exe (15.0.30729.1), link.exe, ml.exe
│   └── x86_amd64/   x64 cross-compiler
├── VC/include/       C++ STL, CRT, TR1 headers
├── VC/lib/           x86 libs (msvcrt.lib, msvcprt.lib, ...)
│   └── amd64/        x64 libs
├── WinSDK/Include/   windows.h, winnt.h, etc.
├── WinSDK/Lib/       kernel32.lib, user32.lib, etc. (x86)
│   └── x64/          x64 SDK libs
└── MSBuild/v90/      .props + .targets for MSBuild
```

### CMake FetchContent

Use with CMake to download and extract at configure time (requires CMake 3.19+):

```cmake
include(FetchContent)
FetchContent_Declare(vc9_toolset
    GIT_REPOSITORY https://github.com/JohnsterID/vc9-toolset.git
    GIT_TAG        v1.1.1   # or a full commit SHA
)
FetchContent_MakeAvailable(vc9_toolset)

vc9_setup("${CMAKE_BINARY_DIR}/vc9sp1")

# Path variables:
#   VC9_ROOT, VC9_BIN_DIR, VC9_INCLUDE_DIRS, VC9_LIB_DIRS,
#   WINSDK_INCLUDE_DIR, WINSDK_LIB_DIR
#
# Cross-compilation helpers:
#   VC9_COMPAT_HEADER       — compat/vc9_compat.h  (SAL/driver annotation stubs)
#   VC9_RUNTIME_STUBS_SRC   — compat/vc9_runtime_stubs.cpp (link-time stubs)
#   VC9_COMPAT_INCLUDE_DIR  - compat/include (stdint.h for cl.exe)
#   VC9_CLANG_COMPILE_FLAGS — ready-made flag list for clang cross-compilation
#   VC9_CLANG_LINK_LIBS     — CRT + kernel32 link libs for selected VC9_CRT
```

The `vc9_setup()` function (from `vc9-toolset.cmake`) runs `extract-vc9.sh` on first
configure, then caches the result. Subsequent configures skip extraction.

### Clang Cross-Compilation from Linux

Cross-compile Windows PE32 binaries from Linux using `clang` + `lld-link` with the
extracted VC9 headers and libs.

**Prerequisites:** `clang`, `lld`, and for CMake builds `llvm-rc` from LLVM's tools (e.g. `apt install clang lld llvm`;
since Ubuntu 26.04 the clang package no longer pulls in `llvm`, and CMake's Windows-Clang module needs a resource
compiler)

#### Quick start (command line)

```bash
VC9=~/vc9sp1
COMPAT=/path/to/vc9-toolset/compat

# Compile C
clang --target=i686-pc-windows-msvc \
  -fms-compatibility -fms-extensions \
  -include "$COMPAT/vc9_compat.h" \
  -U_MSC_VER -D_MSC_VER=1500 \
  -nostdlibinc -idirafter "$VC9/VC/include" -idirafter "$VC9/WinSDK/Include" \
  -c myfile.c -o myfile.obj

# Compile C++
clang++ --target=i686-pc-windows-msvc \
  -fms-compatibility -fms-extensions -fdelayed-template-parsing \
  -include "$COMPAT/vc9_compat.h" \
  -U_MSC_VER -D_MSC_VER=1500 \
  -nostdlibinc -idirafter "$VC9/VC/include" -idirafter "$VC9/WinSDK/Include" \
  -c myfile.cpp -o myfile.obj

# Compile runtime stubs (needed for C++ linking)
clang++ --target=i686-pc-windows-msvc \
  -fms-compatibility -fms-extensions \
  -nostdlibinc -idirafter "$VC9/VC/include" \
  -c "$COMPAT/vc9_runtime_stubs.cpp" -o vc9_stubs.obj

# Link (C)
lld-link /OUT:myapp.exe /MACHINE:x86 /SUBSYSTEM:CONSOLE /ENTRY:mainCRTStartup \
  /LIBPATH:"$VC9/VC/lib" /LIBPATH:"$VC9/WinSDK/Lib" \
  myfile.obj msvcrt.lib kernel32.lib

# Link (C++)
lld-link /OUT:myapp.exe /MACHINE:x86 /SUBSYSTEM:CONSOLE /ENTRY:mainCRTStartup \
  /LIBPATH:"$VC9/VC/lib" /LIBPATH:"$VC9/WinSDK/Lib" \
  myfile.obj vc9_stubs.obj msvcrt.lib msvcprt.lib kernel32.lib
```

#### CMake toolchain file

`toolchain/vc9-cross-x86.cmake` (Win32) and `toolchain/vc9-cross-x64.cmake` (x64) set clang, `lld-link`,
`llvm-rc` and the VC9 library paths; `vc9_setup()` and `vc9_target_setup(<target>)` from `vc9-toolset.cmake` add
the include paths, flags and CRT libraries (see the `action-linux` job in `.github/workflows/ci.yml`):

```bash
cmake -G Ninja -B build \
  -DCMAKE_TOOLCHAIN_FILE=/path/to/vc9-toolset/toolchain/vc9-cross-x86.cmake \
  -DVC9_ROOT=/path/to/vc9sp1
```

### C++ standard support

When cross-compiling with clang, the C++ **language** standard can be set
independently of the VC9 **library** (STL).  Clang provides the language
features; the VC9 headers provide the standard library.

| Standard | Language features | VC9 STL | Status |
|----------|-------------------|---------|--------|
| C++03 | *(baseline)* | full | supported |
| C++11 | auto, lambda, nullptr, constexpr, range-for, rvalue refs, scoped enums, variadic templates, ... | full | supported |
| C++14 | generic lambdas, relaxed constexpr, variable templates, binary literals, `decltype(auto)`, ... | full | supported |
| C++17 | structured bindings, `if constexpr`, fold expressions, inline variables, nested namespaces, `[[nodiscard]]`, ... | full | supported |
| C++20 | concepts, `consteval`, `constinit`, designated initializers, abbreviated templates, `using enum`, `[[likely]]`, ... | full | supported |
| C++23 | deducing this, `static operator()`, `if consteval`, multidimensional `operator[]`, `auto(x)`, `[[assume]]`, ... | full | supported |
| C++26 | | | **fails** with clang 19 and later -- deleting a pointer to an incomplete type, `void*` included, became ill-formed (P3144R2), which breaks VC9's `xlocale` and `xlocnum` headers (included by `<iostream>`); clang 18 only warns |

All standards from C++03 through C++23 compile and link on both x86 and
x64.  CI pins the clang versions it tests, so a runner image update cannot
change the result unnoticed:

| Job | clang |
|-----|-------|
| `linux-cross-compile-x86` (runs `test/probe-cpp-std.sh`) | 18 and 20 (Ubuntu 24.04's `clang-18`, `clang-20`), 21 (Ubuntu 26.04's `clang-21`) |
| `linux-cross-compile-x64`, `linux-sp1-addons` | 20 (Ubuntu 24.04's `clang-20`) |
| `windows-clang-cl` (builds the probe as C++23) | LLVM 20.1.8 |
| `action-linux` | the image's `clang` package, unpinned (18 on `ubuntu-24.04`) |

The generated PE32/PE32+ binaries import MSVCR90.dll/MSVCP90.dll (or no
CRT DLL with `/MT`) and nothing from a newer Visual C++ runtime; CI fails
otherwise (`test/check-pe-imports.sh`).

**Key constraints:**

- **`-fdelayed-template-parsing` is mandatory.** VC9 headers rely on
  MSVC-style lazy template parsing.  Without this flag, templates in
  `<xutility>` fail to resolve `::stdext::` and
  `::_invalid_parameter_noinfo()`.  The toolchain cmake module sets this
  automatically.

- **VC9 include directories go after clang's builtin headers.**  Use
  `-nostdlibinc -idirafter` with clang (or `-imsvc` with clang-cl), not
  `-isystem`, `-I` or `/external:I`, which put VC9's `stdarg.h` and
  `vadefs.h` first.  VC9's `va_start` takes the address of the last named
  parameter, so a variadic function that clang inlines reads its arguments
  from the wrong stack slots; clang's own headers use `__builtin_va_start`.
  `-nostdlibinc` keeps an MSVC or Windows SDK that clang finds on the host
  out of the search path.  `VC9_CLANG_COMPILE_FLAGS` and
  `vc9_target_setup()` do this, and `test/smoke.c` / `test/smoke.cpp` fail
  to compile when the order is wrong.

- **Library is C++03 + TR1.**  Language features are unlimited (up to
  C++23), but the STL containers, algorithms, and utilities are VC9's
  C++03 implementations.  C++11 library additions (`<thread>`,
  `<chrono>`, `<regex>`, `<type_traits>`, `<atomic>`, etc.) are not
  available.  TR1 extensions (`std::tr1::shared_ptr`,
  `std::tr1::unordered_map`, etc.) are available via `_HAS_TR1`.

- **`-Wno-delayed-template-parsing-in-cxx20`** is included in the
  toolchain flags to suppress clang's deprecation warning at C++20+.

- **Set the language standard explicitly.**  Without `-std`, clang picks
  it from the MSVC version it emulates: C++11 below 19.00, C++14 from
  19.00.  clang-cl with `-fms-compatibility-version=15.00` builds as
  C++11, and so does clang-cl run from a VC9 environment on Windows,
  where it takes 15.00 from VC9's `cl.exe` on `PATH`.  clang with
  `--target=*-windows-msvc` and no version builds as C++14 (it assumes
  19.33).  Pass `-std=c++NN` / `/std:c++NN` or set `CMAKE_CXX_STANDARD`,
  so the standard, and with it sized deallocation, does not depend on the
  environment.

- **Sized deallocation (clang 19 and later, C++14 and later).**  Clang 19
  turned `-fsized-deallocation` on by default from C++14, so `delete`
  calls `operator delete(void*, size_t)` and `delete[]` of a type with a
  destructor calls `operator delete[](void*, size_t)`; the VC9 CRT has
  neither.  Either link `compat/vc9_runtime_stubs.cpp`, which forwards
  both to the unsized operators (so a replaced global `operator delete`
  still receives every block), or turn sized deallocation off with
  `-fno-sized-deallocation` (clang) or `/Zc:sizedDealloc-` (clang-cl).
  C++11 builds and clang 18 never call them.  CI checks both ways.

**CMake:**

```cmake
set(CMAKE_CXX_STANDARD 23)          # use C++23 language features
set(CMAKE_CXX_STANDARD_REQUIRED ON)
```

**Command line:**

```bash
clang++ -std=c++23 --target=i686-pc-windows-msvc \
  -fms-compatibility -fms-extensions -fdelayed-template-parsing \
  -Wno-delayed-template-parsing-in-cxx20 \
  -include "$COMPAT/vc9_compat.h" \
  -U_MSC_VER -D_MSC_VER=1500 \
  -nostdlibinc -idirafter "$VC9/VC/include" -idirafter "$VC9/WinSDK/Include" \
  -c myfile.cpp -o myfile.obj
```

**Probe test:** `test/cpp_std_probe.cpp` exercises language features from
each standard level combined with VC9 STL types.  Run
`test/probe-cpp-std.sh <vc9_root>` to test all 6 standards on both
architectures (12 compile+link combinations).

### Compat layer explained

The `compat/` directory handles two categories of issues when using VC9/SDK 7.0
headers with clang on Linux:

| File | When needed | What it fixes |
|------|-------------|---------------|
| `vc9_compat.h` | Always (compile-time) | SAL annotation paths, `__drv_*` driver macros, CRT runtime macros (`_DLL`, `_MT`; see [CRT configuration](#crt-configuration)), `_CRT_SECURE_NO_WARNINGS` |
| `vc9_runtime_stubs.cpp` | C++ linking only | `__std_terminate`, sized `operator delete` and `operator delete[]` (clang 19+, C++14+; see [sized deallocation](#c-standard-support)), magic-static init (`_Init_thread_*`) |

`compat/include/stdint.h` is for `cl.exe`, not for clang: see
["Cannot open include file: 'stdint.h'"](#cannot-open-include-file-stdinth).

Use `vc9_compat.h` via `-include compat/vc9_compat.h` (one flag) instead of 30+
individual `-D` flags on the command line.

#### CRT configuration

The compat header defaults to `/MD` (DLL runtime).  To select static CRT,
define `VC9_STATIC_CRT`:

| Config | Compile flags | Link libs | Runtime |
|--------|---------------|-----------|---------|
| `/MD` *(default)* | *(none — compat header sets `_DLL _MT`)* | `msvcrt.lib msvcprt.lib` | MSVCR90.dll, MSVCP90.dll |
| `/MT` | `-DVC9_STATIC_CRT` | `libcmt.lib libcpmt.lib` | *(static, no DLL)* |
| `/MDd` | `-D_DEBUG` | `msvcrtd.lib msvcprtd.lib` | MSVCR90D.dll, MSVCP90D.dll |
| `/MTd` | `-DVC9_STATIC_CRT -D_DEBUG` | `libcmtd.lib libcpmtd.lib` | *(static debug)* |

> **Note:** `/MDd` and `/MTd` require debug libs not included in Windows
> SDK 7.0.  See [Optional Add-ons](#optional-add-ons-from-vs2008-sp1) to
> install them from VS2008 SP1.

⚠️ **ABI constraint:** when building a DLL loaded by a host process, your
CRT configuration **must match** the host.  Mixing `/MD` and `/MT` across a
DLL boundary causes cross-heap crashes (memory allocated by one CRT freed by
another).  Standalone executables can use either configuration.

**CMake (clang cross-compile):** set `VC9_CRT` before calling `vc9_setup()`:

```cmake
set(VC9_CRT "MT")                           # /MT — static CRT
vc9_setup("${CMAKE_BINARY_DIR}/vc9sp1")

target_compile_options(mylib PRIVATE ${VC9_CLANG_COMPILE_FLAGS})
target_link_libraries(mylib PRIVATE ${VC9_CLANG_LINK_LIBS})
# VC9_CLANG_LINK_LIBS = libcmt.lib libcpmt.lib kernel32.lib (for MT)
```

Valid values: `MD` *(default)*, `MDd`, `MT`, `MTd`.  The module sets the correct
compile defines and exports matching link libs in `VC9_CLANG_LINK_LIBS`.

**MSBuild / vcxproj (native cl.exe):** set `<RuntimeLibrary>` in your project —
cl.exe handles `_DLL`/`_MT`/`_DEBUG` automatically:

| RuntimeLibrary | cl.exe switch |
|----------------|---------------|
| `MultiThreadedDLL` | `/MD` |
| `MultiThreadedDebugDLL` | `/MDd` |
| `MultiThreaded` | `/MT` |
| `MultiThreadedDebug` | `/MTd` |

Projects needing specific STL ABI settings (e.g. `_SECURE_SCL=0`,
`_HAS_ITERATOR_DEBUGGING=0`) should define those in their own headers —
they are project-specific, not toolchain-universal.

## License

GPL-3.0 (see `LICENSE`). The two files in `MSBuild/v90/` are Microsoft's unmodified Visual Studio 2010 toolset
files (copyright Microsoft Corporation, see their headers) and are not covered by that license. The VC9 and SDK 7.0
files themselves are not in this repository; the scripts download them from Microsoft's URLs (or the Wayback
Machine's capture of them).

## See Also

- [Community-Patch-DLL](https://github.com/JohnsterID/Community-Patch-DLL) - Example project using v90
- [archaic-msvc/msvc900](https://github.com/archaic-msvc/msvc900) - Pre-extracted VC9 toolchain (RTM, not SP1)
