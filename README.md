# Arcane Engine

## Supported platforms
Currently, Arcane Engine supports the following platforms:

Operating system:
- Linux

CPU architecture:
- x86-64

Compiler:
- GCC

## Build from source
To build from source, first, check if you platform OS, architecture and compiler are in the list of supported platforms.
Then, execute the following steps:

### 1. Download source code
```bash
git clone https://github.com/ArcaneDevelopments/ArcaneEngine
```

### 2. Download and install premake
You can download premake from [here](https://github.com/premake/premake-core/releases).

### 3. Generate build files
```bash
premake5 gmake
```

### 4. Compile the entire project
For an optimized build without debug symbols, run:
```bash
make -C ./Build config=release
```

For an unoptimized build with debug symbols, run:
```bash
make -C ./Build config=debug
```

The output binaries will then be in ```./Arcane.Editor/Binaries/Output/{config}```
