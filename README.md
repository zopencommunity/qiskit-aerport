[![Automatic version updates](https://github.com/zopencommunity/qiskit-aerport/actions/workflows/bump.yml/badge.svg)](https://github.com/ZOSOpenTools/qiskit-aerport/actions/workflows/bump.yml)

# qiskit-aer

Aer - high performance circuit simulators for Qiskit, with noise models

# Installation and Usage

Use the zopen package manager ([QuickStart Guide](https://zopen.community/#/Guides/QuickStart)) to install:
```bash
zopen install qiskit-aer
```

# Building from Source

1. Clone the repository:
```bash
git clone https://github.com/zopencommunity/qiskit-aerport.git
cd qiskit-aerport
```
2. Build using zopen:
```bash
zopen build -vv
```

See the [zopen porting guide](https://zopen.community/#/Guides/Porting) for more details.

# Documentation


# Troubleshooting

# Contributing
Contributions are welcome! Please follow the [zopen contribution guidelines](https://github.com/zopencommunity/meta/blob/main/CONTRIBUTING.md).

## Building on z/OS

Native C++ build (no cross-compilation): the Aer simulator core
compiles with Open XL clang on z/OS. Serial execution (no OpenMP in the
z/OS clang); BLAS/LAPACK from the zopen blis and lapack ports; spdlog
and nlohmann_json vendored. The check phase runs a Bell-state
simulation through AerSimulator. See `patches/README.md` for the full
catalog of z/OS-specific fixes (TLS, feature macros, the libpython
side-deck/GIL trap).
