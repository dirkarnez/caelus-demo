using System.Runtime.Versioning;

using Aprillz.MewUI;
using Aprillz.MewUI.Controls;
using Aprillz.MewUI.MewCharts.Views; // chart controls + series (CartesianChart, LineSeries<T>, ...)

[assembly: SupportedOSPlatform("browser")]

BrowserPlatform.Register();
MewVGBrowserBackend.Register();

var clicks = new ObservableValue<int>(0);

// RunAsync returns once the window is shown; the page's frame loop drives it from there.
await Application.Create()
    .BuildMainWindow(() => new Window()
        .Title("MewUI_playground")
        .Padding(16)
        .Content(
            new StackPanel()
                .Spacing(8)
                .Children(
                    new Label()
                        .Text("Hello, MewUI")
                        .FontSize(18)
                        .Bold(),
                    new Label()
                        .BindText(clicks, count => $"Clicked {count} times!"),
                    new CartesianChart
                    {
                        Series =
                        [
                            new LineSeries<double>(2, 1, 3, 5, 3, 4, 6),
                            new LineSeries<double>(4, 2, 5, 2, 4, 5, 3),
                        ],
                    }.Height(300),
                    new Button()
                        .Content("Click")
                        .OnClick(() => clicks.Value++))))
    .RunAsync();
