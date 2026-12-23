$ErrorActionPreference = 'Continue'
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$gbk = [System.Text.Encoding]::GetEncoding('GBK')
$v  = 'D:\SJ\HW16\_verify'
$hw = 'D:\SJ\HW16'
$vcvars = 'C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat'
$g = 'C:\Users\HP\Desktop\RedPanda-CPP-3\RedPanda-CPP\mingw64\bin\g++.exe'
$gbin = 'C:\Users\HP\Desktop\RedPanda-CPP-3\RedPanda-CPP\mingw64\bin'

# ---------- 准备友元变体独立构建目录 ----------
$fb = Join-Path $v 'friendbuild'
New-Item -ItemType Directory -Force -Path $fb | Out-Null
Copy-Item "$hw\16-b2-1.cpp" "$fb\16-b2-1.cpp" -Force
$fh = $gbk.GetString([System.IO.File]::ReadAllBytes((Join-Path $v '16-b2-1-friend.h')))
$fh = $fh -replace '#define\s+OPERATOR_IS_MENBER_FUNCTION\s+\d+', '#define OPERATOR_IS_MENBER_FUNCTION		0'
[System.IO.File]::WriteAllText((Join-Path $fb '16-b2-1.h'), $fh, $gbk)
Write-Output ('friend macro check: ' + (Select-String -Path "$fb\16-b2-1.h" -Pattern 'OPERATOR_IS_MENBER_FUNCTION\s+\d').Matches.Value)
Write-Output ('member macro check: ' + (Select-String -Path "$hw\16-b2-1.h" -Pattern 'OPERATOR_IS_MENBER_FUNCTION\s+\d').Matches.Value)

