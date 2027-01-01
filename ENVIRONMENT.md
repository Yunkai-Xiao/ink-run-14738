# 环境及复现

Windows x64、Direct3D 11，推荐 1280 × 720 或更大。使用 UE 5.9.0（61469031）、Visual Studio 2022 Build Tools，MSVC 14.44.35226，Windows SDK 10.0.26100.0，引擎自带 .NET 10。安装 C++ 工具及 .NET Framework SDK。本机为构建进程设置 UE_SDKS_ROOT，使 UBT 找到 HostWin64/Win64/Windows Kits/NETFXSDK/4.6.2 下的头文件与库。通常由已注册的 SDK 提供，无需修改系统环境。

## 单机运行

先完整解压 InkRun-Win64.zip 到可写目录，读 PLAYER-TERMS.txt，双击 Windows/InkRun.exe。需要 VC++ x64 运行库，无需安装 UE 编辑器。Windows 包为未签名的本机 Shipping 构建，不要求登录。Esc 退出。以下命令在解压根目录执行。输出在 test-output 下的独立目录。自动回放以游戏内输入驱动，不移动桌面鼠标。

~~~powershell
powershell.exe -NoProfile -File .\Walk.ps1
powershell.exe -NoProfile -File .\Walk.ps1 -Fast -Compact
~~~

## 从源码建立

在短且可写的目录解压源码。以下命令在源码根执行，替换引擎安装位置。每条命令单独运行，等待完成。用 -Play 代替 -Walk 可自行试玩。起点和成品各有自己的 uproject、Config、源代码和 PNG，无需拷贝另一份工程。入口 /Engine/Maps/Entry，GameMode 在 DefaultEngine.ini，使用 C++ HUD 绘制。直接打开空地图时需进入游戏模式。若未关联 UE，优先用脚本。

~~~powershell
$ue = 'D:\Epic Games\UE_5.9'
powershell.exe -NoProfile -File .\Build.ps1 -Engine $ue -Part starter -Walk
powershell.exe -NoProfile -File .\Build.ps1 -Engine $ue -Walk
powershell.exe -NoProfile -File .\Build.ps1 -Engine $ue -Walk -Fast
powershell.exe -NoProfile -File .\Build.ps1 -Engine $ue -Play
powershell.exe -NoProfile -File .\Build.ps1 -Engine $ue -Package
powershell.exe -NoProfile -File .\Walk.ps1 -GameFolder .\package\Windows
~~~

Build 脚本调用 Build.bat 编译 Development Editor，-game 启动，-Walk 会在各工程的 Saved 写出结果并自动退出。-Package 使用 RunUAT 单独生成 package/Windows，已有 package 时请选择另一份干净副本。重新分发前另核对运行库及其声明。Walk.ps1 会逐字节比对 evidence 下的 CSV，保留原始换行。自动用例需要支持 D3D11 的图形设备。遇到其他 UBT 占用时先等待当前构建结束。使用受信任的本地脚本执行策略。

## 规则与复算

源码根运行以下三条命令。前两条使用本机 VS 的 C++20 编译 tests/Proof.cpp。正常返回 0，负例只更改第 4 步的预期，返回 2。第三条使用 Python 3.12 标准库，改用实际 Saved 路径可查新日志。

~~~powershell
powershell.exe -NoProfile -File .\Proof.ps1
powershell.exe -NoProfile -File .\Proof.ps1 -Negative
python tests/Audit.py evidence
~~~

-InkWalk 通过游戏控制器注入键盘操作，默认每次 HUD 更新传入 1/20 秒，追加 -InkFast 时每次 1/60 秒。均由同一个固定步累计器推进。实机渲染帧率由硬件决定。Esc 和真实鼠标不加入自动序列。
