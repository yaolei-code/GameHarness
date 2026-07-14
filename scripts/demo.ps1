param(
    [string]$BuildDir = "build\Debug"
)

$exe = Join-Path $BuildDir "gameharness.exe"
if (!(Test-Path -LiteralPath $exe)) {
    Write-Error "Executable not found: $exe. Run cmake -S . -B build; cmake --build build first."
    exit 1
}

Write-Host "=== Single scenario ==="
& $exe run 0 1 2 --json
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "=== Replay ==="
& $exe replay scenarios\win.replay
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "=== Regression suite ==="
& $exe test scenarios\pass
exit $LASTEXITCODE
