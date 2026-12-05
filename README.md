# Sota Connect 1.8.11 на s6

Служба s6 для графического VPN-клиента Sota Connect 1.8.11+1892 на Artix Linux x86_64. При загрузке запускается демон kittend. Туннель включается кнопкой в приложении.

## Сборка и установка

Установите клиент версии 1.8.11+1892 из пакета производителя. Для сборки нужны base-devel и libseccomp. Работайте в каталоге этого репозитория под обычным пользователем с sudo.

```sh
pacman -Q sotavpn
makepkg -si
```

Для работы нужен /dev/net/tun. Если устройство отсутствует, проверьте модуль tun. Подготовьте группу доступа:

```sh
getent group sota-connect || sudo groupadd --system sota-connect
sudo usermod -aG sota-connect "$(id -un)"
```

Полностью выйдите из пользовательской сессии и войдите снова. После входа команда id -nG должна вывести среди групп sota-connect.

**Artix с s6-frontend.** После установки пакета выполните:

```sh
sudo s6 set enable sota-connect
sudo s6 set commit
sudo s6 live install
sudo s6 live start sota-connect
sudo s6 set status sota-connect
```

Ожидаемое состояние автозагрузки: active. Для отключения остановите службу командой sudo s6 live stop sota-connect, затем выполните sudo s6 set disable sota-connect, sudo s6 set commit и sudo s6 live install.

**Artix со старым s6-rc.** Если команды s6 set нет, а в системе существуют s6-db-reload и /etc/s6/adminsv/default/contents.d, используйте вместо предыдущего блока:

```sh
sudo touch /etc/s6/adminsv/default/contents.d/sota-connect
sudo s6-db-reload
sudo s6-rc -u change sota-connect
```

Чтобы отключить автозагрузку в этой схеме, выполните sudo s6-rc -d change sota-connect, удалите только созданный маркер командой sudo rm /etc/s6/adminsv/default/contents.d/sota-connect и повторите sudo s6-db-reload.

## Первая проверка

```sh
stat -c '%a %U:%G %n' /run/sota-connect /var/lib/sota-connect /run/sota-connect/kittend.sock
test -S /run/sota-connect/kittend.sock && test -w /run/sota-connect/kittend.sock && echo 'Сокет доступен'
sotavpn
```

Ожидаются 750 для /run/sota-connect, 710 для /var/lib/sota-connect и 660 для сокета, владелец root:sota-connect. Если при первом запуске клиенту нужны повышенные права, один раз запустите `sudo sotavpn`. Это особенность первого запуска клиента, а не требование s6. При последующих запусках открывайте GUI обычной командой `sotavpn`, без `sudo`.

Введите ключ, выберите сервер и нажмите кнопку подключения. Проверьте, открывается ли сайт по имени через VPN. Отключите туннель и проверьте сеть ещё раз. После следующей загрузки проверьте наличие сокета до открытия приложения.

При загрузке s6 запускает kittend. Само VPN-соединение включает пользователь в GUI. Согласно скрипту производителя, после перезапуска демона уже установленный туннель нужно подключить заново. Чтобы открывать окно при входе в i3, можно добавить в ~/.config/i3/config строку `exec --no-startup-id /usr/bin/sotavpn`.

Если сокет есть, но GUI не соединяется, сначала сверьте группы текущей сессии и права выше. Если сокета нет, проверьте статус процесса и вывод службы в журнале вашего s6. Сообщения run и kittend наследуют stderr/stdout супервизора. После обновления клиента сравните команду, права и ограничения с новым файлом /usr/lib/systemd/system/sota-connect.service.

## Другие конфигурации s6

На другом дистрибутиве нужны совместимый клиент x86_64 с kittend в /usr/libexec/sota-connect, группа sota-connect, GNU install, util-linux setpriv и bubblewrap. Установите клиент и добавьте пользователя в группу, как описано выше. Фильтр для целевой архитектуры можно собрать и установить из исходников:

```sh
cc -O2 filter.c -lseccomp -o make-filter
./make-filter > filter.bpf && sudo install -Dm644 filter.bpf /usr/share/sota-connect-s6/filter.bpf
```

Для s6-rc установите type (0644), run и finish (0755) в подкаталог sota-connect дерева определений вашего дистрибутива, добавьте службу в загрузочный bundle и пересоберите базу штатным способом.

Для чистого s6 без s6-rc установите run и finish в постоянный каталог /etc/s6/services/sota-connect (владелец root, скрипты 0755). Добавьте ссылку на него в каталог, который системный s6-svscan сканирует при каждой загрузке. Если этот каталог создаётся в /run, добавьте создание ссылки в штатный загрузочный скрипт. Для немедленного запуска попросите s6-svscan перечитать каталог командой s6-svscanctl -a с путём к нему. Для проверки используйте s6-svstat с путём к службе в этом каталоге.

## Состав и границы проверки

Дополнение содержит исходное определение службы, PKGBUILD и исходник фильтра. Bubblewrap задаёт доступ к каталогам и TUN, сохраняет сетевое пространство имён и видимость процессов хоста. Setpriv задаёт группу и no_new_privs. Фильтр libseccomp ограничивает создание сокетов и два системных вызова для файловых дескрипторов по handle. При ошибке finish добавляет паузу перед следующим запуском. Сборка дополнения выполняется командой makepkg из этой папки.

Проверены упаковка, контрольные суммы, синтаксис скриптов и загрузка фильтра в отдельный тестовый процесс. Работа клиента и VPN-подключение подтверждены на Artix Linux с s6. Другие конфигурации s6 отдельно не проверялись.

Документация: https://skarnet.org/software/s6-frontend/overview.html
Инструкция клиента: https://sotavpn.com/ru/instructions/linux

## Лицензия

Код интеграции s6 и документация распространяются под GNU GPL версии 3 (GPL-3.0-only). Полный текст приведён в [LICENSE](LICENSE). Клиент Sota Connect и демон kittend поставляются производителем отдельно на его условиях.
