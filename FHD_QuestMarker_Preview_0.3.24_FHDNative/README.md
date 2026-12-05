# FHD_QuestMarker_Preview (v0.3.24 Universal)

Мод серии **FHD_MODS** для **Space Rangers HD: A War Apart (Build 2.1.2500)**.

## Описание
Предпросмотр квестового маршрута и времени полёта на карте галактики (единый `FHDQuestRouteOverlay` в `Panel[1]` `Size=1200,955`, `Priority=15`, `SyncLayout` под нижней рамкой на стандартной карте и AModGalaxyLite, двурежимная метка).

## Состав исходников
- `ModuleInfo.txt` — метаданные мода (`CP1251 + CRLF`).
- `CFG/Main.txt`, `CFG/Rus/Lang.txt`, `CFG/CacheData.txt` — читаемые исходники BlockPar.
- Нативные исходники: `Native/build.sh`, `Native/elf_to_coff.py`, `Native/qm_resolver.h`, `Native/quest_marker.c`, `Native/quest_marker.def`, `Native/quest_route.h`, `Native/route_geometry.h`, `Native/route_guards.h`, `Native/route_planner.h`, `Native/route_text.h`, `Native/test_native.c`, `Native/test_native.sh`, `Native/test_native_emulate.py`, `Native/test_route.c`, `Native/test_route_click_targets.py`
- `build.py` — скрипт сборки BlockPar `.dat` в одну команду.
- `.github/workflows/build.yml` — CI-проверка сборки на GitHub Actions.

## Нативные зависимости / WinAPI
Нативный модуль `FHDQuestMarker.dll` (исходники C/H/DEF в `Native/`, сборка `bash Native/build.sh`).

## Сборка в одну команду
```bash
python3 build.py
```
Скомпилированные `.dat` и бинарные ассеты не хранятся в ветке исходного кода и публикуются отдельно в **GitHub Releases**.
