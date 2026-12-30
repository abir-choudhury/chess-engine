# Run from the project root, or from any other working directory.
param(
    [string]$Name = "",
    [switch]$IncludeBenchmarks,
    [switch]$Deep,
    [switch]$PreQSearch
)
$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
$include = Join-Path $root "include"
$src = Join-Path $root "src"
$out = Join-Path $root "build/recovered-tests"
New-Item -ItemType Directory -Force -Path $out | Out-Null
$core = @(Get-ChildItem -LiteralPath $src -File -Filter "*.cpp" |
    Where-Object { $_.Name -ne "main.cpp" } |
    ForEach-Object { $_.FullName })
if ($core.Count -eq 0) { throw "No engine sources found: $src" }
$tests = @(Get-ChildItem -LiteralPath $PSScriptRoot -File -Filter "*.cpp" | Sort-Object Name)
if ($Name) {
    $tests = @($tests | Where-Object { $_.BaseName -eq $Name -or $_.Name -eq $Name })
    if ($tests.Count -eq 0) { throw "No such test: $Name" }
} elseif (!$IncludeBenchmarks) {
    $tests = @($tests | Where-Object { $_.BaseName -notlike "*_benchmark" })
}
foreach ($test in $tests) {
    $exe = Join-Path $out ($test.BaseName + ".exe")
    Write-Host "`n===== BUILD $($test.Name) =====" -ForegroundColor Cyan
    $compilerArgs = @("-std=c++20", "-O2", "-I", $include, $test.FullName) + $core + @("-o", $exe)
    & g++ @compilerArgs
    if ($LASTEXITCODE -ne 0) { throw "Compilation failed: $($test.Name)" }
    Write-Host "`n===== RUN $($test.Name) =====" -ForegroundColor Cyan
    $runArgs = @()
    if ($test.BaseName -eq "alpha_beta_benchmark") {
        if ($Deep) { $runArgs += "--deep" }
        if ($PreQSearch) { $runArgs += "--pre-qsearch" }
    }
    & $exe @runArgs
    if ($LASTEXITCODE -ne 0) { throw "Test failed: $($test.Name)" }
}
Write-Host "`nAll $($tests.Count) selected test executables passed." -ForegroundColor Green
