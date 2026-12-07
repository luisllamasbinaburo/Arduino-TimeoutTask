# Timeline simulator

This host executable compiles the real library against a deterministic fake Arduino clock.
It writes a self-contained SVG timeline to the path passed as its argument.

From the repository root:

```sh
cmake -S extras/test -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
# Windows / Visual Studio:
build/Release/simulator docs/images/timeline.svg
# Linux / macOS:
# build/simulator docs/images/timeline.svg
```

The fake clock is for repeatable host tests; it does not simulate electrical behavior.
The SVG has a fixed dark background so its labels remain legible in either GitHub theme.
