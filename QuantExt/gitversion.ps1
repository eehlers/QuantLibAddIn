# Writes qle\gitversion.hpp (the equivalent of ore\QuantExt\qle\gitversion.hpp.in
# as configured by cmake).  The file is rewritten only when the hash changes,
# so it does not trigger needless rebuilds.
param([Parameter(Mandatory = $true)][string]$OutFile)

$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$hash = 'unknown'
try {
	$h = & git -C ([IO.Path]::Combine($here, '..\ore')) rev-parse --short=10 HEAD 2>$null
	if ($LASTEXITCODE -eq 0 -and $h) { $hash = $h.Trim() }
} catch { }

$content = "#pragma once`r`n`r`n#define GIT_HASH `"$hash`"`r`n"
$dir = Split-Path -Parent $OutFile
if (-not (Test-Path $dir)) { New-Item -ItemType Directory -Path $dir -Force | Out-Null }
if (-not (Test-Path $OutFile) -or ([IO.File]::ReadAllText($OutFile) -ne $content)) {
	[IO.File]::WriteAllText($OutFile, $content)
}
