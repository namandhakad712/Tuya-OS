Add-Type -AssemblyName System.Drawing

# "Feel" mock of the two most important moments: home (clock + rail) and the
# Control Center. This is a design mock rendered from the same tokens, NOT an
# LVGL screenshot — the editor is the source of truth for pixels.
$W = 760; $H = 520
$bmp = New-Object System.Drawing.Bitmap($W, $H)
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.SmoothingMode = 'AntiAlias'
$g.TextRenderingHint = 'AntiAliasGridFit'

function C([string]$hex) {
    $h = $hex.TrimStart('#')
    return [System.Drawing.Color]::FromArgb(255,
        [Convert]::ToInt32($h.Substring(0,2),16),
        [Convert]::ToInt32($h.Substring(2,2),16),
        [Convert]::ToInt32($h.Substring(4,2),16))
}
function Opa([string]$hex, [int]$a) {
    $c = C $hex
    return [System.Drawing.Color]::FromArgb($a, $c.R, $c.G, $c.B)
}
function RoundRect($x,$y,$w,$h,$r) {
    $p = New-Object System.Drawing.Drawing2D.GraphicsPath
    $d = $r * 2
    $p.AddArc($x, $y, $d, $d, 180, 90)
    $p.AddArc($x + $w - $d, $y, $d, $d, 270, 90)
    $p.AddArc($x + $w - $d, $y + $h - $d, $d, $d, 0, 90)
    $p.AddArc($x, $y + $h - $d, $d, $d, 90, 90)
    $p.CloseFigure()
    return $p
}
function Panel($x, $y, $bg) {
    $g.FillRectangle((New-Object System.Drawing.SolidBrush((C $bg))), $x, $y, 320, 480)
}
function Txt($text, $x, $y, $size, $style, $color, $fontName = 'Georgia', $spacing = 0) {
    $f = New-Object System.Drawing.Font($fontName, $size, $style, [System.Drawing.GraphicsUnit]::Pixel)
    $b = New-Object System.Drawing.SolidBrush((C $color))
    if ($spacing -le 0) {
        $g.DrawString($text, $f, $b, $x, $y)
    } else {
        $cx = $x
        foreach ($ch in $text.ToCharArray()) {
            $g.DrawString([string]$ch, $f, $b, $cx, $y)
            $cx += $g.MeasureString([string]$ch, $f).Width + $spacing
        }
    }
    $f.Dispose(); $b.Dispose()
}
function Dot($x, $y, $r, $color) {
    $b = New-Object System.Drawing.SolidBrush((C $color))
    $g.FillEllipse($b, $x - $r, $y - $r, $r * 2, $r * 2)
    $b.Dispose()
}

# page background
$g.Clear((C '#141419'))

# ============ PANEL 1: HOME ============
$ox = 20; $oy = 20
Panel $ox $oy '#050507'

# clock block
Txt 'TUE 09 DEC' ($ox + 22) ($oy + 54) 13 'Regular' '#6E82FF' 'Consolas' 2
Txt '10' ($ox + 16) ($oy + 92) 150 'Regular' '#F5F5F7'
Dot ($ox + 124) ($oy + 236) 5 '#294BFF'
Txt '23' ($ox + 16) ($oy + 250) 150 'Regular' '#F5F5F7'
Txt 'PM' ($ox + 24) ($oy + 402) 13 'Regular' '#8A8A96' 'Consolas' 3
Txt 'T5-AI  •  480MHz' ($ox + 22) ($oy + 440) 12 'Regular' '#5C5C66' 'Consolas' 1

# right rail
$railX = $ox + 242
$items = @(@('BW','Browser','#294BFF'), @('TM','Timer','#FF6B35'), @('RF','Radar','#10B981'), @('LED','LED','#B47B2B'))
$yy = $oy + 120
foreach ($it in $items) {
    $path = RoundRect $railX $yy 56 56 16
    $g.FillPath((New-Object System.Drawing.SolidBrush((Opa '#FFFFFF' 14))), $path)
    $pen = New-Object System.Drawing.Pen((Opa $it[2] 210), 2)
    $g.DrawPath($pen, $path)
    Txt $it[0] ($railX + 14) ($yy + 18) 15 'Bold' $it[2] 'Consolas'
    Txt $it[1] ($railX + 8) ($yy + 60) 10 'Regular' '#8A8A96' 'Consolas'
    $yy += 74
}
for ($i = 0; $i -lt 4; $i++) {
    if ($i -eq 0) { $g.FillRectangle((New-Object System.Drawing.SolidBrush((C '#294BFF'))), ($railX + 12 + $i * 9), ($oy + 430), 14, 4) }
    else { $g.FillRectangle((New-Object System.Drawing.SolidBrush((C '#2A2A32'))), ($railX + 12 + $i * 9), ($oy + 430), 5, 4) }
}

