# ConciseLang

Self-contained C++20 procedural game language SDK & `.cl` -> Axmol C++20 transpiler.

Build:
  cmake -B build -DCMAKE_BUILD_TYPE=Release
  cmake --build build --config Release

Transpile:
  ./build/conciselang_c examples/main.cl out/
