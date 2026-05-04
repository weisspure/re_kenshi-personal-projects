param(
	[string]$Project = ""
)

$ErrorActionPreference = "Stop"
$utf8NoBom = New-Object System.Text.UTF8Encoding $false
[Console]::OutputEncoding = $utf8NoBom
$OutputEncoding = $utf8NoBom
$env:PYTHONIOENCODING = "utf-8"

. (Join-Path $PSScriptRoot "serena_output_filter.ps1")

$serenaCommand = Get-Command serena -ErrorAction SilentlyContinue
if ($null -eq $serenaCommand) {
	throw "The 'serena' command was not found on PATH."
}

$indexArgs = @("project", "index")
if (![string]::IsNullOrWhiteSpace($Project)) {
	$indexArgs += $Project
}

$previousErrorActionPreference = $ErrorActionPreference
$ErrorActionPreference = "Continue"
try {
	& $serenaCommand.Source @indexArgs 2>&1 | ForEach-Object {
		$line = $_.ToString()
		if (!(Test-SerenaNoiseLine -Line $line)) {
			Write-Host $line
		}
	}
}
finally {
	$ErrorActionPreference = $previousErrorActionPreference
}

$exitCode = $LASTEXITCODE
if ($exitCode -ne 0) {
	exit $exitCode
}