# ============ PANEL 2: CONTROL CENTER ============
$ox2 = 420
Panel $ox2 $oy '#050507'
# dither backdrop
for ($yy2 = 0; $yy2 -lt 480; $yy2 += 9) {
    for ($xx2 = 0; $xx2 -lt 320; $xx2 += 9) {
        $wave = [Math]::Sin(($xx2 + $yy2) / 46.0)
        $a = [int](14 + 26 * ($wave + 1) / 2)
        $b2 = New-Object System.Drawing.SolidBrush((Opa '#6E82FF' $a))
        $g.FillRectangle($b2, ($ox2 + $xx2), ($oy + $yy2), 4, 4)
        $b2.Dispose()
    }
}
$g.FillRectangle((New-Object System.Drawing.SolidBrush((Opa '#000000' 110))), $ox2, $oy, 320, 480)
Txt 'CONTROL CENTER' ($ox2 + 18) ($oy + 26) 12 'Regular' '#F5F5F7' 'Consolas' 2
$close = RoundRect ($ox2 + 240) ($oy + 20) 60 24 12
$g.FillPath((New-Object System.Drawing.SolidBrush((C '#111113'))), $close)
Txt 'Close' ($ox2 + 252) ($oy + 26) 11 'Regular' '#F5F5F7' 'Consolas'

# glass cards
$cardY = $oy + 76
foreach ($card in @(@('DISPLAY','BRIGHTNESS',72), @('AUDIO','VOLUME',54))) {
    $path = RoundRect ($ox2 + 14) $cardY 292 96 16
    $g.FillPath((New-Object System.Drawing.SolidBrush((Opa '#FFFFFF' 26))), $path)
    $pen2 = New-Object System.Drawing.Pen((Opa '#FFFFFF' 60), 1)
    $g.DrawPath($pen2, $path)
    Txt $card[0] ($ox2 + 28) ($cardY + 12) 10 'Regular' '#FFFFFF' 'Consolas' 2
    Txt $card[1] ($ox2 + 28) ($cardY + 32) 12 'Regular' '#EDEDF2' 'Consolas' 1
    $track = RoundRect ($ox2 + 28) ($cardY + 62) 236 8 4
    $g.FillPath((New-Object System.Drawing.SolidBrush((Opa '#FFFFFF' 45))), $track)
    $fill = RoundRect ($ox2 + 28) ($cardY + 62) ([int](236 * $card[2] / 100)) 8 4
    $g.FillPath((New-Object System.Drawing.SolidBrush((C '#294BFF'))), $fill)
    Dot ($ox2 + 28 + 236 * $card[2] / 100) ($cardY + 66) 7 '#FFFFFF'
    $cardY += 108
}

# toggle card
$path = RoundRect ($ox2 + 14) $cardY 292 56 16
$g.FillPath((New-Object System.Drawing.SolidBrush((Opa '#FFFFFF' 26))), $path)
$g.DrawPath((New-Object System.Drawing.Pen((Opa '#FFFFFF' 60), 1)), $path)
Txt 'Obsidian Dark' ($ox2 + 28) ($cardY + 20) 13 'Regular' '#FFFFFF' 'Consolas'
Txt 'ON' ($ox2 + 178) ($cardY + 22) 11 'Regular' '#34D399' 'Consolas' 1
$pill = RoundRect ($ox2 + 212) ($cardY + 15) 48 26 13
$g.FillPath((New-Object System.Drawing.SolidBrush((C '#10B981'))), $pill)
Dot ($ox2 + 246) ($cardY + 28) 9 '#FFFFFF'

# footer pills
$by = $oy + 404
$bx = $ox2 + 14
foreach ($p in @(@('Smart Stand','#294BFF'), @('Lock','#111113'))) {
    $path = RoundRect $bx $by 140 34 17
    $g.FillPath((New-Object System.Drawing.SolidBrush((C $p[1]))), $path)
    Txt $p[0] ($bx + 20) ($by + 10) 12 'Regular' '#FFFFFF' 'Consolas'
    $bx += 152
}

# caption
Txt 'feel mock  •  tokens from DESIGN_SYSTEM.md  •  not an LVGL capture' 20 494 11 'Regular' '#5C5C66' 'Consolas' 1

$out = 'C:\Projects\Tuya-Open-Preview\tuya-os\docs\screenshots\feel_home_control_center.png'
$bmp.Save($out, [System.Drawing.Imaging.ImageFormat]::Png)
$g.Dispose(); $bmp.Dispose()
Write-Output "saved $out"
