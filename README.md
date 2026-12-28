# TrafficMonitor：跟隨 FluentFlyout 版

這是 [zhongyang219/TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor) 的 fork，以 V1.86 為基礎，目標是**只在工作列顯示**網速、CPU、記憶體和 CPU 溫度，並和 [FluentFlyout](https://github.com/unchihugo/FluentFlyout) 的工作列媒體元件並排，不互相重疊。

所有修改都在 `master` 分支。[`upstream-master`](https://github.com/Jayporeon/TrafficMonitor/tree/upstream-master) 保留原專案的 `master`，沒有修改。

> `master` 從正式版 V1.86 開始，沒有包含原專案之後尚未正式發佈的修改，因此 GitHub 會顯示落後原專案的 `master`，這是正常的。

## 和原版的差異

- **自動貼齊 FluentFlyout**：FluentFlyout 的寬度會隨歌名改變。這個版本會讀取它實際顯示的範圍，讓 TrafficMonitor 緊貼在右側並跟著移動，空間不足時會優先避開開始按鈕。
- **改用新版感測器元件**：LibreHardwareMonitor 從 0.9.4 更新到 0.9.6，改用 [PawnIO](https://pawnio.eu) 讀取 CPU 溫度，不再使用有安全漏洞、可能被 Windows 封鎖的 WinRing0 驅動程式。
- **小圖示標籤**：工作列的 CPU、記憶體和 CPU 溫度可以用小圖示取代文字，占用的空間較少。圖示會跟著文字顏色、字型大小和縮放比例調整。
- **懸浮窗開關**：可以完全停用桌面懸浮窗，只留下工作列視窗。

## 下載

到 [Releases](https://github.com/Jayporeon/TrafficMonitor/releases) 下載 x64 版，解壓縮整個資料夾後執行 `TrafficMonitor.exe`。

要從原版 1.86 升級，先結束 TrafficMonitor，再把檔案覆蓋到原本的資料夾，設定會保留。

## 進度

已完成：

- [x] 自動貼齊 FluentFlyout，換歌時的寬度變化已實測
- [x] 跟隨 FluentFlyout 時，空間不足會優先避開開始按鈕，手動偏移也受到同樣的限制
- [x] LibreHardwareMonitor 更新到 0.9.6，AMD Ryzen 的 CPU 溫度已實測
- [x] 工作列標籤改用小圖示，GDI 和 Direct2D 兩種繪圖方式都已實測
- [x] 新增懸浮窗開關，可以完全停用桌面懸浮窗
- [x] 在選項視窗加入跟隨 FluentFlyout 的開關
- [x] 提供編譯好的 x64 下載檔
- [x] 在雙螢幕和 1920×1080、2560×1440 解析度下實測（縮放比例皆為 100%）

待辦：

- [ ] 測試 100% 以外的縮放比例
- [ ] 測試其他平台（x86、ARM64EC）和 Intel CPU（目前沒有設備）

## 使用需求

- Windows 11，工作列圖示置中
- FluentFlyout 的 Taskbar Widget 已啟用，位置設為 Bottom Left（以 2.17.0 版測試）
- 要顯示 CPU 溫度，需要安裝 PawnIO，並以系統管理員身分執行 TrafficMonitor

## 設定

在工作列的 TrafficMonitor 數字上按右鍵，開啟「選項」：

| 位置 | 選項 | 說明 |
| --- | --- | --- |
| 一般設定 → 顯示 | 啟用主視窗（懸浮窗） | 取消勾選後，懸浮窗完全停用，也無法從選單或系統匣圖示叫出 |
| 工作列視窗設定 → 顯示設定 | 使用小圖示取代 CPU 和記憶體標籤 | CPU、記憶體和 CPU 溫度改用小圖示 |
| 工作列視窗設定 → 顯示設定 | 顯示游標提示 | 取消勾選後，滑鼠移到工作列視窗時不會跳出資訊 |
| 工作列視窗設定 → 工作列視窗 | 工作列視窗顯示在工作列的左側 | 自動貼齊 FluentFlyout 需要勾選 |
| 工作列視窗設定 → Windows11 相關設定 | 自動緊貼 FluentFlyout 工作列元件的右側 | 預設勾選。勾選「工作列視窗靠近圖示」時無法使用 |

CPU 溫度請到「一般設定 → 硬體監控」勾選 CPU，再到工作列視窗右鍵選單的「顯示設定」勾選 CPU 溫度。CPU 和記憶體使用率也在「顯示設定」勾選，預設只顯示網速。

也可以直接修改 `config.ini`，但要先結束 TrafficMonitor，否則修改會在程式結束時被覆蓋。新增的設定是 `[config]` 的 `enable_main_window`，以及 `[task_bar]` 的 `label_use_icon` 和 `follow_fluent_flyout`。

FluentFlyout 的「Fixed Widget Width」開啟時寬度固定，因此不會隨歌名移動。

## 已知限制

- 工作列圖示太多、空間不足時，會優先避開開始按鈕，可能和 FluentFlyout 部分重疊。如果開始按鈕左側連 TrafficMonitor 本身都放不下，仍會蓋到開始按鈕。
- 沒有播放媒體且 FluentFlyout 開啟「Hide Completely When No Media Is Present」時，左側會留下空白。
- 新增的選項只有繁體中文、簡體中文和英文，其他語言會顯示英文。
- 程式內的更新檢查只會檢查原版，不會通知這個 fork 的新版本。
- 新版 LibreHardwareMonitor 不支援較舊的 AMD CPU（10h 到 16h 系列，例如 Phenom、FX）的溫度。

## 編譯

需要 Visual Studio 2022 或 Build Tools 2022，並安裝「使用 C++ 的桌面開發」、MFC、C++/CLI 支援、Windows SDK 和 .NET Framework 4.7.2 目標套件。請在「Developer PowerShell for VS 2022」或「Developer Command Prompt for VS 2022」中執行：

```
git clone https://github.com/Jayporeon/TrafficMonitor.git
cd TrafficMonitor
msbuild TrafficMonitor.sln -t:TrafficMonitor -p:Configuration=Release -p:Platform=x64
```

輸出在 `Bin\x64\Release`。使用時需要 `TrafficMonitor.exe` 和同資料夾的所有 `.dll`，可以直接覆蓋到原版 1.86 的資料夾，建議先備份。

> 之後如果用原版更新覆蓋，這些修改會消失。

## 授權

沿用原專案的[授權條款](./LICENSE)。感測器元件的來源與授權請見 [OpenHardwareMonitorApi/LibreHardwareMonitor](./OpenHardwareMonitorApi/LibreHardwareMonitor)。

---

> 以下是原專案的說明。其中的下載連結都是原版，不包含這個 fork 的修改。

**简体中文 | [English](./README_en-us.md)**

[![Badge](https://img.shields.io/badge/link-996.icu-%23FF4D5B.svg?style=flat-square)](https://996.icu/#/en_US)
[![LICENSE](https://img.shields.io/badge/license-Anti%20996-blue.svg?style=flat-square)](https://github.com/996icu/996.ICU/blob/master/LICENSE)
[![GitHub Workflow Status](https://img.shields.io/github/actions/workflow/status/zhongyang219/TrafficMonitor/main.yml?branch=master&label=Release%20CI&logo=github&style=flat-square)](https://github.com/zhongyang219/TrafficMonitor/actions?query=workflow:"Release+CI")
[![GitHub release](https://img.shields.io/github/release/zhongyang219/TrafficMonitor.svg?style=flat-square)](https://github.com/zhongyang219/TrafficMonitor/releases/latest)

<a href="https://hellogithub.com/repository/5ef48af2b2794d4798b17d6539ec7305" target="_blank"><img src="https://api.hellogithub.com/v1/widgets/recommend.svg?rid=5ef48af2b2794d4798b17d6539ec7305&claim_uid=CeVqou2T1dIvfQP" alt="Featured｜HelloGitHub" style="width: 250px; height: 54px;" width="250" height="54" /></a>

# TrafficMonitor 简介

Traffic Monitor是一款用于Windows平台的网速监控悬浮窗软件，可以显示当前网速、CPU及内存利用率，支持嵌入到任务栏显示，支持更换皮肤、历史流量统计等功能。

# 相关链接：

请[点击此处](https://github.com/zhongyang219/TrafficMonitor/releases/latest)下载TrafficMonitor的最新版本。

备用链接：[百度网盘下载](https://pan.baidu.com/s/15PMt7s-ASpyDwtS__4cUhg) 提取码：`ou0m`

国内用户如果遇到Github下载缓慢的问题，可以[点击此处](https://gitee.com/zhongyang219/TrafficMonitor)转到此项目在Gitee上的页面。

如果遇到问题，请[点击此处](./Help.md)查看常见问题。

你也可以[点击此处](https://github.com/zhongyang219/TrafficMonitor/actions?query=workflow:"Release+CI")下载TrafficMonitor的预发行构建版本。

从1.80版本开始，TrafficMonitor加入了温度监控功能，如果你不需要温度监控功能，并且在使用1.80以上版本中遇到了问题，建议下载不含温度监控的版本（Lite版本）。（在Release页面找到文件名包含`Lite`的版本。）

TrafficMonitor依赖于Microsoft Visual C++ 运行环境，如果程序启动时提示“找不到MSVC*.dll”，请点击以下链接下载并安装Microsoft Visual C++ 运行环境。

[最新支持的 Visual C++ 可再发行程序包下载 | Microsoft Docs](https://docs.microsoft.com/zh-CN/cpp/windows/latest-supported-vc-redist?view=msvc-170)

# 版本说明

TrafficMonitor提供了标准版和Lite版两种版本可用。标准版包含了所有的功能，Lite版本则不包含温度监控、显卡利用率、硬盘利用率等硬件监控功能。标准版运行需要管理员权限，而Lite版本则不需要。

如果没有监控温度等硬件信息的需要，建议使用Lite版。

以下是两个版本功能对比。

| 功能                          | 标准版 | Lite版 |
| ----------------------------- | ------ | ------ |
| 网速监控                      | ✔      | ✔      |
| CPU、内存利用率          | ✔      | ✔      |
| CPU、显卡、硬盘、主板温度监控  | ✔      | ❌      |
| CPU频率监控 | ✔ | ✔ |
| 显卡利用率监控                | ✔      | ❌      |
| 硬盘利用率监控                | ✔      | ❌      |
| 网络详细信息                  | ✔      | ✔      |
| 插件系统                      | ✔      | ✔      |
| 主窗口更换皮肤                | ✔      | ✔      |
| 需要管理员权限                | 是     | 否     |

# 主要特性

* 显示当前实现网络传输速率、CPU和内存占用率
* 如果电脑有多个网卡，支持自动和手动选择网络连接
* 查看网络详细信息
* 支持嵌入到任务栏显示
* 支持更换皮肤和自定义皮肤
* 历史流量统计
* 硬件信息监控
* 插件系统
# 使用说明

**[点击这里](https://github.com/zhongyang219/TrafficMonitor/wiki)转到Wiki页面查看关于TrafficMonitor的详细说明文档。**

# 截图

主悬浮窗：
![](./Screenshots/main1.png)

右键菜单：
![](./Screenshots/main.png)

任务栏窗口：

![](./Screenshots/taskbar.PNG)

多彩皮肤：
<img src="./Screenshots/skins.PNG" style="zoom:80%;" />

# 如何使用
程序启动后在会在屏幕中显示一个显示网速的悬浮窗。在悬浮窗上点击鼠标右键可以弹出右键菜单。

TrafficMonitor支持将信息显示到任务栏。但是TrafficMonitor默认只显示主窗口（悬浮窗），如果需要让它嵌入到任务栏显示，请在右键菜单中选择“显示任务栏窗口”命令。

任务栏窗口支持自定义显示项目，默认情况下只显示网速，如果需要显示CPU和内存利用率等其他信息，请在任务栏窗口右键菜单中选择“显示设置”，在弹出的“显示设置”对话框中勾选需要显示的项目，如下图所示：

<img src="./Screenshots/taskbar_item_settings.png" style="zoom:80%;" />

# 自定义皮肤
<img src="./Screenshots/selecte_skin.png" style="zoom:80%;" />

在主窗口或通知区图标右键菜单上选择“其他功能”——“更换皮肤”可以打开更换皮肤界面。[点击此处](https://github.com/zhongyang219/TrafficMonitorSkin/blob/master/皮肤下载.md)可以下载更多皮肤。用户还可以根据自己的需要编辑自己的皮肤。

皮肤文件放在程序所在目录的`skins`目录下，每个皮肤被放到单独的文件夹下，文件夹的名称就是皮肤的名称。

其中`background.bmp`和`background_l.bmp`是背景图片，`skin.ini`是皮肤的配置文件，可以通过`skin.ini`指定文本颜色、字体、皮肤作者、每个项目的大小和位置等信息。

从1.80版本开始增加了xml格式的皮肤配置文件`skin.xml`，只有xml格式的皮肤配置文件才支持温度和显卡使用率显示。

从1.85版本开始增加了对png格式背景图片的支持，你可以使用png格式来制作带透明背景的皮肤，背景图片的文件名为`background.png`和`background_l.png`。

详细的皮肤制作教程请点击以下链接：

[皮肤制作教程 · zhongyang219/TrafficMonitor Wiki (github.com)](https://github.com/zhongyang219/TrafficMonitor/wiki/皮肤制作教程)

# 选项设置
<img src="./Screenshots/option.jpg" style="zoom:80%;" />

在右键菜单选择“选项...”可以进入选项设置。在选项设置对话框中，可以单独设置主窗口和任务栏窗口的文本颜色、字体、背景颜色、网速单位、显示的文本等。

在“常规设置”选项卡中，可以设置是否在程序时自动检查更新，以及是否需要在开机是自动运行。可以设置在什么时候需要发出消息通知。

从1.72版本开始，支持每个项目文本颜色单独设置。勾选“指定每个项目的颜色”后，点击“文本颜色”右边的颜色框，会弹出详细颜色设置的对话框，可以在这里单独指定每个项目的颜色。

# 插件系统

从1.82版本开始增加了插件系统，插件dll必须放在“TrafficMonitor.exe”同级目录的“plugins”目录下。程序启动后，插件会自动加载。你可以在右键菜单“更多功能”——“插件管理”中查看并管理已加载的插件。

关于如何开发TrafficMonitor的说明，请参见[插件开发指南 · zhongyang219/TrafficMonitor Wiki (github.com)](https://github.com/zhongyang219/TrafficMonitor/wiki/插件开发指南)。

要下载TrafficMonitor插件，请[点击这里](https://github.com/zhongyang219/TrafficMonitorPlugins/blob/main/download/plugin_download.md)。

# 关于硬件监控功能

从1.80版本开始，TrafficMonitor加入了硬件监控功能（包括温度监控和显卡使用率监控、CPU频率监控），它使用了第三方开源库[LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor)。如果你在使用温度监控功能时遇到了问题，请[点击这里](./Help.md#13-关于trafficmonitor温度监控的问题)。

需要注意的是，温度监控功能默认是关闭的，如果你要使用TrafficMonitor的温度监控功能，请到[“选项设置”-“常规设置”-“硬件监控”](https://github.com/zhongyang219/TrafficMonitor/wiki/选项设置#硬件监控)中开启。

**注意：硬件监控功能（包括温度监控和显卡使用率监控）可能存在一些问题，它可能会占用更多的CPU和内存。据部分用户反馈，开启温度功能后会导致程序崩溃和系统死机等问题，请在知晓以上风险后再决定开启硬件监控功能。否则，请不要使用硬件监控功能。**

# 更新日志

**[点击此处查看更新日志](./UpdateLog/update_log.md)**
