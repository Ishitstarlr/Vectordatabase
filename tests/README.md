# Automated checks

The checks are built and run through CTest:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

`vectorforge_tests.cpp` covers distance formulas, invalid inputs, storage and update behavior, top-K search, append-only log replay, and non-copyable resource-owning classes. It uses the C++ standard library only; no external test framework is required.
