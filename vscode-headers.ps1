#Requires -Version 7

# Copies Oscar64's headers to build\oscar64\include, where VS Code looks for them. VS Code can't read
# the OSCAR64 setting in .env, so .vscode\c_cpp_properties.json names a place that is the same on
# every PC. "make" runs this before it builds a C program, if .env has changed or there is no copy yet.

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'settings.ps1')

$oscar64 = Get-Setting 'OSCAR64'
if (-not $oscar64) { throw 'OSCAR64 is not set. Set it in .env, as shown in env.example.' }

# From <folder>/bin/oscar64.exe to <folder>/include. A relative path starts from this folder.
$from = [IO.Path]::GetFullPath("$oscar64/../../include", $PSScriptRoot)
if (-not (Test-Path "$from/c64")) { throw "Oscar64's headers are not in $from. Check OSCAR64 in .env." }

$copy = Join-Path $PSScriptRoot 'build/oscar64'
[void](New-Item "$copy/include" -ItemType Directory -Force)
Copy-Item "$from/*" "$copy/include" -Recurse -Force
Set-Content "$copy/copied.txt" "Copied from $from by vscode-headers.ps1, only for VS Code. Oscar64 doesn't use this."
"Copied Oscar64's headers for VS Code"
