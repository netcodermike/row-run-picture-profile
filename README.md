# Row Run Picture Profile

Count runs in a plain-text pixel grid and compare symbol usage and run-length storage by row.

![Output from the bundled sample run](docs/demo.webp)

## Run

Use A C17 compiler such as Clang, GCC, or Microsoft C.

```sh
cc -std=c17 -O2 -o row-profile main.c
./row-profile sample.txt
```

Set one printable ASCII character per pixel and give each row the same width. Spaces and the reserved characters colon and vertical bar are excluded. The estimated representation uses decimal count, colon, and symbol per run, with a vertical bar between runs. Both byte totals exclude line endings. On Windows, use a Visual Studio Developer Command Prompt and build with cl /nologo /std:c17 /D_CRT_SECURE_NO_WARNINGS /Fe:row-profile.exe main.c.

Run `python check.py` with Python 3.11 or newer to verify the sample and validation behavior.
