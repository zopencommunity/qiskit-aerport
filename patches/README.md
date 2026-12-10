# qiskit-aerport patches (zos.patch)

Applied to the qiskit-aer 0.18.4 source for a native z/OS C++ build:

1. `CMakeLists.txt` — `AER_BLAS_LIBRARIES` override: explicitly provide
   the BLAS/LAPACK libraries (zopen blis + lapack ports) instead of
   CMake's FindBLAS discovery, which knows nothing of z/OS.
2. `cmake/dependency_utils.cmake` — vendored-dependency injection:
   `AER_VENDORED_DEPS_DIR` provides nlohmann_json 3.11.3 (header-only)
   and spdlog 1.14.1 (built as a static subdirectory), aliased into the
   `AER_DEPENDENCY_PKG::` namespace Aer links against.
3. `src/simulators/extended_stabilizer/ch_runner.hpp` — the single
   `thread_local` cache becomes a plain static (no TLS support in the
   z/OS clang; the build is serial, so this is safe).
4. `src/controllers/state_controller.hpp` — the file-scope `using uint_t`
   block (and friends) moved inside `namespace AER`: z/OS
   `<localdef.h>` defines a global `uint_t` (unsigned int) which
   collided with Aer's global alias and made `uint_t`/`reg_t` ambiguous
   in the pybind11 bindings.
5. `qiskit_aer/backends/wrappers/*.hpp` — unqualified `uint_t`/`reg_t`
   qualified as `AER::` (same collision).

## Build notes (in the buildenv, not patches)

- **Serial build**: z/OS Open XL clang has no OpenMP; every OpenMP use
  in Aer is `#ifdef _OPENMP`-guarded, so the simulator runs
  single-threaded (correct results, no parallelism). The check phase
  verifies a Bell-state simulation.
- **pybind11 TLS patch**: pybind11 3.x uses `thread_local` in five
  places; the buildenv seds them to plain statics after pip install
  (same no-TLS constraint). Subinterpreter support paths are inert.
- **Feature-test macros**: `-D__SUSV3_THR` is required for
  `PTHREAD_COND_INITIALIZER` (libc++ needs it); `-D_OPEN_THREADS` must
  NOT be used (it is mutually exclusive with the SUSV3 thread macros
  and silently breaks `<mutex>`/`<condition_variable>`).
- **BLIS** provides the Fortran BLAS symbols (ddot_, zgemm_, ...);
  **lapack** the LAPACK eigensolvers; **zoslib** resolves BLIS's
  `__pthread_create_extended`.
- **`_xlcabsv`/`_xlzabsv`**: z/OS XL C complex-abs runtime helpers
  that live in CEE.SCEELIB (not in the clang default SYSLIB
  concatenation). The port compiles equivalent stubs (`zos_absv.c`)
  and links them positionally.
- **The GIL trap**: linking the extension against `libpython3.12.so`
  directly records the dependency as an absolute path; the loader then
  loads a SECOND copy of CPython alongside the interpreter's (GIL
  fatal error at import). Linking via the `libpython3.12.x`
  **side-deck** records the DLL name `libpython3.12.so`, matching the
  interpreter — the same rule the pyo3 ports follow.
- The wheel is assembled locally (`cp312-cp312-os390_...`): the
  pybind11 module plus the pure-Python `qiskit_aer` package.

## Known limitations

- **Serial execution** (no OpenMP in the z/OS clang): correct results,
  single-threaded performance.
- **Quantum (depolarizing/Kraus) noise errors return empty results** in
  the serial build; readout errors work correctly. The Kraus/superop
  sampling path appears to depend on a code path broken by the
  thread_local removal or the missing OpenMP pragmas — needs
  investigation with an upstream-complete TLS/OpenMP story.
- The `statevector` method (default) and `density_matrix` simulator
  cores compile and produce correct ideal-circuit results.
