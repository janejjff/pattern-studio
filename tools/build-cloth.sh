#!/bin/sh
cd "$(dirname "$0")" && clang --target=wasm32 -O3 -ffast-math -msimd128 -mbulk-memory -nostdlib -Wl,--no-entry -Wl,-z,stack-size=65536 -o /tmp/cloth.wasm cloth.c && printf 'window.CLOTH_WASM="%s";\n' "$(base64 -w0 /tmp/cloth.wasm)" > ../vendor/cloth.js && ls -l ../vendor/cloth.js
