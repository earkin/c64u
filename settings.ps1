# The settings that the other scripts share. See env.example for what they are.

# A setting comes from the environment variable with this name, or else from .env.
function Get-Setting([string]$Name, [string]$File = (Join-Path $PSScriptRoot '.env')) {
  $value = [Environment]::GetEnvironmentVariable($Name)
  if ($value) { return $value }
  if (Test-Path $File) {
    foreach ($line in Get-Content $File) {
      if ($line -match "^\s*$Name\s*=\s*(\S.*?)\s*$") { return $Matches[1] }
    }
  }
}

# The address of the C64U. Without one, this shows what to do and ends the script. The Makefile has
# the same message.
function Get-C64uAddress {
  $address = Get-Setting 'C64U'
  if ($address) { return $address }
  Write-Host @'

  The address of your C64U is missing.

  Put it in the file .env, for example:

      C64U=192.168.1.50

  No .env yet? Copy env.example to .env first, then fill it in.

'@
  exit 1
}

# For when the C64U answers "403 Forbidden": it has a network password, and ours is missing or wrong.
# This shows what to do and ends the script.
function Stop-ForPassword {
  $problem = 'Your C64U has a network password, but C64U_PASSWORD is not set.'
  if ($env:C64U_PASSWORD) { $problem = 'Your C64U did not accept the password in C64U_PASSWORD.' }
  Write-Host @"

  $problem

  To set it for this terminal only, run this and type the password:

      `$env:C64U_PASSWORD = Read-Host 'Password' -MaskInput

  To set it for good, open "Edit environment variables for your account" from the Start menu, add
  C64U_PASSWORD there, then restart VS Code.

  Don't put the password in .env.

"@
  exit 1
}
