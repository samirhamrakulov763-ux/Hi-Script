namespace QuizApp.Models;

public class Question
{
    public int Id { get; set; }
    public string Text { get; set; } = string.Empty;
    public string? ImageFile { get; set; }
    public string? Category { get; set; }
    public List<Answer> Answers { get; set; } = new();

    public void InitializeAnswerIndices()
    {
        for (int i = 0; i < Answers.Count; i++)
        {
            Answers[i].Index = i;
        }
    }
}
