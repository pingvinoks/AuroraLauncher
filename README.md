# Aurora Launcher

**Aurora Launcher** — неофициальный форк [Freesm Launcher 2.3.2](https://github.com/FreesmTeam/FreesmLauncher) с темой **Aurora UI**, нижней панелью инстансов и отключёнными новостями сторонних проектов. Распространяется по [GPL-3.0](LICENSE).

Сайт: **https://aurora-launcher.pages.dev/**
Репозиторий: **https://github.com/pingvinoks/AuroraLauncher**

## Возможности

- **Тема Aurora UI** — тёмная палитра (`#0A0F1F`–`#2E3A60`), акцент `#7C6CF2`, циан `#5AD9EA`, мягкие многоступенчатые состояния hover/pressed/focus для кнопок, меню, вкладок, списков, скроллов и прогресс-баров.
- **Панель инстансов внизу** — `QInternal::BottomDock = 3`, панель перетаскиваемая (`ToolbarsLocked=false`).
- **Горизонтальные компактные кнопки** — принудительная вертикальная ориентация заменена на горизонтальную; иконка инстанса 64×32 вместо 160×80, остаётся видимой.
- **Новости отключены** — RSS-лента Freesm не загружается (URL указывает на закрытый локальный порт), кэш ленты пустой, панель новостей скрыта темой.
- **Вход через Ely.by работает** — OAuth-клиент `freesmlauncher` сохранён (device code вход и фоновое обновление токенов), скины Ely подгружаются.
- **Оригинальная идентичность** — своё имя, бандл-ID `org.auroralauncher.AuroraLauncher`, исполняемый файл `auroralauncher`, отдельный каталог данных и оригинальная иконка/графика (логотипы upstream не используются).
- **Sparkle-обновления отключены**, чтобы автообновление не затирало форк.

## Что где лежит

| Что | Путь |
|---|---|
| Приложение | `/Applications/Aurora Launcher.app` |
| Исполняемый файл | `Contents/MacOS/auroralauncher` |
| Каталог данных | `~/Library/Application Support/AuroraLauncher/` |
| Конфиг | `~/Library/Application Support/AuroraLauncher/auroralauncher.cfg` |
| Тема | `~/Library/Application Support/AuroraLauncher/themes/Aurora UI/` |
| Закрепить панель снизу | `~/Library/Application Support/AuroraLauncher/use_aurora_panel.command` |
| Исходный бэкап оригинала | `~/Applications/FreesmLauncher-Original-Backup.app` |

Тяжёлые каталоги (`instances`, `libraries`, `assets`, `cache`, `meta` и др.) — символические ссылки на `~/Library/Application Support/FreesmLauncher/`, поэтому ~24 ГБ инстансов не дублируются. **Не запускайте оба лаунчера одновременно** — они делят эти данные.

## Структура репозитория

```
src/                  полный модифицированный исходный код (GPL-3.0)
patches/
  binary-patch.py     патчи бинарного файла Freesm Launcher 2.3.2 (macOS, fat x86_64+arm64)
  aurora-logo.svg     оригинальная графика логотипа Aurora (ровно 2148 байт под QRC)
  empty-feed.xml      пустая Atom-лента вместо новостей Freesm
  AuroraLauncher.icns оригинальная иконка приложения
themes-Aurora-UI/     тема Aurora UI (theme.json, themeStyle.css, ресурсы)
site/                 исходники сайта (публикуется на Cloudflare Pages)
docs/BUILD.md         как собрать и как применять патчи
NOTICE                атрибуция и правовой статус
LICENSE               GPL-3.0
```

## Сборка

См. [docs/BUILD.md](docs/BUILD.md). Кратко: исходный код собирается стандартным cmake-пайплайном Freesm Launcher с параметрами `-DLauncher_APP_BINARY_NAME=auroralauncher ...`, либо к готовому бинарнику 2.3.2 применяется `patches/binary-patch.py`.

## Правовой статус

- Форк основан на GPL-3.0 коде; все права правообладателей upstream сохранены ([NOTICE](NOTICE)).
- Полный соответствующий исходный код — в `src/`.
- Логотипы и графика Freesm/Prism не используются в брендировке; иконка и заставка Aurora — оригинальные работы.
- Проект не связан с Freesm Team, Prism Launcher, PolyMC, MultiMC, Mojang Studios или Microsoft. Minecraft — товарный знак Mojang Studios.
- Это не юридическая консультация.
