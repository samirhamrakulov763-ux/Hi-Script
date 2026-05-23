using Microsoft.Maui.Controls;

namespace QuizApp.Controls;

/// <summary>
/// Yandex Ads banner displayed via WebView using Yandex RTB (HTML).
/// Banner ID: R-M-19256746-1
/// </summary>
public class AdBannerView : WebView
{
    public AdBannerView()
    {
        BackgroundColor = Colors.Transparent;
        HeightRequest = 110;
        VerticalOptions = LayoutOptions.End;

        var blockId = Services.AdConfig.BannerId;

        // Yandex RTB standard HTML code
        var html = $@"<!DOCTYPE html>
<html lang='ru'>
<head>
<meta charset='utf-8'>
<meta name='viewport' content='width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no'>
<title>Ads</title>
<style>
  html, body {{ margin:0; padding:0; background:transparent; overflow:hidden; height:100%; width:100%; }}
  body {{ display:flex; justify-content:center; align-items:center; }}
  #ad-container {{ width:100%; min-height:100px; display:flex; justify-content:center; align-items:center; }}
</style>
</head>
<body>
<div id='ad-container'>
  <div id='yandex_rtb_{blockId}'></div>
</div>
<script>window.yaContextCb=window.yaContextCb||[];</script>
<script src='https://yandex.ru/ads/system/context.js' async></script>
<script>
yaContextCb.push(function(){{
  Ya.Context.AdvManager.render({{
    ""blockId"": ""{blockId}"",
    ""renderTo"": ""yandex_rtb_{blockId}""
  }}, function(){{
    console.log('Yandex ad rendered');
  }}, function(err){{
    console.log('Yandex ad error: ' + err);
  }});
}});
</script>
</body>
</html>";

        Source = new HtmlWebViewSource { Html = html, BaseUrl = "https://quiztatu.azdil.app/" };
        Navigating += OnNavigating;
    }

    private void OnNavigating(object? sender, WebNavigatingEventArgs e)
    {
        // Open any ad clicks in external browser instead of WebView
        if (e.Url != null && !e.Url.StartsWith("data:") && !e.Url.StartsWith("about:") 
            && !e.Url.Contains("quiztatu.azdil.app"))
        {
            e.Cancel = true;
            try
            {
                _ = Launcher.OpenAsync(new Uri(e.Url));
            }
            catch { }
        }
    }
}
