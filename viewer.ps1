#Requires -Version 7

# Shows the C64 Ultimate's screen live in a window. Video only, no sound.
# Starts the C64U video stream to this PC, and stops it when the window is closed.
#
#   pwsh -File .\viewer.ps1
#   pwsh -File .\viewer.ps1 -Scale 4
#
# Scale is the size the window opens at: 1 is 384 x 272, the size of the C64's picture. If the
# window would not fit on the screen, it opens at the largest scale that does.
#
# Keys: F11 full screen, Esc leave full screen, S save a screenshot in screenshots\
#
# If the C64U has a network password, put it in the C64U_PASSWORD environment variable.

param(
  [string]$C64u,    # the address, normally from .env
  [ValidateRange(1, 8)][int]$Scale = 5,
  [int]$Port = 11000
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'settings.ps1')
if (-not $C64u) { $C64u = Get-C64uAddress }
Add-Type -AssemblyName System.Windows.Forms, System.Drawing

if (-not ('C64Viewer' -as [type])) {
  $references = 'System.Windows.Forms', 'System.Windows.Forms.Primitives', 'System.Drawing.Common',
                'System.Drawing.Primitives', 'System.ComponentModel.Primitives', 'System.Collections',
                'System.Net.Primitives', 'System.Net.Sockets', 'System.Threading', 'System.Threading.Thread',
                'System.Runtime.InteropServices', 'Microsoft.Win32.Primitives'
  # Newer .NET versions split parts of Windows Forms into private assemblies. Add the ones this version has.
  $references += [System.Drawing.Bitmap], [System.Windows.Forms.Form] |
    ForEach-Object { $_.Assembly.GetReferencedAssemblies() } |
    Where-Object Name -like 'System.Private.Windows*' |
    ForEach-Object { [System.Reflection.Assembly]::Load($_).Location } |
    Select-Object -Unique
  Add-Type -ReferencedAssemblies $references -TypeDefinition @'
using System;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.IO;
using System.Net;
using System.Net.Sockets;
using System.Runtime.InteropServices;
using System.Threading;
using System.Windows.Forms;

public class C64Viewer : Form
{
    const int HeaderSize = 12;
    const int MaxLines = 512;
    const int NoVideoAfterMs = 2000;

    // Approximate C64 colours. The stream only carries colour numbers 0-15.
    static readonly int[] Palette = {
        0x000000, 0xEFEFEF, 0x8D2F34, 0x6AD4CD, 0x9835A4, 0x4CB442, 0x2C29B1, 0xEFEF5D,
        0x984E20, 0x5B3800, 0xD1676D, 0x4A4A4A, 0x7B7B7B, 0x9FEF93, 0x6D6AEF, 0xB2B2B2
    };

    readonly IPAddress source;
    readonly string screenshotFolder;
    readonly Socket socket;
    readonly System.Windows.Forms.Timer timer = new System.Windows.Forms.Timer();
    readonly object pictureLock = new object();

    Bitmap picture;            // guarded by pictureLock
    volatile bool closing;
    int paintPending;
    long lastFrameTick;
    int framesShown;
    int framesLost;
    int framesAtLastTick;
    string notice;
    long noticeUntil;
    Rectangle windowedBounds;
    FormWindowState windowedState;

    public int FramesShown { get { return framesShown; } }
    public int FramesLost { get { return framesLost; } }

    public C64Viewer(string c64uAddress, string localAddress, int port, string screenshotFolder, int scale)
    {
        source = IPAddress.Parse(c64uAddress);
        this.screenshotFolder = screenshotFolder;

        socket = new Socket(AddressFamily.InterNetwork, SocketType.Dgram, ProtocolType.Udp);
        socket.ReceiveBufferSize = 4 * 1024 * 1024;
        socket.ReceiveTimeout = 500;
        socket.Bind(new IPEndPoint(IPAddress.Parse(localAddress), port));

        Text = "C64 Ultimate";
        BackColor = Color.Black;
        ForeColor = Color.Gainsboro;
        MinimumSize = new Size(320, 240);
        // CenterScreen uses the screen the mouse is on, so check the size against that one.
        var area = Screen.FromPoint(MousePosition).WorkingArea;
        ClientSize = new Size(384 * scale, 272 * scale);
        while (scale > 1 && (Width > area.Width || Height > area.Height))
        {
            scale--;
            ClientSize = new Size(384 * scale, 272 * scale);
        }
        StartPosition = FormStartPosition.CenterScreen;
        DoubleBuffered = true;
        ResizeRedraw = true;

        timer.Interval = 1000;
        timer.Tick += delegate { UpdateTitle(); };
    }

    protected override void OnShown(EventArgs e)
    {
        base.OnShown(e);
        timer.Start();
        var receiver = new Thread(ReceiveLoop);
        receiver.IsBackground = true;
        receiver.Start();
    }

    protected override void Dispose(bool disposing)
    {
        closing = true;
        if (disposing)
        {
            timer.Dispose();
            socket.Dispose();
        }
        base.Dispose(disposing);
    }

    // Packet: 12-byte header (sequence, frame, line, width as uint16; lines per packet, bits per
    // pixel as bytes; encoding as uint16), then 4-bit pixels, left pixel in the low nibble.
    // Bit 15 of line marks the last packet of a frame.
    void ReceiveLoop()
    {
        var packet = new byte[2048];
        int[] pixels = null;
        int bufferWidth = 0, frame = -1, linesReceived = 0;
        bool frameDone = true;
        EndPoint from = new IPEndPoint(IPAddress.Any, 0);

        while (!closing)
        {
            int length;
            try { length = socket.ReceiveFrom(packet, ref from); }
            catch (ObjectDisposedException) { return; }
            catch (SocketException ex)
            {
                if (ex.SocketErrorCode == SocketError.TimedOut || ex.SocketErrorCode == SocketError.MessageSize ||
                    ex.SocketErrorCode == SocketError.ConnectionReset) continue;
                return;
            }

            if (length <= HeaderSize || !((IPEndPoint)from).Address.Equals(source)) continue;

            int thisFrame = BitConverter.ToUInt16(packet, 2);
            int lineField = BitConverter.ToUInt16(packet, 4);
            int width = BitConverter.ToUInt16(packet, 6);
            int lines = packet[8];
            int line = lineField & 0x7FFF;
            if (packet[9] != 4 || width == 0 || width % 2 != 0 || lines == 0) continue;
            if (length != HeaderSize + width / 2 * lines || line + lines > MaxLines) continue;

            if (width != bufferWidth)
            {
                pixels = new int[width * MaxLines];
                bufferWidth = width;
                frame = -1;
                frameDone = true;
            }
            if (thisFrame != frame)
            {
                if (!frameDone) framesLost++;
                frameDone = frame == -1;   // the first frame may arrive half-way through
                frame = thisFrame;
                linesReceived = 0;
            }

            int target = line * width;
            for (int i = HeaderSize; i < length; i++)
            {
                pixels[target++] = Palette[packet[i] & 0x0F];
                pixels[target++] = Palette[packet[i] >> 4];
            }
            linesReceived += lines;

            if ((lineField & 0x8000) != 0 && linesReceived == line + lines)
            {
                frameDone = true;
                ShowFrame(pixels, width, line + lines);
            }
        }
    }

    void ShowFrame(int[] pixels, int width, int height)
    {
        lock (pictureLock)
        {
            if (picture == null || picture.Width != width || picture.Height != height)
            {
                if (picture != null) picture.Dispose();
                picture = new Bitmap(width, height, PixelFormat.Format32bppRgb);
            }
            var data = picture.LockBits(new Rectangle(0, 0, width, height), ImageLockMode.WriteOnly, picture.PixelFormat);
            for (int y = 0; y < height; y++)
                Marshal.Copy(pixels, y * width, IntPtr.Add(data.Scan0, y * data.Stride), width);
            picture.UnlockBits(data);
        }
        framesShown++;
        Interlocked.Exchange(ref lastFrameTick, Environment.TickCount64);

        // Skip the repaint request if one is already waiting, so a slow window can't build a backlog.
        if (Interlocked.Exchange(ref paintPending, 1) == 0)
        {
            try { BeginInvoke(new Action(Invalidate)); }
            catch (InvalidOperationException) { }   // the window is closing
        }
    }

    bool HasVideo
    {
        get
        {
            long last = Interlocked.Read(ref lastFrameTick);
            return last != 0 && Environment.TickCount64 - last < NoVideoAfterMs;
        }
    }

    protected override void OnPaint(PaintEventArgs e)
    {
        Interlocked.Exchange(ref paintPending, 0);
        if (!HasVideo)
        {
            using (var brush = new SolidBrush(ForeColor))
            using (var centred = new StringFormat { Alignment = StringAlignment.Center, LineAlignment = StringAlignment.Center })
                e.Graphics.DrawString("No video from " + source + "\n\nWaiting for the stream...", Font, brush, (RectangleF)ClientRectangle, centred);
            return;
        }
        lock (pictureLock)
        {
            float scale = Math.Min((float)ClientSize.Width / picture.Width, (float)ClientSize.Height / picture.Height);
            float w = picture.Width * scale, h = picture.Height * scale;
            e.Graphics.InterpolationMode = InterpolationMode.NearestNeighbor;
            e.Graphics.PixelOffsetMode = PixelOffsetMode.Half;
            e.Graphics.DrawImage(picture, (ClientSize.Width - w) / 2, (ClientSize.Height - h) / 2, w, h);
        }
    }

    void UpdateTitle()
    {
        int fps = framesShown - framesAtLastTick;
        framesAtLastTick = framesShown;
        if (Environment.TickCount64 < noticeUntil) Text = "C64 Ultimate - " + notice;
        else if (HasVideo) Text = "C64 Ultimate - " + fps + " fps";
        else { Text = "C64 Ultimate - no video"; Invalidate(); }
    }

    protected override void OnKeyDown(KeyEventArgs e)
    {
        if (e.KeyCode == Keys.F11 || (e.KeyCode == Keys.Escape && FormBorderStyle == FormBorderStyle.None)) ToggleFullScreen();
        else if (e.KeyCode == Keys.S) SaveScreenshot();
        base.OnKeyDown(e);
    }

    public void ToggleFullScreen()
    {
        if (FormBorderStyle != FormBorderStyle.None)
        {
            var screen = Screen.FromControl(this).Bounds;
            windowedState = WindowState;
            windowedBounds = windowedState == FormWindowState.Normal ? Bounds : RestoreBounds;
            WindowState = FormWindowState.Normal;
            FormBorderStyle = FormBorderStyle.None;
            Bounds = screen;
        }
        else
        {
            FormBorderStyle = FormBorderStyle.Sizable;
            Bounds = windowedBounds;
            WindowState = windowedState;
        }
    }

    public void SaveScreenshot()
    {
        try
        {
            string path = Path.Combine(screenshotFolder, "c64u-" + DateTime.Now.ToString("yyyyMMdd-HHmmss") + ".png");
            lock (pictureLock)
            {
                if (picture == null) return;
                Directory.CreateDirectory(screenshotFolder);
                using (var image = new Bitmap(picture.Width * 2, picture.Height * 2))
                using (var graphics = Graphics.FromImage(image))
                {
                    graphics.InterpolationMode = InterpolationMode.NearestNeighbor;
                    graphics.PixelOffsetMode = PixelOffsetMode.Half;
                    graphics.DrawImage(picture, 0, 0, image.Width, image.Height);
                    image.Save(path, ImageFormat.Png);
                }
            }
            notice = "saved " + Path.GetFileName(path);
        }
        catch (Exception ex) { notice = "screenshot failed: " + ex.Message; }
        noticeUntil = Environment.TickCount64 + 3000;
        Text = "C64 Ultimate - " + notice;
    }
}
'@
}

