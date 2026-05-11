# Logic Visualizer (WebAssembly + Cytoscape)

Короткий опис і що і як зібрати 

## Що в архіві
- `CMakeLists.txt` — конфігурація CMake (орієнтована на Emscripten)
- `logic_core.cpp` — C++ ядро з Emscripten-біндінгами
- `index.html`, `style.css`, `app.js` — фронтенд з Cytoscape
- `README.md` — цей файл

## Побудова (локально)
1. Встановіть [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html).
2. Активуйте Emscripten (emsdk activate та source emsdk_env.sh або еквівалент для вашої системи).
3. Створіть папку збірки та виконайте:
   ```bash
   emcmake cmake -S . -B build
   emmake cmake --build build
   ```
   Це згенерує `logic_core.js` / `logic_core.wasm` (ідентифікатори можуть відрізнятися залежно від опцій Emscripten).
4. Відкрийте `index.html` у локальному HTTP-сервері (наприклад, `python -m http.server`) — браузери не дозволяють завантажувати WASM через `file://`.


