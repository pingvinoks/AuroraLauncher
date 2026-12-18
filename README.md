# Aurora Launcher

**Aurora Launcher** — неофициальный форк [Freesm Launcher 2.3.2](https://github.com/FreesmTeam/FreesmLauncher) с темой **Aurora UI**, нижней панелью инстансов и отключёнными новостями сторонних проектов. Распространяется по [GPL-3.0](LICENSE).

- Сайт: **https://aurora-launcher.pages.dev/**
- Репозиторий: **https://github.com/pingvinoks/AuroraLauncher**
- Релизы: **https://github.com/pingvinoks/AuroraLauncher/releases** — сборки для всех ОС (тег `v2.3.2-aurora.1` и далее):
  - **Windows**: x64 и arm64 (MinGW-w64 и MSVC), portable-архивы и Setup .exe
  - **Linux**: x86_64 и aarch64 (AppImage + portable-архивы)
  - **macOS**: отдельные сборки Intel (x86_64) и Apple Silicon (arm64), .zip и .dmg, ad-hoc подпись, минимальная версия macOS 12

## Возможности

- **Тема Aurora UI** — тёмная палитра (`#0A0F1F`–`#2E3A60`), акцент `#7C6CF2`, циан `#5AD9EA`, мягкие многоступенчатые состояния hover/pressed/focus.
- **Панель инстансов внизу** — `QInternal::BottomDock = 3`, перетаскиваемая (`ToolbarsLocked=false`).
- **Горизонтальные компактные кнопки** — иконка инстанса 64×32 вместо 160×80, остаётся видимой.
- **Новости отключены** — никаких запросов к лентам (URL — закрытый локальный порт), панель и пункты меню новостей скрыты.
- **Вход через Ely.by** — OAuth-клиент `freesmlauncher` сохранён: device-code вход, фоновое обновление токенов, скины.
- **Автостарт последнего инстанса** — в конфиге `auroralauncher.cfg`: `AuroraAutoLaunchLastInstance=true`; лаунчер запомнит последний запущенный инстанс и запустит его при старте.
- **Bongo Cat** — оверлей с котиком-счётчиком кликов: меню «Вид → Bongo Cat» (настройка сохраняется в конфиге). На macOS при первом включении запрашивает разрешение «Универсального доступа», чтобы считать клики по всей системе; без разрешения считает клики внутри лаунчера. Оверлей поверх всех окон и «прозрачный» для кликов.
- **Компактные контекстные меню** — тема уменьшила шрифт меню до 11px (широкий Unbounded раздувал контекстные меню).
- **Чистое меню** — пункты Telegram/Discord/Reddit скрыты; «Сообщить об ошибке» ведёт в трекер этого репозитория.
- **Оригинальная идентичность** — имя, бандл-ID `org.auroralauncher.AuroraLauncher`, свои иконки и графика (логотипы upstream в сборках не используются), отдельный каталог данных.
- **Sparkle-обновления отключены** — автообновление не затрёт форк.

## Структура репозитория

```
CMakeLists.txt, launcher/, libraries/, buildconfig/, program_info/, ...
                                исходный код Aurora Launcher (GPL-3.0),
                                корень = корень проекта (как у апстрима)
.github/workflows/              CI: build.yml (матрица 7 сборок) + release.yml (релиз по тегу)
.github/actions/                экшены установки зависимостей и упаковки (Win/Linux/macOS)
program_info/                   брендинг Aurora: SVG/icns/ico, .icon, desktop/metainfo/mime
patches/
  binary-patch.py               патчи готового бинарника 2.3.2 (macOS) — альтернатива сборке
  aurora-logo.svg               оригинальная графика (ровно 2148 байт под QRC)
  empty-feed.xml                пустая Atom-лента вместо новостей Freesm
themes-Aurora-UI/               тема Aurora UI
site/ + scripts/                исходники сайта и сборщик Pages-воркера
docs/                           документация сборки (BUILD.md) + документы апстрима
NOTICE, LICENSE                 атрибуция и GPL-3.0
```

## Сборка

- **Все ОС**: pushes тега → GitHub Actions собирает и публикует релиз автоматически (`release.yml`).
- **Вручную**: см. [docs/BUILD.md](docs/BUILD.md) (патч готового macOS-бинарника или cmake-сборка из исходников).

## Установленные файлы (macOS)

| Что | Путь |
|---|---|
| Приложение | `/Applications/Aurora Launcher.app` |
| Каталог данных | `~/Library/Application Support/AuroraLauncher/` |
| Конфиг | `~/Library/Application Support/AuroraLauncher/auroralauncher.cfg` |
| Закрепить панель снизу | `~/Library/Application Support/AuroraLauncher/use_aurora_panel.command` |

Каталоги `instances`, `libraries`, `assets`, `cache`, `meta` — символические ссылки на данные Freesm Launcher (~24 ГБ не дублируются). **Не запускайте оба лаунчера одновременно.**

## Правовой статус

- Форк на базе GPL-3.0 кода; копирайты upstream сохранены ([NOTICE](NOTICE)), полный исходник — в этом репозитории.
- Логотипы/графика Freesm и Prism не попадают в сборки; иконка и графика Aurora — оригинальные работы.
- Проект не связан с Freesm Team, Prism Launcher, PolyMC, MultiMC, Mojang Studios или Microsoft. Minecraft — товарный знак Mojang Studios.
- Это не юридическая консультация.
