# 双墨突围 · 来源与授权范围

本单项目原创部分由 Playcheck 使用开发 Agent 制作。在项目提供方有权授权的范围内，委托方可非独占地复制、修改、改写、加工这些原创材料，制作衍生任务，用于约定的 AI 模型训练、测试及评测。该许可不覆盖第三方引擎、运行库、字体、编译器或工具。训练数据请只取原创内容。运行程序、含引擎界面的截图及演示片用于复验。

- 原创程序和设计位于 starter/InkLab、reference/InkRun、brief、tests、playtest 以及根目录的验证脚本。使用本项目提供方的 UE 画布、输入、离屏回放和构建辅助代码。双墨突围的玩法、关卡、界面、矢量绘图和测试数据独立制作。未引入商店包、外部游戏素材、真实用户数据、录音或音乐。
- art/plates.cjs 生成 12 张矢量图和两套 PNG。Bed 为带刻度的工坊，Cab 为印刷车，Roller、Rush、Fork、Chip、Master 为敌机，Crate 为挡板，Cyan、Amber、Red 为三种飞弹，Register 为套印环。生成环境为 Node.js 24.22.3、sharp 0.35.6。在副本中运行 node art/plates.cjs 会改写同名文件。
- evidence 的数字轨迹为本题自动输入产生。截图是运行证据。使用方自行安装 Unreal、编译器及需要的复算或绘图工具，源码不附带这些工具或其训练授权。字体和运行依赖见下。试验使用 Python 3.12，矢量导出可用 Node.js。开源工具各自遵守原许可。

## 运行依赖

- 使用者另行取得 [Unreal Engine](https://www.unrealengine.com/eula/unreal) 5.9.0。源码包不带引擎源代码、安装文件、商城资产或编辑器。Windows 版本包含引擎的运行组件，仅供运行和测试本游戏。
- 字体使用引擎内的 Droid Sans Fallback，Digitized data copyright Google Corporation © 2006，见 [Apache License 2.0](https://www.apache.org/licenses/LICENSE-2.0)。源码没有附带字体文件。
- Windows 试玩包保留 Windows/NOTICES.txt、PLAYER-TERMS.txt、Runtime.txt、ThirdPartyNotices，包括 AOSP、FreeType、libogg、libvorbis、oneTBB、MsQuic、ONNX Runtime、DirectML、DirectX 12 Agility SDK 和 NVIDIA Aftermath 相关声明。DbgHelp 与 XAudio2 作为随引擎部署的微软运行依赖使用。
- InkRun uses Unreal® Engine. Unreal® is a trademark or registered trademark of Epic Games, Inc. in the United States of America and elsewhere. Unreal® Engine, Copyright 1998 – 2026, Epic Games, Inc. All rights reserved.

