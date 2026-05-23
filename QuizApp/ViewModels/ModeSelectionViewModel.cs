using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using QuizApp.Models;

namespace QuizApp.ViewModels;

[QueryProperty(nameof(Subject), "Subject")]
[QueryProperty(nameof(ContentType), "ContentType")]
public partial class ModeSelectionViewModel : ObservableObject
{
    [ObservableProperty]
    private Subject subject = new();

    [ObservableProperty]
    private ContentType? contentType;

    [RelayCommand]
    private async Task Back()
    {
        await Shell.Current.GoToAsync("..");
    }

    [RelayCommand]
    private async Task SelectMode(string modeStr)
    {
        if (!int.TryParse(modeStr, out int mode))
            return;

        var testMode = mode == 1 ? TestMode.InstantFeedback : TestMode.ExamMode;

        var parameters = new Dictionary<string, object>
        {
            { "Subject", Subject },
            { "Mode", testMode }
        };

        if (ContentType.HasValue)
            parameters["ContentType"] = ContentType.Value;

        await Shell.Current.GoToAsync("quiz", parameters);
    }
}
