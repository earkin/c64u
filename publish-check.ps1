#Requires -Version 7

# Checks whether this project is safe to publish, for example on GitHub. It uploads nothing.
#
#   make publish-check
#   pwsh -File .\publish-check.ps1 -SkipBuild    # faster: doesn't try to build the programs
#
# It puts the copy that other people would get in build\public: the committed files, without .env
# and without the history. Then it looks for your own details in every file of that copy. It takes
# those from git, Windows and .env, so they are not in this script. It only says where it found
# something, not what.
#
# With an address, it checks what is published there instead, and also the history:
#
#   make publish-check URL=https://github.com/you/c64u

param(
  [string]$Commit = 'HEAD',
  [switch]$SkipBuild,
  [string]$Url,
  [string]$Since    # with Url: leave out the history up to this commit. publish.ps1 uses this.
)

$ErrorActionPreference = 'Stop'
[Console]::OutputEncoding = [Text.Encoding]::UTF8
. (Join-Path $PSScriptRoot 'settings.ps1')
Set-Location $PSScriptRoot
$public = Join-Path $PSScriptRoot 'build/public'
$test = Join-Path $PSScriptRoot 'build/public-test'

$script:problems = 0
function Write-Ok([string]$text) { Write-Host "  ok       $text" -ForegroundColor Green }
function Write-Look([string]$text) { Write-Host "  look     $text" -ForegroundColor Yellow }
function Write-Problem([string]$text) {
  Write-Host "  PROBLEM  $text" -ForegroundColor Red
  $script:problems++
}

if ($Url -and $Url -notmatch '^(https|ssh|file)://|^[\w.-]+@[\w.-]+:') {
  throw "$Url is not the address of a git repo. It looks like https://github.com/you/c64u"
}

# Makes an empty folder. It never deletes one that has become a git repo.
function Reset-Folder([string]$folder) {
  if (Test-Path "$folder/.git") { throw "$folder is a git repo now. Move it somewhere else first." }
  if (Test-Path $folder) { Remove-Item $folder -Recurse -Force }
  [void](New-Item $folder -ItemType Directory -Force)
}

# --- Make the copy

if ($Url) {
  $public = Join-Path $PSScriptRoot 'build/published'      # only this script uses it
  Write-Host "`nWhat is published at $Url`n"
  if (Test-Path $public) { Remove-Item $public -Recurse -Force }
  git clone --quiet -- $Url $public
  if ($LASTEXITCODE) { throw "git could not download $Url." }
}
else {
  Write-Host "`nThe copy for other people, in build\public`n"
  Reset-Folder $public
  $zip = "$public.zip"
  git archive --format=zip -o $zip $Commit
  if ($LASTEXITCODE) { throw "git could not make a copy of $Commit." }
  Expand-Archive $zip $public
  Remove-Item $zip
  $changed = @(git status --porcelain)
  if ($changed) { Write-Look "$($changed.Count) changed files are not committed, so they are not in the copy" }
}
$gitFolder = [IO.Path]::GetFullPath("$public/.git/")
$files = @(Get-ChildItem $public -Recurse -File -Force | Where-Object { -not $_.FullName.StartsWith($gitFolder) })
if (-not $files) { throw 'There are no files in it.' }
Write-Ok "$($files.Count) files"

# --- Files that should or should not be there

Write-Host "`nFiles`n"
$private = @($files | Where-Object { $_.Name -like '.env*' -or $_.Extension -in '.pem', '.key', '.pfx' })
if ($private) { $private | ForEach-Object { Write-Problem "$($_.Name) must not be published" } }
else { Write-Ok 'no .env and no key files' }

foreach ($name in 'README.md', 'LICENSE', 'env.example') {
  if (Test-Path "$public/$name") { Write-Ok "$name is there" } else { Write-Problem "$name is missing" }
}

if (Test-Path "$public/env.example") {
  $filled = @(Get-Content "$public/env.example" | Where-Object { $_ -match '^\w+=(?!<root>).' })
  if ($filled) { Write-Problem 'env.example has a value filled in' } else { Write-Ok 'env.example has no values filled in' }
}

$known = '.c', '.h', '.asm', '.bas', '.prg', '.md', '.ps1', '.json', '.example', '.gitignore', '.gitattributes', ''
foreach ($file in $files | Where-Object Extension -notin $known) {
  Write-Look "$([IO.Path]::GetRelativePath($public, $file.FullName)) is a new kind of file. Should it be public?"
}

# --- Your own details, in every file

