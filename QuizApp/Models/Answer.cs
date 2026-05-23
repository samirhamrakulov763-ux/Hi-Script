using CommunityToolkit.Mvvm.ComponentModel;

namespace QuizApp.Models;

public partial class Answer : ObservableObject
{
    [ObservableProperty]
    private string text = string.Empty;

    [ObservableProperty]
    private bool isCorrect;

    [ObservableProperty]
    private int index;

    [ObservableProperty]
    private bool isSelected;

    [ObservableProperty]
    private bool showAsCorrect;

    [ObservableProperty]
    private bool showAsWrong;
}
