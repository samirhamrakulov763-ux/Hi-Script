using QuizApp.Views;

namespace QuizApp;

public partial class AppShell : Shell
{
    public AppShell()
    {
        InitializeComponent();

        Routing.RegisterRoute("content-selection", typeof(ContentTypeSelectionPage));
        Routing.RegisterRoute("mode-selection", typeof(ModeSelectionPage));
        Routing.RegisterRoute("quiz", typeof(QuizPage));
        Routing.RegisterRoute("results", typeof(ResultsPage));
    }
}
