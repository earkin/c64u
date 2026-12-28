#Requires -Version 7

# Uploads a .prg to the C64 Ultimate and runs it. This resets the C64.
#
#   pwsh -File .\run-prg.ps1 hello.prg
#
# If the C64U has a network password, put it in the C64U_PASSWORD environment variable.

param(
  [Parameter(Mandatory)][string]$Path,
  [string]$C64u    # the address, normally from .env
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'settings.ps1')
if (-not $C64u) { $C64u = Get-C64uAddress }

$request = @{
  Method = 'Post'; Uri = "http://$C64u/v1/runners:run_prg"; InFile = $Path; ContentType = 'application/octet-stream'
  TimeoutSec = 15; NoProxy = $true; SkipHttpErrorCheck = $true; StatusCodeVariable = 'status'
}
if ($env:C64U_PASSWORD) { $request.Headers = @{ 'X-Password' = $env:C64U_PASSWORD } }

$reply = Invoke-RestMethod @request
if ($status -eq 403) { Stop-ForPassword }
if ($status -ne 200 -or $reply.errors) { throw "The C64U did not run $Path (HTTP $status). $($reply.errors -join '; ')" }
"Running $Path on $C64u"
