#Requires -Version 7

# Converts a Commodore BASIC V2 listing (.bas text file) to a .prg that runs on the C64.
#
#   pwsh -File .\build-prg.ps1 hello.bas hello.prg
#
# Letters are converted to upper case. For special characters, use CHR$() in the program.

param(
  [Parameter(Mandatory)][string]$Source,
  [string]$Output = [IO.Path]::ChangeExtension($Source, '.prg')
)

$ErrorActionPreference = 'Stop'

# BASIC V2 keywords in ROM order. The first is token 128. The C64 takes the first match in this
# order, so INPUT# comes before INPUT, and so on.
$keywords = -split @'
END FOR NEXT DATA INPUT# INPUT DIM READ LET GOTO RUN IF RESTORE GOSUB RETURN REM STOP ON WAIT LOAD
SAVE VERIFY DEF POKE PRINT# PRINT CONT LIST CLR CMD SYS OPEN CLOSE GET NEW TAB( TO FN SPC( THEN NOT
STEP + - * / ^ AND OR > = < SGN INT ABS USR FRE POS SQR RND LOG EXP COS SIN TAN ATN PEEK LEN STR$
VAL ASC CHR$ LEFT$ RIGHT$ MID$ GO
'@
$printToken = 128 + $keywords.IndexOf('PRINT')

function ConvertTo-Tokens([string]$text, [string]$where) {
  $bytes = [System.Collections.Generic.List[byte]]::new()
  $mode = 'code'
  $quoted = $false
  $i = 0
  while ($i -lt $text.Length) {
    $ch = $text[$i]
    if ($ch -eq '"') { $quoted = -not $quoted }
    elseif (-not $quoted -and $mode -eq 'data' -and $ch -eq ':') { $mode = 'code' }
    elseif (-not $quoted -and $mode -eq 'code') {
      if ($ch -eq '?') { $bytes.Add($printToken); $i++; continue }
      $rest = $text.Substring($i)
      $k = 0
      while ($k -lt $keywords.Count -and -not $rest.StartsWith($keywords[$k], [StringComparison]::Ordinal)) { $k++ }
      if ($k -lt $keywords.Count) {
        $bytes.Add(128 + $k)
        if ($keywords[$k] -eq 'REM') { $mode = 'rem' }
        elseif ($keywords[$k] -eq 'DATA') { $mode = 'data' }
        $i += $keywords[$k].Length
        continue
      }
    }
    $code = [int]$ch
    if ($code -lt 0x20 -or $code -gt 0x5E -or $code -eq 0x5C) { throw "${where}: the character '$ch' has no C64 equivalent. Use CHR$() instead." }
    $bytes.Add($code)
    $i++
  }
  , $bytes.ToArray()
}

$loadAddress = 0x0801
$prg = [System.Collections.Generic.List[byte]]::new()
$prg.AddRange([BitConverter]::GetBytes([uint16]$loadAddress))
$address = $loadAddress
$previous = -1
$fileLine = 0

foreach ($line in Get-Content -LiteralPath $Source) {
  $fileLine++
  if (-not $line.Trim()) { continue }
  $where = "$Source line $fileLine"
  if ($line -notmatch '^\s*(\d{1,5})\s*(\S.*)$') { throw "${where}: expected a line number followed by a BASIC statement" }
  $number = [int]$Matches[1]
  $statement = $Matches[2].TrimEnd().ToUpperInvariant()
  if ($number -gt 63999) { throw "${where}: line number $number is above 63999" }
  if ($number -le $previous) { throw "${where}: line number $number must be higher than $previous" }
  $previous = $number

  $tokens = ConvertTo-Tokens $statement $where
  if ($tokens.Length -gt 250) { throw "${where}: the line is too long for BASIC" }
  $address += 4 + $tokens.Length + 1
  $prg.AddRange([BitConverter]::GetBytes([uint16]$address))
  $prg.AddRange([BitConverter]::GetBytes([uint16]$number))
  $prg.AddRange([byte[]]$tokens)
  $prg.Add(0)
}
if ($previous -lt 0) { throw "${Source}: no BASIC lines found" }
$prg.AddRange([byte[]](0, 0))

$fullPath = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Output)
[IO.File]::WriteAllBytes($fullPath, $prg.ToArray())
"Built $Output ($($prg.Count) bytes)"
