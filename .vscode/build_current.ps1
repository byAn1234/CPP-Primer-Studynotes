<#
  build_current.ps1 —— 用 VS2026 的 MSVC 编译器(cl.exe)编译当前 C++ 学习文件
  用法:
    powershell -File build_current.ps1 -Src "路径\xx.cpp"            # 仅编译
    powershell -File build_current.ps1 -Src "路径\xx.cpp" -Run yes   # 编译后弹出独立控制台窗口运行

  注意: 标准 C++ 规定程序入口必须是 main。
        运行前请把你文件里的 main1 改成 main, 否则链接阶段会报
        LNK2019 无法解析的外部符号 main (这是标准 C++ 的预期行为)。
#>
param(
    [Parameter(Mandatory = $true)][string]$Src,
    [string]$Run = 'no'
)

$ErrorActionPreference = 'Stop'
# 允许传入相对路径(例如 "12.动态内存.cpp")：先转成绝对路径，
# 否则 Split-Path -Parent 会得到空字符串，下面 Join-Path 就会报
# "Cannot bind argument to parameter 'Path' because it is an empty string"
$Src = (Resolve-Path -LiteralPath $Src).ProviderPath
$vcvars = 'D:\VS2026\VC\Auxiliary\Build\vcvars64.bat'
$dir      = Split-Path -Parent $Src
$buildDir = Join-Path $dir 'build'   # 编译产物统一放 build/ 子目录, 保持源码目录整洁
$base     = [System.IO.Path]::GetFileNameWithoutExtension($Src)
$obj      = Join-Path $buildDir ($base + '.obj')
$exe      = Join-Path $buildDir ($base + '.exe')
$pdb      = Join-Path $buildDir ($base + '.pdb')
New-Item -ItemType Directory -Path $buildDir -Force | Out-Null

Write-Host "==> Build: $Src"

# 源文件是 UTF-8(BOM), 用 /utf-8 明确告诉编译器, 中文字符串按 UTF-8 编译
# /Zi 生成 PDB 调试信息, 这样 VSCode 里 F5 才能打断点调试
$cmd = 'call "' + $vcvars + '" >nul && cl /nologo /EHsc /std:c++20 /utf-8 /Zi ' +
       ' "/Fo' + $obj + '" "/Fe' + $exe + '" "/Fd' + $pdb + '" "' + $Src + '"'
cmd /c $cmd
if ($LASTEXITCODE -ne 0) {
    Write-Host '==> BUILD FAILED. 提示: 标准 C++ 要求入口为 main, 若函数名是 main1 请先改为 main' -ForegroundColor Red
    exit $LASTEXITCODE
}
Write-Host '==> BUILD OK' -ForegroundColor Green

if ($Run -eq 'yes' -and (Test-Path $exe)) {
    Write-Host '==> Run:' -ForegroundColor Cyan
    # ---- 中文乱码的关键修复 ----
    # 源文件是 UTF-8 + 编译用 /utf-8, 所以程序打印出来的是 UTF-8 字节;
    # 而 Windows 中文系统的控制台默认代码页是 936(GBK), 会把这串 UTF-8 字节
    # 当成 GBK 去解释, 于是出现乱码。
    # 解决: 运行时把控制台代码页切成 65001(UTF-8), 两边一致就不乱码了。
    # (注意: PowerShell 5.1 里只写 [Console]::OutputEncoding 并不会真正改变
    #  控制台代码页, 必须显式执行 chcp 65001, 这是常见误区)
    chcp 65001 | Out-Null
    [Console]::OutputEncoding = [System.Text.Encoding]::UTF8
    # 直接在 VSCode 集成终端里运行, 输出留在终端中不会闪退, 无需任何暂停技巧
    & $exe
}
