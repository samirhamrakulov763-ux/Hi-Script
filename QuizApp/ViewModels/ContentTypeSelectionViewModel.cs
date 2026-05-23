using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using QuizApp.Models;
using QuizApp.Services;

namespace QuizApp.ViewModels;

[QueryProperty(nameof(Subject), "Subject")]
public partial class ContentTypeSelectionViewModel : ObservableObject
{
    private readonly QuizService _quizService;

    [ObservableProperty]
    private Subject subject = new();

    [ObservableProperty]
    private int theoryCount;

    [ObservableProperty]
    private int practiceCount;

    [ObservableProperty]
    private int totalCount;

    [ObservableProperty]
    private bool hasPdf;

    public ContentTypeSelectionViewModel(QuizService quizService)
    {
        _quizService = quizService;
    }

    partial void OnSubjectChanged(Subject value)
    {
        if (value == null) return;
        var (theory, practice, total) = _quizService.GetCategoryCounts(value);
        TheoryCount = theory;
        PracticeCount = practice;
        TotalCount = total;
        HasPdf = !string.IsNullOrEmpty(value.PdfFile);
    }

    [RelayCommand]
    private async Task Back()
    {
        await Shell.Current.GoToAsync("..");
    }

    [RelayCommand]
    private async Task SelectContent(string typeStr)
    {
        if (!int.TryParse(typeStr, out int type))
            return;
        var ct = (ContentType)type;

        await Shell.Current.GoToAsync("mode-selection", new Dictionary<string, object>
        {
            { "Subject", Subject },
            { "ContentType", ct }
        });
    }

    [RelayCommand]
    private async Task OpenPdf()
    {
        if (Subject == null || string.IsNullOrEmpty(Subject.PdfFile))
            return;

        try
        {
            var fileName = Path.GetFileName(Subject.PdfFile);
            var cachePath = Path.Combine(FileSystem.CacheDirectory, fileName);

            if (!File.Exists(cachePath))
            {
                using var src = await FileSystem.OpenAppPackageFileAsync(Subject.PdfFile);
                using var dst = File.Create(cachePath);
                await src.CopyToAsync(dst);
            }

            await Launcher.OpenAsync(new OpenFileRequest
            {
                File = new ReadOnlyFile(cachePath),
                Title = Subject.NameRu
            });
        }
        catch (Exception ex)
        {
            await Shell.Current.DisplayAlertAsync("Ошибка",
                $"Не удалось открыть PDF: {ex.Message}", "OK");
        }
    }
}
