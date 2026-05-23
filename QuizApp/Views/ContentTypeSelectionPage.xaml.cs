using QuizApp.ViewModels;

namespace QuizApp.Views;

public partial class ContentTypeSelectionPage : ContentPage
{
    private readonly ContentTypeSelectionViewModel _viewModel;

    public ContentTypeSelectionPage(ContentTypeSelectionViewModel viewModel)
    {
        InitializeComponent();
        _viewModel = viewModel;
        BindingContext = _viewModel;
    }
}
