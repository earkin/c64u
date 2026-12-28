#Requires -Version 7

# Saves a PNG of the C64 Ultimate's current video output.
# Starts the C64U video stream to this PC, captures one complete frame, then stops the stream.
#
#   .\screenshot.ps1
#   .\screenshot.ps1 -Path shot.png -Scale 1
#
# If the C64U has a network password, put it in the C64U_PASSWORD environment variable.

param(
  [string]$C64u,    # the address, normally from .env
  [string]$Path = (Join-Path $PSScriptRoot "screenshots\c64u-$(Get-Date -Format 'yyyyMMdd-HHmmss').png"),
  [ValidateRange(1, 8)][int]$Scale = 2,
  [int]$Port = 11000,
  [int]$TimeoutSeconds = 5
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'settings.ps1')
if (-not $C64u) { $C64u = Get-C64uAddress }
Add-Type -AssemblyName System.Drawing

$request = @{ Method = 'Put'; TimeoutSec = 8; NoProxy = $true }
if ($env:C64U_PASSWORD) { $request.Headers = @{ 'X-Password' = $env:C64U_PASSWORD } }

# Local address on the route to the C64U. Connecting a UDP socket sends nothing.
$probe = [System.Net.Sockets.UdpClient]::new()
$probe.Connect($C64u, 64)
$localIp = $probe.Client.LocalEndPoint.Address.ToString()
$probe.Dispose()

$local = [System.Net.IPEndPoint]::new([System.Net.IPAddress]::Parse($localIp), $Port)
$udp = [System.Net.Sockets.UdpClient]::new($local)
$udp.Client.ReceiveBufferSize = 4MB
$udp.Client.ReceiveTimeout = 1000

# Packet: 12-byte header (sequence, frame, line, width as uint16; lines per packet, bits per
# pixel as bytes; encoding as uint16), then 4-bit pixels. Bit 15 of line marks the last packet.
$pixels = $null
$received = 0
$started = $false
try {
  $reply = Invoke-RestMethod @request -Uri "http://$C64u/v1/streams/video:start?ip=${localIp}:$Port"
  $started = $true
  if ($reply.errors) { throw "C64U refused to start the stream: $($reply.errors -join '; ')" }

  $sender = [System.Net.IPEndPoint]::new([System.Net.IPAddress]::Any, 0)
  $deadline = (Get-Date).AddSeconds($TimeoutSeconds)
  $frame = -1
  $parts = @{}
  while (-not $pixels -and (Get-Date) -lt $deadline) {
    try { $p = $udp.Receive([ref]$sender) } catch [System.Net.Sockets.SocketException] { continue }
    if ($p.Length -le 12 -or $sender.Address.ToString() -ne $C64u) { continue }
    $received++

    $thisFrame = [BitConverter]::ToUInt16($p, 2)
    $line = [BitConverter]::ToUInt16($p, 4)
    if ($thisFrame -ne $frame) { $frame = $thisFrame; $parts = @{} }
    $parts[$line -band 0x7FFF] = $p

    if ($line -band 0x8000) {
      $width = [BitConverter]::ToUInt16($p, 6)
      $linesPerPacket = $p[8]
      if ($p[9] -ne 4) { throw "Unexpected video format: $($p[9]) bits per pixel" }
      $height = ($line -band 0x7FFF) + $linesPerPacket
      if ($parts.Count * $linesPerPacket -eq $height) {
        $rowBytes = $width / 2
        $pixels = [byte[]]::new($rowBytes * $height)
        foreach ($start in $parts.Keys) {
          [Array]::Copy($parts[$start], 12, $pixels, $start * $rowBytes, $rowBytes * $linesPerPacket)
        }
      }
    }
  }
}
catch [Microsoft.PowerShell.Commands.HttpResponseException] {
  if ([int]$_.Exception.Response.StatusCode -eq 403) { Stop-ForPassword }
  throw
}
finally {
  $udp.Dispose()
  if ($started) {
    try { [void](Invoke-RestMethod @request -Uri "http://$C64u/v1/streams/video:stop") }
    catch { Write-Warning "Could not stop the video stream: $($_.Exception.Message)" }
  }
}

if (-not $pixels) {
  if ($received) { throw "Received $received video packets but no complete frame. Try again." }
  throw "No video arrived on UDP port $Port. Windows Firewall may be blocking it."
}

# The stream puts the left pixel in the low nibble; Windows bitmaps want it in the high nibble.
for ($i = 0; $i -lt $pixels.Length; $i++) {
  $pixels[$i] = (($pixels[$i] -band 0x0F) -shl 4) -bor ($pixels[$i] -shr 4)
}

# Approximate C64 colours. The stream only carries colour numbers 0-15.
$colours = '000000', 'EFEFEF', '8D2F34', '6AD4CD', '9835A4', '4CB442', '2C29B1', 'EFEF5D',
           '984E20', '5B3800', 'D1676D', '4A4A4A', '7B7B7B', '9FEF93', '6D6AEF', 'B2B2B2'

$bitmap = [System.Drawing.Bitmap]::new($width, $height, [System.Drawing.Imaging.PixelFormat]::Format4bppIndexed)
$palette = $bitmap.Palette
for ($i = 0; $i -lt 16; $i++) { $palette.Entries[$i] = [System.Drawing.ColorTranslator]::FromHtml("#$($colours[$i])") }
$bitmap.Palette = $palette

$area = [System.Drawing.Rectangle]::new(0, 0, $width, $height)
$data = $bitmap.LockBits($area, [System.Drawing.Imaging.ImageLockMode]::WriteOnly, $bitmap.PixelFormat)
for ($y = 0; $y -lt $height; $y++) {
  [System.Runtime.InteropServices.Marshal]::Copy($pixels, $y * $rowBytes, [IntPtr]($data.Scan0.ToInt64() + $y * $data.Stride), $rowBytes)
}
$bitmap.UnlockBits($data)

$image = [System.Drawing.Bitmap]::new($width * $Scale, $height * $Scale)
$graphics = [System.Drawing.Graphics]::FromImage($image)
$graphics.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::NearestNeighbor
$graphics.PixelOffsetMode = [System.Drawing.Drawing2D.PixelOffsetMode]::Half
$graphics.DrawImage($bitmap, 0, 0, $width * $Scale, $height * $Scale)

$fullPath = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Path)
[void][IO.Directory]::CreateDirectory((Split-Path $fullPath))
$image.Save($fullPath, [System.Drawing.Imaging.ImageFormat]::Png)
$graphics.Dispose(); $image.Dispose(); $bitmap.Dispose()

"Saved $fullPath ($($width)x$height, scaled ${Scale}x)"
