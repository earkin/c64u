#Requires -Version 7

# Publishes this project to another git server, for example GitHub, without anything private.
#
#   make publish URL=https://github.com/you/c64u
#   pwsh -File .\publish.ps1 -Url https://github.com/you/c64u -DryRun    # shows it, but sends nothing
#
# Before the first time, make an empty repo there, without a README or a license. Keep it private
# until you have looked at it.
#
#   1. publish-check.ps1 makes the copy for other people and checks it. A problem stops everything.
#   2. The copy becomes one new commit, on top of what is already published. The commits of this
#      repo, with your name, email address and time zone, never go along.
#   3. You see what will be sent. Nothing is sent until you type yes.

param(
  [Parameter(Mandatory)][string]$Url,
  [string]$Name,       # who published it, as everyone will see it
  [string]$Email,      # the noreply address from Settings > Emails on GitHub
  [string]$Message,
  [switch]$DryRun
)

$ErrorActionPreference = 'Stop'
[Console]::OutputEncoding = [Text.Encoding]::UTF8
Set-Location $PSScriptRoot
$public = Join-Path $PSScriptRoot 'build/public'
$repo = Join-Path $PSScriptRoot 'build/publish'      # only this script uses it

function Stop-Publish([string]$why) {
  Write-Host "`n$why`nNothing was sent.`n" -ForegroundColor Red
  exit 1
}

# The same repo can have several addresses. This makes them the same: server/folder/name
function Get-RepoName([string]$address) {
  $name = $address.ToLower() -replace '^\w+://', '' -replace '^[^@/]+@', '' -replace ':\d+/', '/' -replace ':', '/'
  $name.TrimEnd('/') -replace '\.git$', ''
}

# --- Is this a good moment, and a good place?

if ($Url -notmatch '^(https|ssh|file)://|^[\w.-]+@[\w.-]+:') {
  Stop-Publish "$Url is not the address of a git repo. It looks like https://github.com/you/c64u"
}
if ((Get-RepoName $Url) -eq (Get-RepoName "$(git config remote.origin.url)")) {
  Stop-Publish 'That is this private repo itself. Give the address of the public one.'
}
if (git status --porcelain) { Stop-Publish 'Commit your changes first. Only committed files are published.' }

pwsh -NoProfile -File publish-check.ps1
if ($LASTEXITCODE) { Stop-Publish 'Fix the problems above first.' }

# --- Get what is published there now

Write-Host "Opening $Url`n"
if (Test-Path $repo) { Remove-Item $repo -Recurse -Force }
git clone --quiet -- $Url $repo
if ($LASTEXITCODE) { Stop-Publish 'Could not open it. Does the repo exist, and can you sign in to it?' }

$old = git -C $repo rev-parse --verify --quiet HEAD
$branch = 'main'
if ($old) {
  $branch = git -C $repo branch --show-current
  foreach ($first in git -C $repo rev-list --max-parents=0 --all) {
    git cat-file -e "$first^{commit}" 2>$null
    if ($LASTEXITCODE -eq 0) { Stop-Publish 'That repo has the private history of this one. Delete it there, and start with an empty one.' }
  }
}
elseif (git -C $repo branch --remotes) { Stop-Publish 'That repo has no default branch. Set one in its settings, then try again.' }
else { git -C $repo symbolic-ref HEAD "refs/heads/$branch" }

# --- Who publishes it? After the first time, the same as last time.

if ($old -and -not $Name -and -not $Email) {
  $Name, $Email = git -C $repo log -1 --author='users.noreply.github.com' --format='%an%n%ae'
}
if (-not $Name) { $Name = Read-Host 'Your name on GitHub, which everyone will see' }
if (-not $Email) { $Email = Read-Host 'Your noreply address, from Settings > Emails on GitHub' }
if (-not $Name) { Stop-Publish 'A commit needs a name.' }
if ($Email -notmatch '^[^@\s]+@[^@\s]*noreply[^@\s]*$') {
  Stop-Publish 'That is not a noreply address. Everyone would see it. It ends with @users.noreply.github.com'
}
if (-not $Message) { $Message = $old ? 'Update' : 'First public version' }

# --- Make the new commit

Get-ChildItem $repo -Force | Where-Object Name -ne '.git' | Remove-Item -Recurse -Force
Copy-Item "$public/*" $repo -Recurse -Force
git -C $repo add --all --force
$count = @(Get-ChildItem $public -Recurse -File -Force).Count
if (@(git -C $repo ls-files).Count -ne $count) { Stop-Publish 'The commit does not have the same files as the copy.' }
$changes = @(git -C $repo diff --cached --name-status)
if (-not $changes) { Write-Host "`nThere is nothing new to publish.`n"; exit 0 }

# The time in UTC, so that it doesn't show your time zone
$env:GIT_AUTHOR_DATE = $env:GIT_COMMITTER_DATE = "$([DateTimeOffset]::UtcNow.ToUnixTimeSeconds()) +0000"
$env:GIT_AUTHOR_NAME = $env:GIT_COMMITTER_NAME = $Name
$env:GIT_AUTHOR_EMAIL = $env:GIT_COMMITTER_EMAIL = $Email
git -C $repo -c commit.gpgsign=false commit --quiet -m $Message
if ($LASTEXITCODE) { Stop-Publish 'git could not make the commit.' }

# --- Check exactly what would be sent, including the commit itself

$check = @('-Url', "file:///$($repo.Replace('\', '/'))")
if ($old) { $check += '-Since', $old }
$result = pwsh -NoProfile -File publish-check.ps1 @check 6>&1 | ForEach-Object { "$_" }
if ($LASTEXITCODE) {
  $result | Where-Object { $_ -match 'PROBLEM' } | ForEach-Object { Write-Host $_ }
  Stop-Publish 'The new commit has something private in it.'
}
$result | Where-Object { $_ -match '^  look .*your name' } | ForEach-Object { Write-Host $_ -ForegroundColor Yellow }

# --- Show it, and ask

Write-Host "`nReady to publish`n"
Write-Host "  to        $Url, branch $branch"
Write-Host "  as        $Name <$Email>"
Write-Host "  message   $Message"
Write-Host "  files     $count, of which $($changes.Count) are new, changed or deleted:`n"
$kinds = @{ A = 'new'; M = 'changed'; D = 'deleted'; R = 'renamed'; T = 'changed' }
foreach ($change in $changes | Select-Object -First 25) {
  $kind, $file = $change -split "`t", 2
  Write-Host ('            {0,-8} {1}' -f $kinds[$kind.Substring(0, 1)], $file.Replace("`t", ' -> '))
}
if ($changes.Count -gt 25) { Write-Host "            and $($changes.Count - 25) more" }

if ($DryRun) { Write-Host "`nThis was a dry run, so nothing was sent. The commit is in build\publish.`n"; exit 0 }
if ((Read-Host "`nType yes to send it") -ne 'yes') { Stop-Publish 'You did not type yes.' }

git -C $repo push --quiet origin "HEAD:refs/heads/$branch"
if ($LASTEXITCODE) { Stop-Publish 'The server did not accept it.' }
Write-Host "`nPublished. To check what is there now: make publish-check URL=$Url`n" -ForegroundColor Green
