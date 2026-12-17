# Патчи относительно Freesm Launcher 2.3.2 (macOS, fat x86_64+arm64)

`binary-patch.py` применяет к бинарнику `freesmlauncher`/`auroralauncher`:

1. **Горизонтальная панель инстансов** — `setOrientation(Qt::Vertical)` → `Qt::Horizontal`
   (x86 `0x82740D=0x01`, arm64 `0x1E34B14=0x21`).
2. **Компактная иконка** — `LabeledToolButton::resetIcon`: 160×80 → 64×32, minHeight 80 → 32
   (фиксированные смещения для обеих архитектур).
3. **Ребрендинг** — equal-length замены строк: `Freesm Launcher`→`Aurora Launcher`,
   `FreesmLauncher`→`AuroraLauncher`, `freesmlauncher`→`auroralauncher`,
   `FREESMLAUNCHER`→`AURORALAUNCHER` (ascii и utf-16-le).
4. **Отключение новостей** — URL ленты → `http://127.0.0.1:9/feed` с NUL-дополнением
   (внешние запросы к лентам Freesm прекращаются; кэш ленты заменяется на `empty-feed.xml`).
5. **Сохранение upstream-эндпоинтов**:
   - standalone-литерал `auroralauncher` → `freesmlauncher` (общий литерал
     `LAUNCHER_APP_BINARY_NAME` и `ELYBY_CLIENT_ID`; Ely.by принимает только
     зарегистрированный клиент `freesmlauncher`);
   - `meta.auroralauncher.org` → `meta.freesmlauncher.org` (зеркало метаданных).
6. **Замена логотипа** — графика upstream-логотипа заменяется на оригинальный
   `aurora-logo.svg` ровно той же длины (2148 байт), чтобы не сломать QRC-структуру.
7. **GPL-атрибуция** — копирайты `Freesm/Prism/PolyMC/MultiMC Contributors` восстанавливаются дословно.

## Файлы

- `aurora-logo.svg` — оригинальная графика логотипа Aurora (ровно 2148 байт).
- `empty-feed.xml` — пустая Atom-лента для кэша новостей.
- `AuroraLauncher.icns` — оригинальная иконка приложения (не логотип Freesm).

Все изменения распространяются по GPL-3.0 вместе с полным исходным кодом в `src/`.
