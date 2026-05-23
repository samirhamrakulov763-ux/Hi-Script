using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using QuizApp.Models;
using QuizApp.Services;
using System.Collections.ObjectModel;

namespace QuizApp.ViewModels;

public partial class SubjectsViewModel : ObservableObject
{
    private readonly QuizService _quizService;

    [ObservableProperty]
    private ObservableCollection<Subject> subjects = new();

    [ObservableProperty]
    private bool isLoading = true;

    public SubjectsViewModel(QuizService quizService)
    {
        _quizService = quizService;
    }

    public async Task InitializeAsync()
    {
        IsLoading = true;
        try
        {
            var database = await _quizService.LoadDatabaseAsync();
            Subjects = new ObservableCollection<Subject>(database.Subjects);
        }
        catch (Exception ex)
        {
            await Shell.Current.DisplayAlertAsync("Ошибка", $"Не удалось загрузить данные: {ex.Message}", "OK");
        }
        finally
        {
            IsLoading = false;
        }
    }

    [RelayCommand]
    private async Task SelectSubject(Subject subject)
    {
        if (subject == null) return;

        // PDF-only subjects with no questions: open the PDF directly
        if (!string.IsNullOrEmpty(subject.PdfFile) && subject.Questions.Count == 0)
        {
            await OpenPdfAsync(subject.PdfFile, subject.NameRu);
            return;
        }

        // Subjects with both theory and practice: let the user pick first
        if (subject.HasContentTypes)
        {
            await Shell.Current.GoToAsync("content-selection", new Dictionary<string, object>
            {
                { "Subject", subject }
            });
            return;
        }

        // Default flow: straight to mode selection
        await Shell.Current.GoToAsync("mode-selection", new Dictionary<string, object>
        {
            { "Subject", subject }
        });
    }

    [RelayCommand]
    private async Task OpenSubjectPdf(Subject subject)
    {
        if (subject == null || string.IsNullOrEmpty(subject.PdfFile))
            return;
        await OpenPdfAsync(subject.PdfFile, subject.NameRu);
    }

    private static async Task OpenPdfAsync(string pdfAssetPath, string title)
    {
        try
        {
            // Copy PDF from app package to a cache file so system viewer can open it
            var fileName = Path.GetFileName(pdfAssetPath);
            var cachePath = Path.Combine(FileSystem.CacheDirectory, fileName);

            if (!File.Exists(cachePath))
            {
                using var src = await FileSystem.OpenAppPackageFileAsync(pdfAssetPath);
                using var dst = File.Create(cachePath);
                await src.CopyToAsync(dst);
            }

            await Launcher.OpenAsync(new OpenFileRequest
            {
                File = new ReadOnlyFile(cachePath),
                Title = title
            });
        }
        catch (Exception ex)
        {
            await Shell.Current.DisplayAlertAsync("Ошибка",
                $"Не удалось открыть PDF: {ex.Message}", "OK");
        }
    }
}
