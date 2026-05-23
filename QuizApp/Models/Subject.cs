namespace QuizApp.Models;

public class Subject
{
    public string Id { get; set; } = string.Empty;
    public string Name { get; set; } = string.Empty;
    public string NameRu { get; set; } = string.Empty;
    public string Icon { get; set; } = string.Empty;
    public string Color { get; set; } = string.Empty;
    public string GradientStart { get; set; } = string.Empty;
    public string GradientEnd { get; set; } = string.Empty;
    public int QuestionsPerTest { get; set; }
    public int TimeMinutes { get; set; }
    public List<Question> Questions { get; set; } = new();
    public string? PdfFile { get; set; }
    public bool HasContentTypes { get; set; }
}
