namespace QuizApp.Models;

public class TestResult
{
    public string SubjectName { get; set; } = string.Empty;
    public TestMode Mode { get; set; }
    public int TotalQuestions { get; set; }
    public int CorrectAnswers { get; set; }
    public int WrongAnswers { get; set; }
    public double Percentage { get; set; }
    public TimeSpan TimeSpent { get; set; }
    public DateTime CompletedAt { get; set; }
    public List<UserAnswer> UserAnswers { get; set; } = new();
}