Write-Host "`nPersonal details`n"
$searches = [Collections.Generic.List[object]]::new()
# Text only: patterns that random bytes in a program could match. Allowed: the examples in the docs.
function Add-Pattern([string]$what, [string]$pattern, [string]$allowed = '(?!)') {
  $searches.Add([pscustomobject]@{ What = $what; Pattern = $pattern; Allowed = $allowed; TextOnly = $true; Short = $false })
}
# Your own words, also in programs. A word of 3 letters can be there by chance, so it only gets a "look".
function Add-Word([string]$what, [string]$word) {
  if (-not $word) { return }
  if ($word.Length -lt 3) { Write-Look "not checked, because it is too short to search for: $what"; return }
  $short = $word.Length -eq 3
  $pattern = '(?<![a-z0-9])' + [regex]::Escape($word.Replace('\', '/').ToLower()) + '(?![a-z0-9])'
  if ($pattern -in $searches.Pattern) { return }      # for example a user name that is also a first name
  $searches.Add([pscustomobject]@{ What = $what; Pattern = $pattern; Allowed = '(?!)'; TextOnly = $short; Short = $short })
}

$people = @(git log --all --format='%an%n%cn'; git config user.name) | Where-Object { $_ } | Sort-Object -Unique
foreach ($word in $people -split '\s+' | Sort-Object -Unique) { Add-Word 'your name' $word }
$firstNames = @($people | Where-Object { $_ -match '\s' } | ForEach-Object { ($_ -split '\s+')[0] })
Add-Word 'your Windows user name' $env:USERNAME
Add-Word 'the name of this PC' $env:COMPUTERNAME

$emails = @(git log --all --format='%ae%n%ce'; git config user.email) | Where-Object { $_ -and $_ -notmatch 'noreply' }
$shared = 'gmail.com', 'outlook.com', 'hotmail.com', 'live.com', 'yahoo.com', 'icloud.com', 'proton.me'
foreach ($email in $emails | Sort-Object -Unique) {
  Add-Word 'your email address' $email
  $domain = ($email -split '@')[-1]
  if ($domain -notin $shared) { Add-Word 'your own domain' $domain }
}
$remote = "$(git config remote.origin.url)"
if ($remote -match '^(?:\w+://)?(?:[^@/]+@)?([^:/]+)' -and $Matches[1] -ne 'github.com') {
  Add-Word 'the address of your git server' $Matches[1]
}

foreach ($name in 'C64U', 'OSCAR64', 'TASS64', 'C64U_CLI') {
  $value = Get-Setting $name
  if ($value -and $value -ne '192.168.1.50') { Add-Word "$name from .env" $value }
}
Add-Word 'the network password' $env:C64U_PASSWORD

Add-Pattern 'an email address' '[\w.+-]+@[\w-]+(\.[\w-]+)+' 'noreply|@example\.'
Add-Pattern 'an address on a private network' '(?<![\d.])(10\.\d+|192\.168|172\.(1[6-9]|2\d|3[01]))\.\d+\.\d+' '^192\.168\.1\.50$'
Add-Pattern 'a path on a PC' '(?<![a-z0-9])[a-z]:/(?!/)[\w-]+' '^C:/c64$'
Add-Pattern 'a private key' '-----BEGIN [A-Z ]*PRIVATE KEY'
Add-Pattern 'an access token' '(ghp_|github_pat_|glpat-|AKIA|xox[abp]-|sk-)[\w-]{16}'
Add-Pattern 'a password' '(password|passwd|secret)\s*[:=]\s*["''][^"''$\s]{4,}["'']'

$found = @{}
$seen = [Collections.Generic.HashSet[string]]::new()
# Looks for the details in a text. $place is where the text comes from, for the messages.
function Find-Detail([string]$text, [string]$place, [bool]$isText, [bool]$lines, [object[]]$searches) {
  $text = $text.Replace('\', '/')
  foreach ($search in $searches) {
    if ($search.TextOnly -and -not $isText) { continue }
    foreach ($match in [regex]::Matches($text, $search.Pattern, 'IgnoreCase')) {
      if ($match.Value -match $search.Allowed) { continue }
      $where = $place
      if ($lines) { $where += ", line $($text.Substring(0, $match.Index).Split("`n").Count)" }
      # The README can end a quote with your first name: a line with only a dash and that name.
      # In the history the line starts with + or - too. The dash is one character there, but three
      # in a file, which is read byte by byte.
      $signed = $false
      if ($match.Value -in $firstNames -and $place -match '^README\.md$|^commit ') {
        $start = $text.LastIndexOf("`n", $match.Index) + 1
        $line = $text.Substring($start).Split("`n", 2)[0]
        $signed = $line -match "^[+ -]?> *(--?|\u2014|\xE2\x80\x94) *$($match.Value)\s*$"
      }
      if (-not $seen.Add("$($search.What) $where $signed")) { continue }      # say each place only once
      if ($signed) { Write-Look "you signed a quote in $where. Is that what you want?"; continue }
      $found[$search.What] = 1 + $found[$search.What]
      if ($found[$search.What] -gt 5) { continue }
      # A name can be there on purpose, in the license or as the author of a commit
      if ($search.What -eq 'your name' -and $place -match '^LICENSE$|^the author') { Write-Look "your name is in $where. Is that what you want?" }
      elseif ($search.Short) { Write-Look "$($search.What) may be in $where. It is short, so it can be chance." }
      else { Write-Problem "$($search.What) is in $where" }
    }
  }
}

foreach ($file in $files) {
  $name = [IO.Path]::GetRelativePath($public, $file.FullName).Replace('\', '/')
  # One character for every byte, so that this also works for programs
  $text = [Text.Encoding]::Latin1.GetString([IO.File]::ReadAllBytes($file.FullName))
  $isText = -not $text.Contains([char]0) -and $file.Extension -ne '.prg'
  Find-Detail $text $name $isText $isText $searches
}

if ($Url) {
  # The history: who made each commit, its message and what it changed. Not old versions of programs.
  # Other people's email addresses as authors are their own business, so there only look for yours.
  $words = @($searches | Where-Object What -like '*your*')
  $range = @('--all'; if ($Since) { '--not', $Since })
  $log = (git -C $public log @range -p --no-ext-diff --format='%x01%h%x02%an <%ae> %cn <%ce>%x02%B') -join "`n"
  $commits = @($log.Split([char]1) | Where-Object { $_ })
  foreach ($entry in $commits) {
    $id, $author, $rest = $entry.Split([char]2, 3)
    Find-Detail $author "the author of commit $id" $true $false $words
    Find-Detail $rest "commit $id (its message or an old version)" $true $false $searches
  }
  Write-Ok "searched the history too, $($commits.Count) commits"
}
foreach ($what in $found.Keys | Where-Object { $found[$_] -gt 5 }) { Write-Host "           and $($found[$what] - 5) more: $what" }
foreach ($what in $searches.What | Select-Object -Unique | Where-Object { -not $found[$_] }) { Write-Ok "not found: $what" }

# --- Links between the pages

Write-Host "`nPages`n"
$broken = 0
foreach ($page in $files | Where-Object Extension -eq '.md') {
  foreach ($link in [regex]::Matches((Get-Content $page.FullName -Raw), '\]\((?!\w+:|#)([^)#]+)')) {
    if (Test-Path (Join-Path $page.DirectoryName $link.Groups[1].Value)) { continue }
    Write-Problem "$($page.Name) links to $($link.Groups[1].Value), which is not in the copy"
    $broken++
  }
}
if (-not $broken) { Write-Ok 'all links between the pages work' }

# --- Can other people build it?

Write-Host "`nBuild`n"
$tools = @{}
foreach ($name in 'OSCAR64', 'TASS64') {
  $value = Get-Setting $name
  if ($value) { $tools[$name] = [IO.Path]::GetFullPath($value, $PSScriptRoot) }
}
if ($Url) { Write-Look 'skipped, because building runs whatever is in a downloaded Makefile' }
elseif ($SkipBuild) { Write-Look 'skipped' }
elseif ($tools.Count -lt 2) { Write-Look 'skipped, because OSCAR64 or TASS64 is not set in .env' }
else {
  # Build in a second copy, so that nothing is added to the first
  Reset-Folder $test
  Copy-Item "$public/*" $test -Recurse -Force
  Get-ChildItem $test -Recurse -Filter *.prg | Remove-Item
  $env:MAKEFLAGS = ''
  foreach ($name in $tools.Keys) { [Environment]::SetEnvironmentVariable($name, $tools[$name]) }
  $output = make -C $test -j4 2>&1 | ForEach-Object { "$_" }
  if ($LASTEXITCODE) {
    Write-Problem 'the copy does not build:'
    $output | Select-Object -Last 8 | ForEach-Object { Write-Host "           $_" }
  }
  else {
    $programs = @($files | Where-Object Extension -eq '.prg')
    $different = @($programs | Where-Object {
      $built = Join-Path $test ([IO.Path]::GetRelativePath($public, $_.FullName))
      -not (Test-Path $built) -or (Get-FileHash $built).Hash -ne (Get-FileHash $_.FullName).Hash
    })
    if ($different) { $different | ForEach-Object { Write-Problem "$($_.Name) is not what its source builds. Run make and commit it." } }
    else { Write-Ok "it builds, and all $($programs.Count) programs match their sources" }
  }
  Reset-Folder $test
  Remove-Item $test
}

# --- Result

if ($script:problems) {
  $text = if ($Url) { 'Something private may be public. Problems found' } else { "Don't publish yet. Problems found" }
  Write-Host "`n${text}: $($script:problems)`n" -ForegroundColor Red
  exit 1
}
if ($Url) { Write-Host "`nNo problems found in what is published there.`n" -ForegroundColor Green; exit 0 }
Write-Host "`nNo problems found. Look through build\public yourself too: this only finds what it looks for." -ForegroundColor Green
Write-Host "Publish that copy with publish.ps1, not this repo, whose history has your name and email address.`n"
