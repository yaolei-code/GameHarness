param(
    [string]$BuildDir = "build\Debug"
)

$exe = Join-Path $BuildDir "gameharness.exe"
if (!(Test-Path -LiteralPath $exe) -and $BuildDir -eq "build\Debug") {
    $exe = "build\gameharness.exe"
}
if (!(Test-Path -LiteralPath $exe)) {
    Write-Error "Executable not found: $exe. Run cmake -S . -B build; cmake --build build first."
    exit 1
}

$outputDir = "output"
if (!(Test-Path -LiteralPath $outputDir)) {
    New-Item -ItemType Directory -Path $outputDir | Out-Null
}

Write-Host "=== Single scenario ==="
& $exe run 0 1 2 --json --trace "$outputDir\trace.json"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "=== Replay ==="
& $exe replay scenarios\win.replay
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "=== Regression suite ==="
& $exe test scenarios\pass --report "$outputDir\regression-report.json" --html-report "$outputDir\demo-report.html"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "Demo report written to $outputDir\demo-report.html"
exit $LASTEXITCODE
