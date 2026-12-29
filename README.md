[caelus-demo](https://dirkarnez.github.io/caelus-demo)
======================================================
4bit SAR ADC
```
dotnet workload install wasm-tools
dotnet workload install wasm-tools-net10
dotnet new install Aprillz.MewUI.Templates
dotnet add package Aprillz.MewUI
dotnet add package Aprillz.MewUI.Platform.Browser
dotnet add package Aprillz.MewUI.Backend.MewVG.Browser
(Optional) dotnet add package Aprillz.MewUI.MewCharts
dotnet new mewui-browser
# <WasmBuildNative>true</WasmBuildNative> in .csproj
dotnet run 
dotnet watch
dotnet clean && dotnet build && dotnet publish -c Release
dotnet tool install -g dotnet-serve
dotnet clean && dotnet build && dotnet publish -c Release && dotnet serve -d bin/Release/net10.0/publish/wwwroot -p 5123
pkill -9 -f "dotnet.*serve"
```
- https://andrewlock.net/running-dotnet-in-the-browser-without-blazor/
