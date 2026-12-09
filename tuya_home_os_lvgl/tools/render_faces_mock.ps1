Add-Type -AssemblyName System.Drawing

# Design mock of four lock faces, rendered from the same tokens as the XML.
$W = 1320; $H = 560
$bmp = New-Object System.Drawing.Bitmap($W, $H)
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.SmoothingMode = 'AntiAlias'
$g.TextRenderingHint = 'AntiAliasGridFit'
$g.Clear([System.Drawing.Color]::FromArgb(255, 20, 20, 25))

function C([string]$hex) {
    $h = $hex.TrimStart('#')
    return [System.Drawing.Color]::FromArgb(255, [Convert]::ToInt32($h.Substring(0,2),16), [Convert]::ToInt32($h.Substring(2,2),16), [Convert]::ToInt32($h.Substring(4,2),16))
}
function Opa([string]$hex, [int]$a) { $c = C $hex; return [System.Drawing.Color]::FromArgb($a, $c.R, $c.G, $c.B) }
function RoundRect($x,$y,$w,$h,$r) {
    $p = New-Object System.Drawing.Drawing2D.GraphicsPath
    $d = $r * 2
    $p.AddArc($x, $y, $d, $d, 180, 90); $p.AddArc($x + $w - $d, $y, $d, $d, 270, 90)
    $p.AddArc($x + $w - $d, $y + $h - $d, $d, $d, 0, 90); $p.AddArc($x, $y + $h - $d, $d, $d, 90, 90)
    $p.CloseFigure(); return $p
}
function Txt($text, $x, $y, $size, $style, $color, $fontName = 'Georgia', $spacing = 0) {
    $f = New-Object System.Drawing.Font($fontName, $size, $style, [System.Drawing.GraphicsUnit]::Pixel)
    $b = New-Object System.Drawing.SolidBrush((C $color))
    if ($spacing -le 0) { $g.DrawString($text, $f, $b, $x, $y) }
    else { $cx = $x; foreach ($ch in $text.ToCharArray()) { $g.DrawString([string]$ch, $f, $b, $cx, $y); $cx += $g.MeasureString([string]$ch, $f).Width + $spacing } }
    $f.Dispose(); $b.Dispose()
}
function Card($x, $y, $fill) {
    $p = RoundRect $x $y 300 220 20
    $br = New-Object System.Drawing.Drawing2D.LinearGradientBrush((New-Object System.Drawing.Rectangle($x,$y,300,220)), (C $fill[0]), (C $fill[1]), 90)
    $g.FillPath($br, $p); $g.DrawPath((New-Object System.Drawing.Pen((Opa '#FFFFFF' 40), 1)), $p)
}

# 1 SOLAR HORIZON ARC
Card 20 20 @('#1D4ED8', '#F97316')
Txt 'SOLAR ARC' 38 38 12 'Regular' '#FFFFFF' 'Consolas' 2
Txt '14:12' 240 38 12 'Regular' '#FFFFFF' 'Consolas'
$g.FillRectangle((New-Object System.Drawing.SolidBrush((Opa '#FFFFFF' 80))), 38, 140, 264, 1)
$g.FillEllipse((New-Object System.Drawing.SolidBrush((C '#FBBF24'))), 236, 126, 26, 26)
Txt 'SOLAR HORIZON' 38 172 26 'Regular' '#FFFFFF'
Txt 'DAYLIGHT • 62%' 38 208 11 'Regular' '#FFF3D6' 'Consolas' 2

# 2 BRAUN METAL DISC
Card 340 20 @('#F8F8FA', '#EDEDF2')
$disc = New-Object System.Drawing.Drawing2D.LinearGradientBrush((New-Object System.Drawing.Rectangle(430,55,120,120)), (C '#F8F8FA'), (C '#9CA3AF'), 90)
$g.FillEllipse($disc, 430, 55, 120, 120)
$g.DrawEllipse((New-Object System.Drawing.Pen((C '#B9BAC4'), 1)), 430, 55, 120, 120)
for ($i = 0; $i -lt 60; $i++) {
    $a = ($i / 60.0) * 2 * [Math]::PI
    $r1 = 52; $r2 = if ($i % 5 -eq 0) { 44 } else { 48 }
    $x1 = 490 + [Math]::Sin($a) * $r1; $y1 = 115 - [Math]::Cos($a) * $r1
    $x2 = 490 + [Math]::Sin($a) * $r2; $y2 = 115 - [Math]::Cos($a) * $r2
    $pen = New-Object System.Drawing.Pen($(if ($i % 5 -eq 0) { C '#6B7280' } else { Opa '#6B7280' 120 }), $(if ($i % 5 -eq 0) { 2 } else { 1 }))
    $g.DrawLine($pen, $x1, $y1, $x2, $y2)
}
$g.FillEllipse((New-Object System.Drawing.SolidBrush((C '#FF6B35'))), 486, 66, 8, 8)
Txt '68%' 466 100 26 'Regular' '#111113'
Txt 'BRAUN • CONICAL' 358 200 11 'Regular' '#91919C' 'Consolas' 2

# 3 RABBIT MASCOT
Card 660 20 @('#0A0B12', '#0A0B12')
$g.FillEllipse((New-Object System.Drawing.SolidBrush((C '#FFFFFF'))), 786, 46, 10, 24)
$g.FillEllipse((New-Object System.Drawing.SolidBrush((C '#FFFFFF'))), 806, 46, 10, 24)
$face = RoundRect 776 82 66 42 18
$g.FillPath((New-Object System.Drawing.SolidBrush((C '#FFFFFF'))), $face)
$g.FillEllipse((New-Object System.Drawing.SolidBrush((C '#111113'))), 794, 98, 6, 10)
$g.FillEllipse((New-Object System.Drawing.SolidBrush((C '#111113'))), 818, 98, 6, 10)
$pill = RoundRect 776 140 66 26 13
$g.FillPath((New-Object System.Drawing.SolidBrush((Opa '#FFFFFF' 40))), $pill)
Txt '14:12' 786 145 13 'Regular' '#FFFFFF' 'Consolas'
Txt 'RABBIT • ONLINE' 690 196 11 'Regular' '#6E82FF' 'Consolas' 2

# 4 SPLIT-FLAP
Card 980 20 @('#F7F7F4', '#F1F1EC')
foreach ($i in 0..1) {
    $x = 1032 + $i * 76
    $card = RoundRect $x 62 66 88 12
    $g.FillPath((New-Object System.Drawing.SolidBrush((C '#0B0B10'))), $card)
    Txt $(if ($i -eq 0) { '14' } else { '12' }) ($x + 14) 88 34 'Bold' '#FFFFFF' 'Consolas'
    $g.FillRectangle((New-Object System.Drawing.SolidBrush((C '#000000'))), $x + 6, 106, 54, 2)
}
Txt 'SPLIT-FLAP' 998 200 11 'Regular' '#91919C' 'Consolas' 2

Txt '14 LOCK FACES  •  tokens from DESIGN_SYSTEM.md  •  feel mock, not an LVGL capture' 20 520 12 'Regular' '#5C5C66' 'Consolas' 1

$out = 'C:\Projects\Tuya-Open-Preview\tuya-os\docs\screenshots\feel_lock_faces.png'
$bmp.Save($out, [System.Drawing.Imaging.ImageFormat]::Png)
$g.Dispose(); $bmp.Dispose()
Write-Output "saved $out"
