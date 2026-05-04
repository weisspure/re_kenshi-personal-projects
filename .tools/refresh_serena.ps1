param(
	[string]$Configuration = "Release",
	[string]$Platform = "x64"
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
$compileDbScript = Join-Path $PSScriptRoot "generate_compile_commands.ps1"

if (!(Test-Path $compileDbScript)) {
	throw "Missing compile database generator: $compileDbScript"
}

Write-Host "[refresh_serena] Regenerating compile_commands.json..."
& $compileDbScript -Configuration $Configuration -Platform $Platform

if (!$?) {
	throw "generate_compile_commands.ps1 failed."
}

$indexScript = Join-Path $PSScriptRoot "invoke_serena_project_index.ps1"
if (!(Test-Path $indexScript)) {
	throw "Missing Serena index wrapper: $indexScript"
}

Write-Host "[refresh_serena] Re-indexing Serena project..."
& $indexScript -Project $repoRoot
if (!$?) {
	throw "serena project index failed."
}

Write-Host "[refresh_serena] Done."
