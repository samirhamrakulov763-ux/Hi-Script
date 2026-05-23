using System.Globalization;

namespace QuizApp.Converters;

public class AnswerBackgroundConverter : IMultiValueConverter
{
    public object Convert(object[] values, Type targetType, object parameter, CultureInfo culture)
    {
        if (values.Length < 3) return GetDefaultBg();
        bool isSelected = values[0] is bool sel && sel;
        bool showCorrect = values[1] is bool cor && cor;
        bool showWrong = values[2] is bool wr && wr;

        bool isDark = Application.Current?.RequestedTheme == AppTheme.Dark;

        if (showCorrect) return Color.FromArgb(isDark ? "#1A3D2A" : "#E8F8EE");
        if (showWrong) return Color.FromArgb(isDark ? "#3D1A1A" : "#FDE8E8");
        if (isSelected) return Color.FromArgb(isDark ? "#2A2A5C" : "#EDE8FF");
        return GetDefaultBg();
    }

    private static Color GetDefaultBg()
    {
        bool isDark = Application.Current?.RequestedTheme == AppTheme.Dark;
        return Color.FromArgb(isDark ? "#1A1A2E" : "#FFFFFF");
    }

    public object[] ConvertBack(object value, Type[] targetTypes, object parameter, CultureInfo culture)
        => throw new NotImplementedException();
}

public class AnswerBorderColorConverter : IMultiValueConverter
{
    public object Convert(object[] values, Type targetType, object parameter, CultureInfo culture)
    {
        if (values.Length < 3) return GetDefaultBorder();
        bool isSelected = values[0] is bool sel && sel;
        bool showCorrect = values[1] is bool cor && cor;
        bool showWrong = values[2] is bool wr && wr;

        if (showCorrect) return Color.FromArgb("#4ADE80");
        if (showWrong) return Color.FromArgb("#FF6B6B");
        if (isSelected) return Color.FromArgb("#7C5CFC");
        return GetDefaultBorder();
    }

    private static Color GetDefaultBorder()
    {
        bool isDark = Application.Current?.RequestedTheme == AppTheme.Dark;
        return Color.FromArgb(isDark ? "#2A2A4A" : "#E0E0E8");
    }

    public object[] ConvertBack(object value, Type[] targetTypes, object parameter, CultureInfo culture)
        => throw new NotImplementedException();
}

public class AnswerIndicatorConverter : IMultiValueConverter
{
    public object Convert(object[] values, Type targetType, object parameter, CultureInfo culture)
    {
        if (values.Length < 3) return "○";
        bool isSelected = values[0] is bool sel && sel;
        bool showCorrect = values[1] is bool cor && cor;
        bool showWrong = values[2] is bool wr && wr;

        if (showCorrect) return "✓";
        if (showWrong) return "✕";
        if (isSelected) return "●";
        return "○";
    }

    public object[] ConvertBack(object value, Type[] targetTypes, object parameter, CultureInfo culture)
        => throw new NotImplementedException();
}

public class AnswerIndicatorColorConverter : IMultiValueConverter
{
    public object Convert(object[] values, Type targetType, object parameter, CultureInfo culture)
    {
        if (values.Length < 3) return GetMuted();
        bool isSelected = values[0] is bool sel && sel;
        bool showCorrect = values[1] is bool cor && cor;
        bool showWrong = values[2] is bool wr && wr;

        if (showCorrect) return Color.FromArgb("#4ADE80");
        if (showWrong) return Color.FromArgb("#FF6B6B");
        if (isSelected) return Color.FromArgb("#7C5CFC");
        return GetMuted();
    }

    private static Color GetMuted()
    {
        bool isDark = Application.Current?.RequestedTheme == AppTheme.Dark;
        return Color.FromArgb(isDark ? "#6B6B8A" : "#9CA3AF");
    }

    public object[] ConvertBack(object value, Type[] targetTypes, object parameter, CultureInfo culture)
        => throw new NotImplementedException();
}
