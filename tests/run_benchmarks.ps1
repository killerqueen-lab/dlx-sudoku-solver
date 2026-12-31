param(
    [switch]$IncludeN18
)

$ErrorActionPreference = "Stop"
$repositoryRoot = Split-Path -Parent $PSScriptRoot
$executablePath = Join-Path $repositoryRoot "build\dlx_sudoku.exe"
$resultsDirectory = Join-Path $PSScriptRoot "results"

if (-not (Test-Path -LiteralPath $executablePath -PathType Leaf)) {
    throw "Executable not found: $executablePath. Build the project first."
}

New-Item -ItemType Directory -Force -Path $resultsDirectory | Out-Null
$timestamp = Get-Date -Format "yyyyMMdd_HHmmss"
$outputPath = Join-Path $resultsDirectory "benchmark_$timestamp.txt"
$arguments = @()
if ($IncludeN18) {
    $arguments += "--include-n18"
}

& $executablePath @arguments 2>&1 | Tee-Object -FilePath $outputPath
$exitCode = $LASTEXITCODE
$capturedOutput = Get-Content -LiteralPath $outputPath -Raw
Set-Content -LiteralPath $outputPath -Value $capturedOutput -Encoding UTF8

if ($exitCode -ne 0) {
    throw "Benchmark run failed with exit code $exitCode. Output saved to $outputPath."
}

Write-Output "Complete output saved to $outputPath"
