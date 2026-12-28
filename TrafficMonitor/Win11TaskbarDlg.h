#pragma once
#include "TaskBarDlg.h"
class CWin11TaskbarDlg :
    public CTaskBarDlg
{
public:

private:
    // 通过 CTaskBarDlg 继承
    void InitTaskbarWnd() override;
    virtual void AdjustTaskbarWndPos(bool force_adjust) override;
    void ResetTaskbarPos() override;
    virtual HWND GetParentHwnd() override;

    //获取FluentFlyout任务栏组件右边缘相对于任务栏的水平位置，如果组件未启用或不在开始按钮左侧则返回0
    //（没有播放媒体时，FluentFlyout只隐藏内容，窗口区域仍然保留，此时返回的位置不变）
    int GetFluentFlyoutRight();

    HWND m_hNotify;     //任务栏通知区域的句柄
    HWND m_hStart;      //开始按钮的句柄
    CRect m_rcNotify;   //任务栏通知区域的矩形区域
    CRect m_rcStart;     //开始按钮的矩形区域
    int m_last_notify_width{};
    int m_last_start_pos{};
    HWND m_hFluentFlyout{};     //FluentFlyout任务栏窗口的句柄
    int m_last_fluent_flyout_right{};

    // 通过 CTaskBarDlg 继承
    void CheckTaskbarOnTopOrBottom() override;

};

