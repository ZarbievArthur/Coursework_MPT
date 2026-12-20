# Курсовой проект по разработке системе автоматического полива растений

## Содержание
- [Описание репозитория](#описание-репозитория)
  - [Введение](#введение)
  - [Подготовка окружения](#подготовка-окружения)
  - [Версии используемых приложений](#версии-используемых-приложений)
  - [Разбор задания](#разбор-задания)
  - [Разбор директорий и файлов репозитория](#разбор-директорий-и-файлов-репозитория)
    - [Software](#software)
    - [docs](#docs)
    - [Media](#media)
    - [Demo](#demo)
- [Инструкция по работе с репозиторием](#инструкция-по-работе-с-репозиторием)

---

## Описание репозитория

### Введение
В данном репозитории собраны все материалы по разработке **системы автоматического полива растений** на базе микроконтроллера **STM32F429ZIT6**. 

Здесь представлены:
* **Программная реализация** — исходный код прошивки, работающий в автоматическом, ручном и экономичном режимах;
* **Конструкторская документация** — электрические принципиальные и функциональные схемы;
* **Алгоритмы и проектирование** — диаграмма потоков данных (DFD), конечный автомат (FSM) и блок-схемы;
* **Аппаратная отладка** — осциллограммы управляющих и измерительных сигналов;
* **Демонстрация** — фотографии макета и видеообзор работы готового устройства.

### Подготовка окружения
> Информация, представленная в следующих разделах, предполагает, что у вас уже настроено рабочее окружение. Если вы ещё не подготовили инструменты для сборки и прошивки, настоятельно рекомендую сначала ознакомиться с [инструкцией по настройке окружения](./docs/environment_settings.pdf), а также со следующим разделом [Версии используемых приложений](#версии-используемых-приложений) для согласования версий.
## Версии используемых приложений
Подробная пошаговая инструкция по установке и настройке всех утилит приведена в файле [`environment_settings.pdf`](./docs/environment_settings.pdf).

| Инструмент / ПО          | Назначение                                                       | Используемая в проекте версия | Ссылка для скачивания                                                                                                                                         |
| :----------------------- | :--------------------------------------------------------------- | :---------------------------- | :------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| **GNU Arm Embedded GCC** | Компилятор для микроконтроллеров ARM                             | `13.2.1` (Build arm-13.7)     | [GitHub (xPack)](https://github.com/xpack-dev-tools/arm-none-eabi-gcc-xpack/releases/tag/v13.2.1-1.1) / [GNU Toolchains](https://gnutoolchains.com/download/) |
| **GNU Make**             | Утилита автоматической сборки проекта                            | `3.81`                        | [SourceForge (Make for Windows)](https://gnuwin32.sourceforge.net/packages/make.htm)                                                                          |
| **OpenOCD**              | Отладчик и прошивальщик микроконтроллера                         | `0.12.0`                      | [GNU Toolchains (OpenOCD)](https://gnutoolchains.com/arm-eabi/openocd/)                                                                                       |
| **Visual Studio Code**   | Среда разработки (IDE)                                           | 1.151.1                       | [Официальный сайт VS Code](https://code.visualstudio.com/download)                                                                                            |
| **MCUViewer**            | Визуализация переменных и построение графиков в реальном времени | `1.4.0`                       | [GitHub (MCUViewer)](https://github.com/klonyyy/MCUViewer) / [Официальный сайт MCUViewer](https://mcuviewer.com/)                                             |
| **Git**                  | Система контроля версий                                          | 2.55.0                        | [Официальный сайт Git](https://git-scm.com)                                                                                                                   |
Для просмотра установленной версии в терминале `Windows` используйте следующие команды:
```bash
arm-none-eabi-gcc --version
make --version
openocd --version
git --version
code --version
```

> [!NOTE]
> Утилита **MCUViewer** (ранее *STMViewer*) не поддерживает вывод версии через аргументы командной строки. Узнать её текущую версию можно в графическом интерфейсе программы в разделе меню `Help -> About` или через свойства исполняемого файла в PowerShell:
> ```powershell
> (Get-Item "<путь_к_папке>\MCUViewer.exe").VersionInfo.ProductVersion
> ```

Для просмотра установленных версий в терминале `Linux` используйте следующие команды:
```bash
arm-none-eabi-gcc --version
make --version
openocd --version
git --version
code --version
```

> [!NOTE]
> Утилита **MCUViewer** (ранее *STMViewer*) не поддерживает вывод версии через аргументы командной строки. Узнать её текущую версию можно в графическом интерфейсе программы в разделе меню `Help -> About` либо через менеджер пакетов (если установка выполнялась из `.deb`-пакета):
> ```bash
> dpkg -l | grep -i mcuviewer
> ```

Для просмотра установленных версий в терминале `MacOS` используйте следующие команды:
```bash
arm-none-eabi-gcc --version
make --version
openocd --version
git --version
code --version
```

> [!NOTE]
> Утилита **MCUViewer** (ранее *STMViewer*) не поддерживает вывод версии через аргументы командной строки. Узнать её текущую версию можно в графическом интерфейсе программы в разделе меню `MCUViewer -> About MCUViewer` либо через свойства пакета приложения в терминале:
> ```bash
> defaults read /Applications/MCUViewer.app/Contents/Info.plist CFBundleShortVersionString
> ```
***
### Разбор задания
Перед началом проектирования были определены исходные требования и согласованы детали работы системы:

* **Исходное задание на курсовой проект:** ознакомиться с вариантом задания можно [здесь](./docs/Task_Variant_9.png).
* **Техническое задание (ТЗ):** итоговый документ, сформированный после обсуждения и согласования всех требований с заказчиком, доступен [здесь](./docs/Technic_Task_Variant_9.pdf).
### Разбор директорий и файлов репозитория
#### [Software](./Software)
Директория с программной реализацией проекта для микроконтроллера STM32:
* [`Core/Src`](./Software/Core/Src) — исходные файлы программы (основной цикл, логика конечного автомата, обработчики прерываний и периферии, объявление используемых переменных);
* [`Core/Inc`](./Software/Core/Inc) — заголовочные файлы с объявлениями функций, структур данных и настроек режимов работы;
* [`Drivers`](./Software/Drivers) — стандартные библиотеки периферии STM32 (HAL/LL) и CMSIS;
* [`Stm_analyze`](./Software/Stm_analyze) - файл конфигурации для MCU_Viewer с уже настроенным интерфейсом для мониторинга состояния системы.
*  [`.vscode`](./Software/.vscode) — конфигурация среды разработки Visual Studio Code:
	* [`c_cpp_properties.json`](./Software/.vscode/c_cpp_properties.json) — настройки путей заголовочных файлов (`Include`), стандарта языка C/C++ и компилятора ARM GCC для работы IntelliSense;
	* [`launch.json`](./Software/.vscode/launch.json) — конфигурация отладчика (Cortex-Debug / OpenOCD / ST-Link) для прошивки микроконтроллера и пошаговой отладки;
	* [`settings.json`](./Software/.vscode/settings.json) — локальные параметры рабочего пространства VS Code (ассоциации файлов, исключения из поиска, настройки расширений);
	* [`tasks.json`](./Software/.vscode/tasks.json) — сценарии автоматизации задач сборки проекта (`Build`), очистки (`Clean`) и загрузки прошивки в плату (`Flash`).
#### [docs](./docs)
Директория с конструкторской, программной и проектной документацией:

* [`Explanatory_note.pdf`](./docs/Explanatory_note.pdf) — полная пояснительная записка к курсовому проекту;
* [`Task_Variant_9.png`](./docs/Task_Variant_9.png) — исходное задание на курсовой проект (вариант 9);
* [`Technic_task_Variant_9.pdf`](./docs/Technic_task_Variant_9.pdf) — техническое задание (ТЗ), согласованное с заказчиком;
* [`environment_settings.pdf`](./docs/environment_settings.pdf) — подробная инструкция по настройке рабочего окружения и инструментов разработки.

##### [`Block_Schemes`](./docs/Block_Schemes) — блок-схемы алгоритмов программы:
* [`main.png`](./docs/Block_Schemes/main.png) — блок-схема основного цикла программы;
* [`Systick_Handler.png`](./docs/Block_Schemes/Systick_Handler.png) — алгоритм обработчика системного таймера SysTick;
* [`Interrupt_DMA.png`](./docs/Block_Schemes/Interrupt_DMA.png) — алгоритм прерывания по завершению передачи данных через DMA (АЦП);
* [`Interrupt_button_Mode.png`](./docs/Block_Schemes/Interrupt_button_Mode.png) — обработчик прерывания кнопки переключения режимов работы (`AUTO` / `MANUAL` / `ECONOMY`) и управление состоянием системы (`SYSTEM_ON` / `SYSTEM_OFF`);
* [`Interrupt_button_Manual.png`](./docs/Block_Schemes/Interrupt_button_Manual.png) — обработчик прерывания кнопки ручного управления поливом;
* [`Interrupt_button_Settings.png`](./docs/Block_Schemes/Interrupt_button_Settings.png) — обработчик прерывания кнопки входа и навигации в режиме настроек параметров.

##### [`Design_Documentaion`](./docs/Design_Documentaion) — конструкторская и архитектурная документация:
* [`Structure_Scheme.pdf`](./docs/Design_Documentaion/Structure_Scheme.pdf) — электрическая структурная схема (Э1);
* [`Function_Scheme.pdf`](./docs/Design_Documentaion/Function_Scheme.pdf) — электрическая функциональная схема (Э2);
* [`Principal_Scheme.pdf`](./docs/Design_Documentaion/Principal_Scheme.pdf) — электрическая принципиальная схема (Э3);
* [`Data_Flow.png`](./docs/Design_Documentaion/Data_Flow.png) — диаграмма потоков данных (DFD) между программными модулями и периферией;
* [`State_Machine_Scheme.pdf`](./docs/Design_Documentaion/State_Machine_Scheme.pdf) — диаграмма конечного автомата (FSM) состояний и переходов системы.
#### [Media](./Media)
Директория с мультимедийными материалами и результатами отладки:
* **Осциллограммы** — скриншоты значений переменных управления, значений сигнала с потенциометра и датчика влажности почвы. Данную директорию необходимо разобрать поподробнее:
	* [Интерфейс MCU_Viewer](./Media/Interface.png) - пояснения к интерфейсу даны в пояснительной записке ([`Explanatory_note.pdf`](./docs/Explanatory_note.pdf)), начиная со страницы 15. <br><br><img src="./Media/Interface.png" alt="Собранный макет системы" width="600">
	- [View_state_system](./Media/View_state_system) - здесь показаны все возможные значения переменной `Status`
	- [View_settings_state](./Media/View_settings_state) - здесь показаны все возможные значения переменной `Set_Status`
	- [View_current_state_system](./Media/View_current_state_system) - здесь показаны все возможные значения переменной `Mode`
	- [View_changing_parameter](./Media/View_changing_parameter) - здесь показаны все возможные значения переменной `Parameter`
	- [Parameter change ranges](./Media/Parameter change ranges) - здесь показаны допустимые диапазоны изменений потенциометра и каждого параметра (длительности паузы, длительности полива, порога влажности)
	- [`Motor_work`](./Media/Motor_work) — здесь демонстрируется корректный режим работы мотора в экономичном режиме:<br><br> Если значение влажности ниже порога:<br> <img src="./Media/Motor_work/Current_Humidity_and_Current_Humidity_Threshold.png" alt="Влажность ниже порога" width="600"><br> то двигатель включается:<br> <img src="./Media/Motor_work/Motor_On.png" alt="Двигатель включен" width="600"><br><br> Если же значение влажности выше порога:<br> <img src="./Media/Motor_work/Detect_humidity.png" alt="Влажность выше порога" width="600"><br> то двигатель выключается:<br> <img src="./Media/Motor_work/Motor_Off.png" alt="Двигатель выключен" width="600">
	- [Experience_1](./Meedia/Experience_1) и [Experience_2](./Media/Experience_2) - здесь показана корректная работа двигателя при установленных настройках в экономичном режиме. В файле `Settings.png` показаны текущие настройки длительности полива и длительности паузы. В файлах `Time_Of_Pause.png` и `Time_Of_Work.png` показано время паузы и полива соответственно.
	* [Фото](./Media/Made_scheme.jpg) — фотография собранного макета.
<img src="./Media/Made_scheme.jpg" alt="Собранный макет системы" width="600">
#### [Demo](./Demo)
* [Видео](./Demo/Review.mp4) — видеодемонстрация работы системы.
---
## Инструкция по работе с репозиторием