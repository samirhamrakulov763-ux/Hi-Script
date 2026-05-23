namespace QuizApp.Models;

public class QuizDatabase
{
    public string AppName { get; set; } = string.Empty;
    public string Developer { get; set; } = string.Empty;
    public List<Subject> Subjects { get; set; } = new();
}
