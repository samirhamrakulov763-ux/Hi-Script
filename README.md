# 🎮 Programming Learning Hub

**5 мини-игр для изучения программирования на C++/CLI с Windows Forms**

Dark Mode дизайн (#2D2D30 фон, #F1F1F1 текст, #007ACC акцент) • GDI+ графика • Управляемый C++

---

## 📋 Содержание

- [Мини-игры](#-мини-игры)
- [Скриншоты](#-архитектура)
- [Требования](#-требования)
- [Сборка в Visual Studio](#-сборка-в-visual-studio)
- [Структура проекта](#-структура-проекта)

---

## 🎯 Мини-игры

### 1. 🤖 Robot Interpreter (Логика и Парсинг)
Программируйте робота на сетке 10×10 текстовыми командами:
- `FORWARD` — движение вперёд
- `LEFT` / `RIGHT` — поворот
- `LOOP n { ... }` — цикл с вложенными командами

**Особенности:** Рекурсивный парсер команд, пошаговая анимация по таймеру, визуальный след робота.

### 2. 🧬 Genetic Dots (Алгоритмы и ИИ)
50 точек эволюционируют, обходя препятствия к цели:
- Геном из 200 векторов ускорения
- Отбор методом рулетки
- Скрещивание (crossover) двух лучших
- Мутация (2%)

**Особенности:** Двойная буферизация, визуализация ~60 FPS, счётчик поколений.

### 3. 💻 Binary Master (Битовые операции)
Переводите случайные числа (0–255) в двоичную систему на скорость:
- 8 интерактивных переключателей битов
- Таймер обратного отсчёта (ProgressBar)
- Система очков (быстрее = больше)

### 4. 🧊 Conway's Game of Life (Массивы и Оптимизация)
Клеточный автомат на сетке 50×50:
- Классические правила Конвея
- Кликните по ячейкам для «оживления»
- Кнопки Start/Stop/Clear/Random
- Ползунок скорости (20–400 мс)

### 5. ⚔️ Terminal RPG (Структуры данных)
Текстовая RPG с имитацией терминала:
- Система комнат (7 локаций), враги, предметы
- Инвентарь, экипировка, зелья
- Боевая система с XP и уровнями
- Команды: `go`, `look`, `take`, `use`, `equip`, `attack`

---

## 🏗 Архитектура

```
┌──────────────────────────────────┐
│         MainForm (навигация)     │
├──────────────────────────────────┤
│  ┌─────────┐  ┌──────────────┐  │
│  │ Logic.h │  │   Form.h     │  │
│  │ (логика)│──│ (интерфейс)  │  │
│  └─────────┘  └──────────────┘  │
│       × 5 модулей                │
└──────────────────────────────────┘
```

Каждый модуль разделён на:
- **Logic.h** — чистая логика (классы, алгоритмы)
- **Form.h** — интерфейс и обработчики событий

---

## 📦 Требования

| Компонент | Версия |
|-----------|--------|
| Visual Studio | 2022 (v17+) |
| Рабочая нагрузка | «Разработка классических приложений на C++» |
| Компонент | «Поддержка C++/CLI» |
| .NET Framework | 4.8 |
| Windows SDK | 10.0+ |
| Platform Toolset | v143 |

---

## 🔨 Сборка в Visual Studio

### Способ 1: Открытие готового решения

1. **Клонируйте репозиторий:**
   ```bash
   git clone https://github.com/samirhamrakulov763-ux/Hi-Script.git
   ```

2. **Откройте** файл `ProgrammingLearningHub.sln` в Visual Studio 2022.

3. **Убедитесь**, что установлены необходимые компоненты:
   - Откройте **Tools → Get Tools and Features...**
   - Установите рабочую нагрузку **«Desktop development with C++»**
   - В разделе **Individual components** найдите и установите **«C++/CLI support for v143 build tools»**

4. **Выберите конфигурацию:** `Release | x64` (или `Debug | x64`).

5. **Соберите проект:** `Ctrl+Shift+B` или **Build → Build Solution**.

6. **Запустите:** `F5` или **Debug → Start Debugging**.

### Способ 2: Создание нового проекта вручную

Если вы хотите создать проект с нуля:

1. **File → New → Project** → выберите **CLR Empty Project (.NET Framework)**.

2. Задайте имя `ProgrammingLearningHub`, нажмите **Create**.

3. **Настройка проекта:**
   - Правый клик по проекту → **Properties**
   - **Linker → System → SubSystem:** `Windows (/SUBSYSTEM:WINDOWS)`
   - **Linker → Advanced → Entry Point:** `main`
   - **C/C++ → General → Common Language Runtime Support:** `/clr`

4. **Добавьте ссылки .NET:**
   - Правый клик по проекту → **Add → Reference**
   - Отметьте: `System`, `System.Drawing`, `System.Windows.Forms`

5. **Добавьте файлы:**
   - Правый клик по проекту → **Add → Existing Item...**
   - Добавьте все файлы из папки `src/`

6. **Соберите и запустите** (`Ctrl+Shift+B`, затем `F5`).

### Способ 3: Сборка из командной строки

```bash
# Откройте Developer Command Prompt for VS 2022
# Перейдите в папку проекта
cd path\to\Hi-Script

# Сборка
msbuild ProgrammingLearningHub.vcxproj /p:Configuration=Release /p:Platform=x64

# Запуск
.\x64\Release\ProgrammingLearningHub.exe
```

---

## 📁 Структура проекта

```
Hi-Script/
├── ProgrammingLearningHub.sln      # Файл решения Visual Studio
├── ProgrammingLearningHub.vcxproj  # Файл проекта
├── README.md                        # Этот файл
│
└── src/
    ├── Main.cpp                     # Точка входа [STAThread]
    ├── MainForm.h                   # Главное окно с навигацией
    ├── Theme.h                      # Константы тёмной темы
    │
    ├── RobotInterpreter/
    │   ├── RobotLogic.h             # Robot, Command, CommandParser
    │   └── RobotForm.h              # UI робота с редактором и сеткой
    │
    ├── GeneticDots/
    │   ├── GeneticLogic.h           # Dot, Population, Obstacle
    │   └── GeneticForm.h            # UI симуляции генетического алгоритма
    │
    ├── BinaryMaster/
    │   ├── BinaryLogic.h            # BinaryGame (генерация, проверка)
    │   └── BinaryForm.h             # UI с переключателями битов
    │
    ├── ConwaysLife/
    │   ├── LifeLogic.h              # LifeEngine (правила, подсчёт)
    │   └── LifeForm.h               # UI с интерактивной сеткой
    │
    └── TerminalRPG/
        ├── RPGLogic.h               # Character, Item, Room, RPGEngine
        └── RPGForm.h                # Терминальный UI
```

---

## 🎨 Дизайн

Приложение использует единую тёмную тему, определённую в `Theme.h`:

| Элемент | Цвет | HEX |
|---------|-------|-----|
| Фон | ![#2D2D30](https://via.placeholder.com/15/2D2D30/2D2D30.png) | `#2D2D30` |
| Панели | ![#252526](https://via.placeholder.com/15/252526/252526.png) | `#252526` |
| Текст | ![#F1F1F1](https://via.placeholder.com/15/F1F1F1/F1F1F1.png) | `#F1F1F1` |
| Акцент | ![#007ACC](https://via.placeholder.com/15/007ACC/007ACC.png) | `#007ACC` |
| Границы | ![#3F3F46](https://via.placeholder.com/15/3F3F46/3F3F46.png) | `#3F3F46` |

---

## 📝 Лицензия

Этот проект создан в учебных целях.
