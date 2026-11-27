# Auth Service

## Development, Building and Testing

This project is a CMake project that requires an environment with the following tools and libraries:

- CMake in the required version (see CMakeLists.txt)
- googletest (only if unit tests are to be built; can be disabled)
- Additional dependencies are fetched during the CMake build via PkgConfig when configured accordingly. Otherwise they are downloaded via FetchContent:
  - [wdx-core](https://svgithub01001.wago.local/BU-Automation/wdx-core/)
  - [common-header](https://svgithub01001.wago.local/BU-Automation/common-header/)
  - [daemon-utils](https://svgithub01001.wago.local/BU-Automation/daemon-utils/)
  - [wdx-linux](https://svgithub01001.wago.local/BU-Automation/wdx-linux/)

### VS Code Configuration

For development in VS Code, the following CMake configuration arguments should be set in `.vscode/settings.json`:

```json
"cmake.configureArgs": [
    "-DFETCHCONTENT_SOURCE_DIR_WDX-CORE=${workspaceFolder}/../wdx-core",
    "-DFETCHCONTENT_SOURCE_DIR_COMMON-HEADER=${workspaceFolder}/../common-header",
    "-DFETCHCONTENT_SOURCE_DIR_DAEMON-UTILS=${workspaceFolder}/../daemon-utils",
    "-DFETCHCONTENT_SOURCE_DIR_WDX-LINUX=${workspaceFolder}/../wdx-linux"
]
```

This configuration instructs CMake to use the repositories from the adjacent directories instead of downloading them via FetchContent. This speeds up the build process and enables local changes to the dependencies during development.

## Static code analysis

For the JavaScript and CSS files use ESLint to run checks. You will need NodeJS to do so.  

```bash
npm install --global eslint
cd www/auth
cd www/auth
npx eslint
```

To run ESLint inside VSCode, install Microsoft's [ESLint extenstion](https://marketplace.visualstudio.com/items?itemName=dbaeumer.vscode-eslint) and follow its instructions for setup.
