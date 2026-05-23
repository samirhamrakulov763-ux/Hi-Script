using System.Text.Json;
using QuizApp.Models;

namespace QuizApp.Services;

public class QuizService
{
    private QuizDatabase? _database;
    private readonly Random _random = new();

    public async Task<QuizDatabase> LoadDatabaseAsync()
    {
        if (_database != null)
            return _database;

        using var stream = await FileSystem.OpenAppPackageFileAsync("questions.json");
        using var reader = new StreamReader(stream);
        var json = await reader.ReadToEndAsync();

        _database = JsonSerializer.Deserialize<QuizDatabase>(json, new JsonSerializerOptions
        {
            PropertyNameCaseInsensitive = true
        });

        return _database ?? new QuizDatabase();
    }

    /// <summary>
    /// Returns a randomized list of questions, optionally filtered by content type.
    /// </summary>
    public List<Question> GetRandomQuestions(Subject subject, int count, ContentType? contentType = null)
    {
        // Pool selection by content type
        IEnumerable<Question> pool = subject.Questions;
        if (subject.HasContentTypes && contentType.HasValue)
        {
            pool = contentType.Value switch
            {
                ContentType.Theory => subject.Questions.Where(q => string.Equals(q.Category, "theory", StringComparison.OrdinalIgnoreCase)),
                ContentType.Practice => subject.Questions.Where(q => string.Equals(q.Category, "practice", StringComparison.OrdinalIgnoreCase)),
                _ => subject.Questions
            };
        }
        var poolList = pool.ToList();
        if (poolList.Count == 0)
            poolList = subject.Questions.ToList();

        // Shuffle questions
        var shuffled = poolList.OrderBy(x => _random.Next()).ToList();
        var selected = shuffled.Count <= count ? shuffled : shuffled.Take(count).ToList();

        // Clone questions and shuffle answers (except for image-based questions like Calculus)
        var result = new List<Question>();
        foreach (var q in selected)
        {
            var clone = new Question
            {
                Id = q.Id,
                Text = q.Text,
                ImageFile = q.ImageFile,
                Category = q.Category,
                Answers = ShouldShuffleAnswers(q)
                    ? q.Answers.OrderBy(a => _random.Next())
                        .Select(a => new Answer { Text = a.Text, IsCorrect = a.IsCorrect })
                        .ToList()
                    : q.Answers.Select(a => new Answer { Text = a.Text, IsCorrect = a.IsCorrect }).ToList()
            };
            result.Add(clone);
        }

        return result;
    }

    /// <summary>
    /// Don't shuffle answers for image-based questions where options (A/B/C/D) 
    /// are part of the image and must stay in order.
    /// </summary>
    private static bool ShouldShuffleAnswers(Question q)
    {
        if (!string.IsNullOrEmpty(q.ImageFile))
            return false;
        // Also skip questions where all answers are single letters (A, B, C, D)
        if (q.Answers.All(a => a.Text.Length == 1 && char.IsLetter(a.Text[0])))
            return false;
        return true;
    }

    public Subject? GetSubjectById(string subjectId)
    {
        return _database?.Subjects.FirstOrDefault(s => s.Id == subjectId);
    }

    /// <summary>
    /// Returns counts of theory/practice questions for a subject.
    /// </summary>
    public (int theory, int practice, int total) GetCategoryCounts(Subject subject)
    {
        var theory = subject.Questions.Count(q => string.Equals(q.Category, "theory", StringComparison.OrdinalIgnoreCase));
        var practice = subject.Questions.Count(q => string.Equals(q.Category, "practice", StringComparison.OrdinalIgnoreCase));
        return (theory, practice, subject.Questions.Count);
    }
}
