using CommunityToolkit.Maui;
using Microsoft.Extensions.Logging;
using QuizApp.Services;
using QuizApp.ViewModels;
using QuizApp.Views;

namespace QuizApp;

public static class MauiProgram
{
	public static MauiApp CreateMauiApp()
	{
		var builder = MauiApp.CreateBuilder();
		builder
			.UseMauiApp<App>()
			.UseMauiCommunityToolkit()
			.ConfigureFonts(fonts =>
			{
				fonts.AddFont("OpenSans-Regular.ttf", "OpenSansRegular");
				fonts.AddFont("OpenSans-Semibold.ttf", "OpenSansSemibold");
			});

#if DEBUG
		builder.Logging.AddDebug();
#endif

		// Services
		builder.Services.AddSingleton<QuizService>();

		// ViewModels
		builder.Services.AddSingleton<SubjectsViewModel>();
		builder.Services.AddTransient<ContentTypeSelectionViewModel>();
		builder.Services.AddTransient<ModeSelectionViewModel>();
		builder.Services.AddTransient<QuizViewModel>();
		builder.Services.AddTransient<ResultsViewModel>();

		// Views
		builder.Services.AddSingleton<SubjectsPage>();
		builder.Services.AddTransient<ContentTypeSelectionPage>();
		builder.Services.AddTransient<ModeSelectionPage>();
		builder.Services.AddTransient<QuizPage>();
		builder.Services.AddTransient<ResultsPage>();

		return builder.Build();
	}
}
