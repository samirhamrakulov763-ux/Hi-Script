using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using QuizApp.Models;
using QuizApp.Services;
using System.Collections.ObjectModel;

namespace QuizApp.ViewModels;

[QueryProperty(nameof(Subject), "Subject")]
[QueryProperty(nameof(Mode), "Mode")]
[QueryProperty(nameof(ContentType), "ContentType")]
public partial class QuizViewModel : ObservableObject
{
    private readonly QuizService _quizService;
    private DateTime _startTime;
    private IDispatcherTimer? _timer;

    [ObservableProperty]
    private Subject subject = new();

    [ObservableProperty]
    private TestMode mode;

    [ObservableProperty]
    private ContentType? contentType;

    [ObservableProperty]
    private ObservableCollection<Question> questions = new();

    [ObservableProperty]
    private int currentQuestionIndex = 0;

    [ObservableProperty]
    private Question? currentQuestion;

    [ObservableProperty]
    private bool hasAnswered = false;

    [ObservableProperty]
    private string timeRemaining = "30:00";

    [ObservableProperty]
    private int timeRemainingSeconds = 1800;

    [ObservableProperty]
    private double progress = 0.0;

    [ObservableProperty]
    private string progressText = "1/10";

    private Dictionary<int, int> _userAnswers = new();

    public QuizViewModel(QuizService quizService)
    {
        _quizService = quizService;
    }

    public void Initialize()
    {
        var randomQuestions = _quizService.GetRandomQuestions(Subject, Subject.QuestionsPerTest, ContentType);
        Questions = new ObservableCollection<Question>(randomQuestions);

        foreach (var question in Questions)
        {
            question.InitializeAnswerIndices();
        }

        CurrentQuestionIndex = 0;
        CurrentQuestion = Questions.FirstOrDefault();
        _startTime = DateTime.Now;
        HasAnswered = false;

        TimeRemainingSeconds = Subject.TimeMinutes * 60;
        UpdateTimeDisplay();
        StartTimer();
        UpdateProgress();
    }

    private void StartTimer()
    {
        _timer?.Stop();
        _timer = Application.Current!.Dispatcher.CreateTimer();
        _timer.Interval = TimeSpan.FromSeconds(1);
        _timer.Tick += (s, e) =>
        {
            TimeRemainingSeconds--;
            UpdateTimeDisplay();

            if (TimeRemainingSeconds <= 0)
            {
                _timer?.Stop();
                _ = FinishQuiz();
            }
        };
        _timer.Start();
    }

    private void UpdateTimeDisplay()
    {
        var minutes = TimeRemainingSeconds / 60;
        var seconds = TimeRemainingSeconds % 60;
        TimeRemaining = $"{minutes:D2}:{seconds:D2}";
    }

    private void UpdateProgress()
    {
        if (Questions.Count > 0)
        {
            Progress = (double)(CurrentQuestionIndex + 1) / Questions.Count;
            ProgressText = $"{CurrentQuestionIndex + 1}/{Questions.Count}";
        }
    }

    private void ClearAnswerStates()
    {
        if (CurrentQuestion == null) return;
        foreach (var answer in CurrentQuestion.Answers)
        {
            answer.IsSelected = false;
            answer.ShowAsCorrect = false;
            answer.ShowAsWrong = false;
        }
    }

    private void RestoreAnswerState()
    {
        if (CurrentQuestion == null) return;

        ClearAnswerStates();

        if (_userAnswers.TryGetValue(CurrentQuestion.Id, out int savedIndex))
        {
            if (savedIndex >= 0 && savedIndex < CurrentQuestion.Answers.Count)
            {
                CurrentQuestion.Answers[savedIndex].IsSelected = true;

                if (Mode == TestMode.InstantFeedback)
                {
                    HasAnswered = true;
                    // Show correct/wrong feedback
                    foreach (var answer in CurrentQuestion.Answers)
                    {
                        if (answer.IsCorrect)
                            answer.ShowAsCorrect = true;
                        else if (answer.Index == savedIndex && !answer.IsCorrect)
                            answer.ShowAsWrong = true;
                    }
                }
            }
        }
        else
        {
            HasAnswered = false;
        }
    }

    [RelayCommand]
    private void SelectAnswer(Answer answer)
    {
        if (CurrentQuestion == null || (Mode == TestMode.InstantFeedback && HasAnswered))
            return;

        var answerIndex = CurrentQuestion.Answers.IndexOf(answer);
        if (answerIndex == -1) return;

        // Clear previous selection
        foreach (var a in CurrentQuestion.Answers)
        {
            a.IsSelected = false;
            a.ShowAsCorrect = false;
            a.ShowAsWrong = false;
        }

        // Set new selection
        answer.IsSelected = true;
        _userAnswers[CurrentQuestion.Id] = answerIndex;

        if (Mode == TestMode.InstantFeedback)
        {
            HasAnswered = true;
            // Show feedback
            foreach (var a in CurrentQuestion.Answers)
            {
                if (a.IsCorrect)
                    a.ShowAsCorrect = true;
                else if (a.Index == answerIndex && !a.IsCorrect)
                    a.ShowAsWrong = true;
            }
        }
    }

    [RelayCommand]
    private async Task NextQuestion()
    {
        if (CurrentQuestionIndex < Questions.Count - 1)
        {
            CurrentQuestionIndex++;
            CurrentQuestion = Questions[CurrentQuestionIndex];
            RestoreAnswerState();
            UpdateProgress();
        }
        else
        {
            await FinishQuiz();
        }
    }

    [RelayCommand]
    private void PreviousQuestion()
    {
        if (CurrentQuestionIndex > 0)
        {
            CurrentQuestionIndex--;
            CurrentQuestion = Questions[CurrentQuestionIndex];
            RestoreAnswerState();
            UpdateProgress();
        }
    }

    [RelayCommand]
    private async Task FinishQuiz()
    {
        _timer?.Stop();

        var result = new TestResult
        {
            SubjectName = Subject.NameRu,
            Mode = Mode,
            TotalQuestions = Questions.Count,
            TimeSpent = DateTime.Now - _startTime,
            CompletedAt = DateTime.Now
        };

        foreach (var question in Questions)
        {
            if (_userAnswers.TryGetValue(question.Id, out int answerIndex))
            {
                var isCorrect = question.Answers[answerIndex].IsCorrect;
                result.UserAnswers.Add(new UserAnswer
                {
                    QuestionId = question.Id,
                    SelectedAnswerIndex = answerIndex,
                    IsCorrect = isCorrect
                });

                if (isCorrect)
                    result.CorrectAnswers++;
                else
                    result.WrongAnswers++;
            }
            else
            {
                result.WrongAnswers++;
            }
        }

        result.Percentage = (double)result.CorrectAnswers / result.TotalQuestions * 100;

        await Shell.Current.GoToAsync("results", new Dictionary<string, object>
        {
            { "Result", result },
            { "Questions", Questions.ToList() }
        });
    }

    [RelayCommand]
    private async Task ExitQuiz()
    {
        var confirm = await Shell.Current.DisplayAlertAsync(
            "Выход из теста",
            "Вы уверены, что хотите выйти? Прогресс не будет сохранен.",
            "Да, выйти",
            "Отмена");

        if (confirm)
        {
            _timer?.Stop();
            await Shell.Current.GoToAsync("../..");
        }
    }
}
