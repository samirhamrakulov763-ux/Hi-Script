using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using QuizApp.Models;

namespace QuizApp.ViewModels;

[QueryProperty(nameof(Result), "Result")]
[QueryProperty(nameof(Questions), "Questions")]
public partial class ResultsViewModel : ObservableObject
{
    [ObservableProperty]
    private TestResult result = new();

    [ObservableProperty]
    private List<Question> questions = new();

    public string ResultEmoji => Result.Percentage >= 80 ? "🎉" : Result.Percentage >= 60 ? "👍" : "📚";

    public string ResultMessage => Result.Percentage >= 80
        ? "Отлично! Вы отлично знаете материал!"
        : Result.Percentage >= 60
            ? "Хорошо! Продолжайте в том же духе!"
            : "Нужно больше практики. Попробуйте еще раз!";

    public string ResultColor => Result.Percentage >= 80 ? "#4ADE80" : Result.Percentage >= 60 ? "#FBBF24" : "#F87171";

    [RelayCommand]
    private async Task BackToHome()
    {
        await Shell.Current.GoToAsync("//subjects");
    }

    [RelayCommand]
    private async Task RetakeTest()
    {
        await Shell.Current.GoToAsync("//subjects");
    }
}
