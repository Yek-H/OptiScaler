# DX11 mesh LOD standalone prototype

The helper generates a separate index buffer for validated, application-owned static triangle lists. It uses meshoptimizer v1.3 (MIT, pinned to 9e1f07b159d3cb777f1c67ed31fc11fd117986f4). The original positions and indices are not modified. The target reduction is not guaranteed: border constraints and geometric error take precedence.

This first stage deliberately does not modify any D3D11 draw hooks, resources, shaders, mipmaps, transparency, or other rendering features. The INI keys are parsed and saved but do not affect game rendering yet. The standalone test exercises the helper directly.

From the repository root, with CMake 3.20+ and a C++20 compiler:

```sh
git submodule update --init external/meshoptimizer
cmake -S tests/mesh_lod -B build/mesh_lod
cmake --build build/mesh_lod --config Release
ctest --test-dir build/mesh_lod -C Release --output-on-failure
```

The tests use a known static grid to check triangle reduction at 25, 50, 75 and 90 percent, valid indices, repeatability, border preservation, input immutability, disabled behavior, and rejection of invalid inputs. They do not validate rendering in a game.

The existing OptiScaler MSBuild project compiles the helper and required meshoptimizer translation units. The existing GitHub Actions workflows are unchanged.
