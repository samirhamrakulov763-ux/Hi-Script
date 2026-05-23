using QuizApp.ViewModels;

namespace QuizApp.Views;

public partial class ModeSelectionPage : ContentPage
{
    private readonly ModeSelectionViewModel _viewModel;

    public ModeSelectionPage(ModeSelectionViewModel viewModel)
    {
        InitializeComponent();
        _viewModel = viewModel;
        BindingContext = _viewModel;
    }
}
