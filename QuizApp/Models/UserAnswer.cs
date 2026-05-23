namespace QuizApp.Models;

public class UserAnswer
{
    public int QuestionId { get; set; }
    public int SelectedAnswerIndex { get; set; }
    public bool IsCorrect { get; set; }
}