$request = @{ Method = 'Put'; TimeoutSec = 8; NoProxy = $true }
if ($env:C64U_PASSWORD) { $request.Headers = @{ 'X-Password' = $env:C64U_PASSWORD } }

# Local address on the route to the C64U. Connecting a UDP socket sends nothing.
$probe = [System.Net.Sockets.UdpClient]::new()
$probe.Connect($C64u, 64)
$localIp = $probe.Client.LocalEndPoint.Address.ToString()
$probe.Dispose()

[void][System.Windows.Forms.Application]::SetHighDpiMode('PerMonitorV2')
[System.Windows.Forms.Application]::EnableVisualStyles()

try { $viewer = [C64Viewer]::new($C64u, $localIp, $Port, (Join-Path $PSScriptRoot 'screenshots'), $Scale) }
catch { throw "Could not listen on UDP port $Port. Is another viewer already open? $($_.Exception.GetBaseException().Message)" }

$started = $false
try {
  $reply = Invoke-RestMethod @request -Uri "http://$C64u/v1/streams/video:start?ip=${localIp}:$Port"
  $started = $true
  if ($reply.errors) { throw "C64U refused to start the stream: $($reply.errors -join '; ')" }
  [System.Windows.Forms.Application]::Run($viewer)
}
catch [Microsoft.PowerShell.Commands.HttpResponseException] {
  if ([int]$_.Exception.Response.StatusCode -eq 403) { Stop-ForPassword }
  throw
}
finally {
  $viewer.Dispose()
  if ($started) {
    try { [void](Invoke-RestMethod @request -Uri "http://$C64u/v1/streams/video:stop") }
    catch { Write-Warning "Could not stop the video stream: $($_.Exception.Message)" }
  }
}
