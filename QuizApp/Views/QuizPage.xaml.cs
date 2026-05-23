using QuizApp.ViewModels;

namespace QuizApp.Views;

public partial class QuizPage : ContentPage
{
    private readonly QuizViewModel _viewModel;

    public QuizPage(QuizViewModel viewModel)
    {
        InitializeComponent();
        _viewModel = viewModel;
        BindingContext = _viewModel;
    }

    protected override void OnAppearing()
    {
        base.OnAppearing();
        _viewModel.Initialize();
    }

    protected override bool OnBackButtonPressed()
    {
        _viewModel.ExitQuizCommand.Execute(null);
        return true;
    }
}
