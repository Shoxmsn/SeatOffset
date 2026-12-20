# SeatOffset

Языки: [English](../README.md) | [Português](README.pt-BR.md) | **Русский** | [Bahasa Indonesia](README.id.md)

Смещает положение водителя в каждой машине (по модели) без правки .dff. Настраивается прямо в игре через панель на экране (X / Y / Z и размер шага). В `.ini` записываются только настроенные вами машины.

## Требования

- GTA San Andreas для Android **64-bit** (v2.10)
- AML (Android Mod Loader) / ZyZ ModLoader
- SAUtils (optional: adds the on/off item to the settings menu / opcional / опционально / opsional)

## Установка

1. Скачайте `libSeatOffset64.so` на странице **Releases** (или из артефакта Actions).
2. Скопируйте файл в папку `mods` игры (например, `Android_unprotected/data/com.rockstargames.gtasa/mods/`).
3. Запустите игру. Файл настроек создаётся автоматически при первом запуске.

## Настройка

`<AML config>/seatOffset/seatOffset.ini`

В игре: сядьте в машину водителем, нажмите **SEAT** и используйте `-` / `+` для X, Y, Z. Шаг (1, 0.5, 0.2, 0.1, 0.05, 0.01) меняется кнопками `<` `>`. X: + вправо / - влево, Y: + вперёд / - назад, Z: + вверх / - вниз. Дробные значения — через точку или запятую. В меню настроек: **Seat Offset - Edit button** (ON/OFF). Формат строки в ini: `ID=X Y Z # имя`, например `596=0.1 0 0 # Police LS`.

## Сборка

ПК не нужен. Загрузите репозиторий на GitHub и запустите workflow **Build** (вкладка Actions). Чтобы выпустить релиз, создайте тег, например `v1.0`: файл `.so` автоматически прикрепится к релизу. Локально: `ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk`.

## Авторы

Заголовки AML (`mod/`): RusJJ. Интерфейс SAUtils (`include/isautils.h`): RusJJ. Сторонние файлы сохраняют свои лицензии.

## Лицензия

MIT: любой может использовать, изменять и распространять этот код. См. [LICENSE](../LICENSE).
