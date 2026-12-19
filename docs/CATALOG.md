# Публикация в Flipper Apps Catalog

Правила: https://github.com/flipperdevices/flipper-application-catalog/blob/main/documentation/Contributing.md

## Что уже готово

- `application.fam`: appid `atomic_oracle`, категория `GPIO`, версия `1.2`, описание.
- Иконка 10x10, 1 бит: `atomic_oracle.png`.
- Описание для магазина: `docs/README.md`, changelog: `docs/changelog.md`.
- Открытая лицензия: MIT.
- Сборка через uFBT на SDK release без предупреждений.
- Шаблон манифеста: `catalog/manifest.yml`.

## Что нужно сделать

1. Проверить приложение на реальном Flipper с модулем.
2. Снять скриншоты в qFlipper (не менять размер и формат), положить в `screenshots/` под именами из манифеста, закоммитить и запушить.
3. Сделать форк `flipperdevices/flipper-application-catalog`, ветку `<username>/atomic_oracle_1.2`.
4. Скопировать `catalog/manifest.yml` в `applications/GPIO/atomic_oracle/manifest.yml`, вписать ссылку на репозиторий и полный SHA последнего коммита.
5. Проверить бандлером в корне форка:

       python3 -m venv venv && source venv/bin/activate
       pip install -r tools/requirements.txt
       export UFBT_HOME="$PWD/venv/ufbt" && ufbt update
       python3 tools/bundle.py --nolint applications/GPIO/atomic_oracle/manifest.yml bundle.zip

6. Открыть PR по шаблону. Модерация обычно 1–2 рабочих дня.

Каждое обновление требует новой, большей версии в `fap_version`.

## Риски

- Не использовать в названии, тексте и графике товарные знаки Fallout / Pip-Boy / Vault-Tec и персонажей. Приложение сделано в «ретро-атомной» стилистике без них.
- В каталоге уже есть Geiger Counter и Atomic Dice Roller от nmrr; прямых запретов на похожие приложения в правилах нет, но в описании стоит подчеркнуть, что это объединение радиометра и оракула.
