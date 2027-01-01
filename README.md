# 双墨突围 | InkRun

Unreal Engine 5.9.0 · C++ · 俯视角射击 · 专家 · 单机开发题 #14738

让橙墨在青墨命中同一台靶机后的第 4 至 10 步到达。按 T 练习，先 J 再等约半秒按 K。回车出发，WASD 移动，鼠标左、右键自由发射，J/K 自动领射，左 Shift 慢放，P 暂停，R 重试，H 帮助。

![引擎内实机画面](evidence/screens/07-Patrol.png)

## v1.0.0 下载

[Windows 试玩包](https://github.com/Yunkai-Xiao/ink-run-14738/releases/download/v1.0.0/InkRun-Win64.zip) · [源码和题目快照](https://github.com/Yunkai-Xiao/ink-run-14738/releases/download/v1.0.0/InkRun-Source.zip) · [SHA256 校验清单](SHA256SUMS.txt)

仓库默认分支保留可编译工程、素材和验收证据。大体积的 Windows 成品仅放在版本附件中。源码快照与本仓库的工程文件相同，仓库首页另附下载链接和摘要清单。可运行 certutil -hashfile InkRun-Win64.zip SHA256 比对摘要。

## 直接体验与验证

完整解压配套 InkRun-Win64.zip，阅读 PLAYER-TERMS.txt，运行 Windows/InkRun.exe。Esc 退出。自动验收在试玩包根运行 powershell.exe -NoProfile -File .\Walk.ps1，成功输出 PASS。第二次加 -Fast -Compact。两个参数组合各用独立的输出目录。

也可在源码根运行下列命令，按实际位置修改引擎路径。完整依赖、入口地图和复算步骤见 [环境说明](ENVIRONMENT.md)。

~~~powershell
powershell.exe -NoProfile -File .\Build.ps1 -Engine 'D:\Epic Games\UE_5.9' -Play
~~~

## 逐项验收

1. [原始开发题](brief/Problem.md)、[起始工程](starter/InkLab/InkLab.uproject)、[参考成品](reference/InkRun/InkRun.uproject) 及 [原始图形](art/) 相互分开。单独发题时用 brief、starter 和 art。
2. [运行环境](ENVIRONMENT.md) 说明独立编译和打包步骤。以三段结算和失败后可重试作为可玩性门槛。
3. [可执行验收](Walk.ps1) 与 [Agent 试玩及评分](playtest/Trials.md) 同交。所有已记录的输入均为自动操作，未组织真人试玩。
4. G1 起始版能移动和发射，终点日志为 PASS,InkLab。G2 练习台三种命中年龄为 2、7、12，只有中间一次显色。G3 三段击破数 2、4、3，G4 最终 975 分、耐久 2。源码 Proof.ps1 通过 11,894 项，负例返回 2。两组帧间隔均要求 Walk.csv 和 Hits.csv 相同，tests/Audit.py 复算 36 条接触。 见 [证据和设计记录](evidence/Report.md) 及 [实机截图](evidence/screens/)。
5. [来源及授权](RIGHTS.md) 逐项列明原创项目可用于 AI 模型训练、评测和改写加工的范围。运行引擎、工具、字体与依赖遵守各自许可。训练请使用原创题面、工程代码、素材和数值记录。
