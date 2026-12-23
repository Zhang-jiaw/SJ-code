$gbk = [System.Text.Encoding]::GetEncoding('GBK')
$txt = $gbk.GetString([System.IO.File]::ReadAllBytes('D:\SJ\HW16\_verify\my-b4.txt'))
$lines = $txt -split "`r?`n"
$n = 0
$bad = @()
foreach ($l in $lines) {
    if ($l -notmatch '实际为：') { continue }
    $act = ($l -split '实际为：', 2)[1]
    $exp = $null
    if ($l -match '应该是(.*?)[，,、 ]*实际为') { $exp = $Matches[1] }
    elseif ($l -match '应为(.*?)[，,、 ]*实际为') { $exp = $Matches[1] }
    if ($null -eq $exp) { continue }
    $n++
    $e = $exp.Trim().TrimEnd('，','。','：',' ')
    $a = $act.Trim()
    $en = $e -replace '(\d{4})\.(\d{1,2})\.(\d{1,2})', '$1年$2月$3日'
    $en = $en -replace '\.(\d{1,2}),1', '.$1.1'
    $en = $en -replace '，', ','
    $en = $en.Trim()
    $an = $a -replace '(\d{4})\.(\d{1,2})\.(\d{1,2})', '$1年$2月$3日'
    $an = $an -replace '\.(\d{1,2}),1', '.$1.1'
    $an = $an -replace '，', ','
    $an = $an.Trim()
    if ($en -ne $an) {
        if ($an.StartsWith($en) -and $an.Substring($en.Length) -match '应该是|应为|实际为') {
            # show()不带换行导致下一行断言拼入，视为通过
        } else {
            $bad += "EXP=[$e]->[$en]  ACT=[$a]->[$an]"
        }
    }
}
Write-Output "total=$n mismatch=$($bad.Count)"
$bad | Select-Object -First 20
