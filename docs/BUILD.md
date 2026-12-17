# Сборка Aurora Launcher

## Вариант 1: патч готового бинарника (как собрано в `/Applications/Aurora Launcher.app`)

1. Возьмите официальный бинарник Freesm Launcher 2.3.2 (fat x86_64+arm64) из `.app`-бандла.
2. Скопируйте бандл в `/Applications/Aurora Launcher.app`.
3. Примените патчи:

   ```sh
   python3 patches/binary-patch.py "/Applications/Aurora Launcher.app/Contents/MacOS/auroralauncher"
   ```

   Скрипт выполняет: горизонтальная ориентация панели, компактная иконка 64×32,
   ребрендинг строк ( equal-length ), отключение новостной ленты, сохранение
   upstream-эндпоинтов (Ely.by client id, meta-зеркало), замену логотипа на
   оригинальный и восстановление копирайтов GPL.

4. Переименуйте исполняемый файл в `auroralauncher` (если патч запускался до переименования — уже переименован).
5. Обновите `Info.plist`: `CFBundleName`, `CFBundleDisplayName` = «Aurora Launcher»,
   `CFBundleIdentifier` = `org.auroralauncher.AuroraLauncher`, `CFBundleExecutable` = `auroralauncher`,
   иконка `AuroraLauncher`, уберите Sparkle-ключи (`SUFeedURL`, `SUPublicEDKey`).
6. Переподпишите:

   ```sh
   xattr -cr "/Applications/Aurora Launcher.app"
   codesign --force --deep --sign - "/Applications/Aurora Launcher.app"
   codesign --verify --verbose=1 "/Applications/Aurora Launcher.app"
   ```

## Вариант 2: сборка из исходников (`src/`)

Требования: macOS, CMake, Ninja/Make, Qt 6.8+, ECM, cmark, tomlplusplus, zlib, libarchive, qrencode.

```sh
cmake -S src -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DUSE_QT6=ON \
  -DLauncher_APP_BINARY_NAME=auroralauncher \
  -DLauncher_NEWS_RSS_URL="http://127.0.0.1:9/feed"
cmake --build build
```

`src/program_info/CMakeLists.txt` уже содержит ребрендинг (имя, AppID, домен).
После сборки подставьте оригинальные upstream-эндпоинты там же, где их сохраняет
`binary-patch.py` (клиент Ely.by `freesmlauncher`, зеркало `meta.freesmlauncher.org`),
и замените логотип-ресурс на `patches/aurora-logo.svg` (ровно 2148 байт).

## Проверка после сборки

- Заголовок окна: «Aurora Launcher Maple 2.3.2».
- Панель инстансов снизу, кнопки горизонтальные, иконка видна.
- Новости не отображаются, в логах нет запросов к лентам Freesm.
- Вход через Ely.by и фоновое обновление токенов работают (см. логи `RefreshSchedule`).
- Метаданные компонентов грузятся с `meta.freesmlauncher.org`.
