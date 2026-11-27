# Daemon Utils

## Jenkins build status

[![Build Status](https://aut-jenkins.wago.local/jenkins/buildStatus/icon?job=firmware%2Fwdx%2Fdaemon-utils%2Fmain&&style=plastic&subject=%23${buildId}%20took%20${duration})](https://aut-jenkins.wago.local/jenkins/job/firmware/job/wdx/job/daemon-utils/)

---

## Development, Building and Testing

This project is a CMake project that requires an environment with the following tools and libraries:

- CMake in the required version (see CMakeLists.txt)
- googletest (only if unit tests are to be built; can be disabled)
- Additional dependencies are fetched during the CMake build via PkgConfig when configured accordingly. Otherwise they are downloaded via FetchContent:
  - [common-header](https://svgithub01001.wago.local/BU-Automation/common-header/)

### VS Code Configuration

For development in VS Code, the following CMake configuration arguments should be set in `.vscode/settings.json`:

```json
"cmake.configureArgs": [
    "-DFETCHCONTENT_SOURCE_DIR_COMMON-HEADER=${workspaceFolder}/../common-header"
]
```

This configuration instructs CMake to use the `common-header` repository from the adjacent directory instead of downloading it via FetchContent. This speeds up the build process and enables local changes to `common-header` during development.
