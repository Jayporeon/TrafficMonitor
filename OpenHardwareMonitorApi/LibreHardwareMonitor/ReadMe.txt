LibreHardwareMonitor 0.9.6 (.NET Framework 4.7.2)
https://github.com/LibreHardwareMonitor/LibreHardwareMonitor/releases/tag/v0.9.6

win-x64、win-x86中的LibreHardwareMonitorLib.dll来自NuGet包LibreHardwareMonitorLib 0.9.6，
其余dll为它的依赖项，来自同一版本的官方发布包，编译时会一起复制到输出目录，发布时需要一起附带。

从0.9.5版本开始，LibreHardwareMonitor使用PawnIO驱动读取CPU温度，不再使用存在安全漏洞的WinRing0。
需要先安装PawnIO（https://pawnio.eu）并以管理员身份运行，否则无法显示CPU温度。

许可证（全文见licenses目录）：LibreHardwareMonitorLib、DiskInfoToolkit、RAMSPDToolkit-NDD、BlackSharp.Core 为 MPL-2.0；
HidSharp 为 Apache-2.0；System.* 为 MIT。
LibreHardwareMonitorLib.dll中内嵌了PawnIO.Modules（LGPL-2.1，https://github.com/namazso/PawnIO.Modules），见THIRD-PARTY-NOTICES.txt。
