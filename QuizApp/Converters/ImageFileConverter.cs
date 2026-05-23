using System.Globalization;

namespace QuizApp.Converters;

public class ImageFileConverter : IValueConverter
{
    public object? Convert(object? value, Type targetType, object? parameter, CultureInfo culture)
    {
        if (value is string path && !string.IsNullOrEmpty(path))
        {
            // Load Raw asset from app package as a stream
            return ImageSource.FromStream(async (ct) =>
            {
                try
                {
                    using var src = await FileSystem.OpenAppPackageFileAsync(path);
                    var ms = new MemoryStream();
                    await src.CopyToAsync(ms, ct);
                    ms.Position = 0;
                    return ms;
                }
                catch (Exception ex)
                {
                    System.Diagnostics.Debug.WriteLine($"[ImageFile] Failed to load '{path}': {ex.Message}");
                    return Stream.Null;
                }
            });
        }
        return null;
    }

    public object ConvertBack(object? value, Type targetType, object? parameter, CultureInfo culture)
    {
        throw new NotImplementedException();
    }
}