# ---------- MSVC 构建 ----------
$cmds = @(
  "cl /nologo /EHsc /W4 /std:c++17 /source-charset:.936 /execution-charset:.936 /Fe:b2-1-m.exe /I $hw $hw\16-b2-1.cpp 1>cl-b2-1m.log 2>&1",
  "cl /nologo /EHsc /W4 /std:c++17 /source-charset:.936 /execution-charset:.936 /Fe:b2-1-f.exe $fb\16-b2-1.cpp 1>cl-b2-1f.log 2>&1",
  "cl /nologo /EHsc /W4 /std:c++17 /source-charset:.936 /execution-charset:.936 /Fe:b2-2.exe /I $hw $hw\16-b2-2.cpp 1>cl-b2-2.log 2>&1",
  "cl /nologo /EHsc /W4 /std:c++17 /source-charset:.936 /execution-charset:.936 /Fe:b3-1.exe $hw\16-b3-1.cpp 1>cl-b3-1.log 2>&1",
  "cl /nologo /EHsc /W4 /std:c++17 /source-charset:.936 /execution-charset:.936 /Fe:b3-2.exe $hw\16-b3-2.cpp 1>cl-b3-2.log 2>&1",
  "cl /nologo /EHsc /W4 /std:c++17 /source-charset:.936 /execution-charset:.936 /Fe:b4.exe /I $hw $v\16-b4-main-nokeys.cpp $hw\16-b4.cpp 1>cl-b4.log 2>&1"
)
$clLogs = @('cl-b2-1m.log','cl-b2-1f.log','cl-b2-2.log','cl-b3-1.log','cl-b3-2.log','cl-b4.log')
$all = "call `"$vcvars`" >nul && cd /d $v && " + ($cmds -join ' && ')
cmd /c $all
Write-Output "MSVC batch exit: $LASTEXITCODE"
foreach ($L in $clLogs) {
    $t = [System.IO.File]::ReadAllText((Join-Path $v $L))
    $w = ([regex]::Matches($t, ': warning ')).Count
    $e = ([regex]::Matches($t, ': (fatal )?error ')).Count
    Write-Output "$L : errors=$e warnings=$w"
}

# ---------- MinGW 构建 ----------
$gcmds = @(
  @('-I', $hw, "$hw\16-b2-1.cpp"),
  @($fb + '\16-b2-1.cpp'),
  @('-I', $hw, "$hw\16-b2-2.cpp"),
  @("$hw\16-b3-1.cpp"),
  @("$hw\16-b3-2.cpp"),
  @('-I', $hw, "$v\16-b4-main-nokeys.cpp", "$hw\16-b4.cpp")
)
$gouts = @('g-b2-1m.exe','g-b2-1f.exe','g-b2-2.exe','g-b3-1.exe','g-b3-2.exe','g-b4.exe')
$gflags = @('-Wall','-Wextra','-finput-charset=GBK','-fexec-charset=GBK','-std=c++17')
for ($i = 0; $i -lt $gcmds.Count; $i++) {
    $o = & $g @gflags @($gcmds[$i]) -o (Join-Path $v $gouts[$i]) 2>&1
    $code = $LASTEXITCODE
    $warn = @($o | Where-Object { $_ -match 'warning' }).Count
    Write-Output "$($gouts[$i]) : exit=$code gcc-warnings=$warn"
}

# ---------- 运行与比对 ----------
function Bytes-Same($a, $b) {
    $A = [System.IO.File]::ReadAllBytes($a)
    $B = [System.IO.File]::ReadAllBytes($b)
    if ($A.Length -ne $B.Length) { return $false }
    for ($i = 0; $i -lt $A.Length; $i++) { if ($A[$i] -ne $B[$i]) { return $false } }
    return $true
}

Set-Location $v
# ref 输出重建
cmd /c "type in-b2.txt | ref-b2-1.exe 1> ref-b2-1.txt 2>&1"
cmd /c "type in-b22.txt | ref-b2-2.exe 1> ref-b2-2.txt 2>&1"
cmd /c "ref-b3.exe 1> ref-b3.txt 2>&1"
# MSVC 输出
cmd /c "type in-b2.txt | b2-1-m.exe 1> my-b2-1m.txt 2>&1"
cmd /c "type in-b2.txt | b2-1-f.exe 1> my-b2-1f.txt 2>&1"
cmd /c "type in-b22.txt | b2-2.exe 1> my-b2-2.txt 2>&1"
cmd /c "b3-1.exe 1> my-b3-1.txt 2>&1"
cmd /c "b3-2.exe 1> my-b3-2.txt 2>&1"
cmd /c "b4.exe < in-b4.txt 1> my-b4.txt 2>&1"
# MinGW 输出
$env:PATH = "$gbin;$env:PATH"
cmd /c "type in-b2.txt | g-b2-1m.exe 1> g-my-b2-1m.txt 2>&1"
cmd /c "type in-b2.txt | g-b2-1f.exe 1> g-my-b2-1f.txt 2>&1"
cmd /c "type in-b22.txt | g-b2-2.exe 1> g-my-b2-2.txt 2>&1"
cmd /c "g-b3-1.exe 1> g-my-b3-1.txt 2>&1"
cmd /c "g-b3-2.exe 1> g-my-b3-2.txt 2>&1"
cmd /c "g-b4.exe < in-b4.txt 1> g-my-b4.txt 2>&1"

$pairs = @(
  @('my-b2-1m.txt', 'ref-b2-1.txt'), @('my-b2-1f.txt', 'ref-b2-1.txt'),
  @('my-b2-2.txt',  'ref-b2-2.txt'),
  @('my-b3-1.txt',  'ref-b3.txt'),   @('my-b3-2.txt',  'ref-b3.txt'),
  @('g-my-b2-1m.txt','ref-b2-1.txt'), @('g-my-b2-1f.txt','ref-b2-1.txt'),
  @('g-my-b2-2.txt', 'ref-b2-2.txt'),
  @('g-my-b3-1.txt', 'ref-b3.txt'),  @('g-my-b3-2.txt', 'ref-b3.txt')
)
$allok = $true
foreach ($p in $pairs) {
    $ok = Bytes-Same (Join-Path $v $p[0]) (Join-Path $v $p[1])
    Write-Output "$($p[0]) vs $($p[1]) : $ok"
    if (-not $ok) { $allok = $false }
}
# b4：MSVC vs MinGW 一致性 + 断言校验
$ok = Bytes-Same (Join-Path $v 'my-b4.txt') (Join-Path $v 'g-my-b4.txt')
Write-Output "my-b4.txt vs g-my-b4.txt : $ok"
if (-not $ok) { $allok = $false }
& (Join-Path $v 'check-b4.ps1')
Write-Output "ALL_COMPARE_OK: $allok"
