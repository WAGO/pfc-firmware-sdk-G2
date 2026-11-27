# WAGO C++ Standard Library

wstd provides generic C++ utilities.
Please note that part of the library is bound to Linux, however, some parts are OS-independent and may be deployed on other operating systems employed at WAGO.

## C++ version

Portions of the library are written against c++23 standard, whereas some are compatible with c++17.
Compatibility with c++17 is kept to allow the code to be shared with other platforms than Linux.


## Building

The project uses [CMake](https://cmake.org/) for building the library and unit-tests. Currently the minimal required version is 3.12 - providing direct support of C++23 standard settings.

It is recommended to build the project in a build tree and leave source tree intact.
```
cd wstd
mkdir build; cd build
cmake ..; make
```
Please note that there are three main build types:
*  Release
*  Debug
*  RelWithDebInfo

Please note that 'Release' type is the default and is automatically assumed if no build type is explicitly selected.
A build type may be selected using the following parameter: `cmake -DCMAKE_BUILD_TYPE=RelWithDebInfo ..`.
Also in order to see exact compilation flags make can be called with verbosity parameter: `make VERBOSE=1`.

## Unit-Tests

Unit-tests are implemented using [Google Test](https://github.com/google/googletest) framework. The minimum required version is 1.8.1.
All unit tests are compiled into `alltests` application.

## Static Code Analysis

This project integrates Parasoft C/C++test for comprehensive static code analysis, supporting multiple coding standards and providing detailed quality reports. The analysis tools are available both within the DevContainer environment and through the Yocto-based Platform (YBP) SDK.

### Available Analysis Targets

The project provides several pre-configured analysis targets for different coding standards:

```bash
# List all available targets to verify SCA targets are present
cmake --build build/ -t help

# Available SCA targets:
# - cpptest-wagoseicertcpp    (WAGO SEI CERT C++ guidelines)
# - cpptest-wagoseicertc      (WAGO SEI CERT C guidelines)
# - cpptest-seicertcpp        (SEI CERT C++ standard)
# - cpptest-seicertcguidelines (SEI CERT C guidelines)
```

### Running Static Code Analysis

#### Quick Analysis
Execute the recommended WAGO SEI CERT C++ analysis from the project root directory:

```bash
# Configure the project
cmake -B build -S .

# Build it (required for analysis)
cmake --build build/

# Run static code analysis
cmake --build build/ -t cpptest-wagoseicertcpp
```

### Analysis Results

#### Output Location
Analysis results are generated in multiple formats:
```
build/cpptest/wagoseicertcpp/reports/
├── report.xml      # Machine-readable results for IDE integration
├── report.html     # Human-readable HTML report
└── *.sarif         # Static Analysis Results Interchange Format
```

#### Report Formats
- **XML Format**: Primary format for IDE integration and automated processing
- **HTML Format**: Comprehensive web-based report with detailed findings
- **SARIF Format**: Industry-standard format for integration with various tools

### IDE Integration

#### Visual Studio Code
The DevContainer automatically installs the Parasoft C/C++test extension (`parasoft.vscode-cpptest`) for seamless IDE integration.

**Importing Results:**
1. Open Command Palette (`Ctrl+Shift+P`)
2. Select `C/C++test: Import Results From...`
3. Choose `Import results from a local file`
4. Navigate to: `build/cpptest/wagoseicertcpp/reports/report.xml`

**Viewing Results:**
- Analysis violations appear in the **PROBLEMS** panel
- Click on violations to navigate directly to the problematic code
- View detailed explanations and remediation suggestions

#### Command Line Integration
```bash
# Generate and view HTML report
cmake --build build/ -t cpptest-wagoseicertcpp
xdg-open build/cpptest/wagoseicertcpp/reports/report.html
```

### Violation Remediation
Document systematic suppressions in `parasoft.suppress` files located in source directories.

## Doxygen

The project uses Doxygen for API documentation.
In order to generate the documentation use a custome makefile tartget 'doc'.
```
cd wstd
mkdir build; cd build
cmake ..; make doc
```
Please note that at this time the Doxygen configuration assumes out-of-tree build from a sub-directory.

## Artifactory integration

Packaged sources of this library can be found in Artifactory here:
* [Artifactory](https://artifactory/ui/repos/tree/General/pl_controller-generic-prod-local/wago_intern/wstd-Source)
