# 📚 Hi-Script — QuizApp (Quiz TATU)

**Учебное приложение для подготовки к экзаменам**  
.NET MAUI 10 · Android · MVVM · Light/Dark theme

---

## 🎯 Что внутри

6 предметов с тестами и режимом изучения. Для **«Структуры данных»** — отдельные режимы **Теория / Практика / Всё вместе** и встроенный PDF-учебник.

| Предмет | Вопросов | Режимы |
|---|---:|---|
| Английский язык | 120 | Practice |
| Физика 2 | 286 | Practice |
| Философия | 344 | Practice |
| Религиоведение | 216 | Practice |
| Исчисление (Calculus) | — | PDF only |
| **Структуры данных** | **384** | **Theory (105) + Practice (279)** |

База данных для «Структур данных» построена из двух источников:
- `1 Структура тесты 2023 Казаx (2) (3).docx` — теоретические вопросы и ответы
- `Структуры_данных_и_алгоритмы.pdf` — учебник, доступен прямо в приложении

Все MCQ-вопросы проверены алгоритмически (BST-операции, обходы графов, насыщенность, степени вершин). Расхождения с исходным голосованием студентов исправлены по математически корректным ответам.

---

## 🧭 Навигация

```
SubjectsPage  →  ContentTypeSelectionPage  →  ModeSelectionPage  →  QuizPage  →  ResultsPage
   (cards)        (Theory / Practice /         (Обучение /          (вопросы)     (итог)
                   Both + PDF link)              Экзамен)
```

Предметы без `hasContentTypes` сразу идут на ModeSelectionPage. Calculus с PDF-only и нулевым набором вопросов открывает PDF напрямую.

---

## ✨ Режимы

- **Обучение** — мгновенная проверка после каждого ответа, без таймера-стресса
- **Экзамен** — таймер на всё, результат в конце, можно менять ответы

Для DSA дополнительно:
- **Теория** — определения, термины, операторы, ключевые слова
- **Практика** — деревья, графы, матрицы, рекурсия, код
- **Всё вместе** — теория + практика вперемешку

---

## 🛠 Стек

- **.NET MAUI 10** (`net10.0-android`)
- **CommunityToolkit.Mvvm 8.3.2** — `[ObservableProperty]`, `[RelayCommand]`, `[QueryProperty]`
- **CommunityToolkit.Maui 12.3.0** — расширения UI
- **System.Text.Json** — десериализация `questions.json`

---

## 📁 Структура проекта

```
QuizApp/
├── Models/
│   ├── Answer.cs                     # ObservableObject + IsSelected/ShowAsCorrect/ShowAsWrong
│   ├── ContentType.cs                # Theory / Practice / Both
│   ├── Question.cs                   # + Category ("theory"|"practice")
│   ├── QuizDatabase.cs
│   ├── Subject.cs                    # + HasContentTypes, PdfFile
│   ├── TestMode.cs                   # InstantFeedback / ExamMode
│   ├── TestResult.cs
│   └── UserAnswer.cs
├── Services/
│   └── QuizService.cs                # LoadDatabaseAsync, GetRandomQuestions(ContentType?), GetCategoryCounts
├── ViewModels/
│   ├── SubjectsViewModel.cs          # маршрутизация по HasContentTypes + PDF
│   ├── ContentTypeSelectionViewModel.cs
│   ├── ModeSelectionViewModel.cs     # принимает ContentType
│   ├── QuizViewModel.cs              # фильтрация по ContentType
│   └── ResultsViewModel.cs
├── Views/
│   ├── SubjectsPage.xaml
│   ├── ContentTypeSelectionPage.xaml # NEW
│   ├── ModeSelectionPage.xaml
│   ├── QuizPage.xaml
│   └── ResultsPage.xaml
├── Resources/Raw/
│   ├── questions.json                # 384 DSA + 120+286+344+216 в других предметах
│   ├── calculus/Calculus.pdf
│   └── dsa/Структуры_данных_и_алгоритмы.pdf
├── AppShell.xaml(.cs)                # routes: content-selection, mode-selection, quiz, results
└── MauiProgram.cs
```

---

## 🚀 Сборка

```bash
# .NET 10 SDK + Android workload
dotnet workload restore
dotnet build -c Debug -p:AndroidSdkDirectory=$ANDROID_HOME -p:JavaSdkDirectory=$JAVA_HOME
```

Требования: JDK 21, Android SDK platform 36, build-tools 35+.

---

## 🧪 Качество базы данных

При построении базы для «Структур данных»:

- 277 MCQ распарсены из `Структура данных.txt` (после фикса парсера на встроенные заголовки)
- 9 спорных вопросов (50/50, 33/66 голоса) разрешены вручную по канонической математике
- 8 математически неверных «100%-проголосованных» ответов исправлены (BST-листья, степени вершин, рёбра, насыщенность графа)
- 1 невозможный DFS-ответ исправлен (ребро 5↔7 отсутствует в матрице)
- 105 теоретических вопросов сгенерированы из docx с дистракторами из той же категории ответов

Итого: **384 вопроса**, каждый с ровно одним правильным ответом.

---

## 👤 Разработчик

**Hamroqulov Samirbek** (Samirbek)
