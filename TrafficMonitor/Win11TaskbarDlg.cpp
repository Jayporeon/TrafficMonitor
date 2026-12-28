#include "stdafx.h"
#include "Win11TaskbarDlg.h"
#include "WindowsSettingHelper.h"

int CWin11TaskbarDlg::GetFluentFlyoutRight()
{
    if (!::IsWindow(m_hFluentFlyout) || ::GetAncestor(m_hFluentFlyout, GA_PARENT) != m_hTaskbar)
    {
        //窗口类名的格式为“HwndWrapper[FluentFlyout;;GUID]”，其中GUID每次启动都会变化
        static const CString class_prefix = L"HwndWrapper[FluentFlyout";
        m_hFluentFlyout = nullptr;
        HWND hwnd = nullptr;
        while ((hwnd = ::FindWindowEx(m_hTaskbar, hwnd, nullptr, nullptr)) != nullptr)
        {
            wchar_t class_name[256]{};
            ::GetClassName(hwnd, class_name, 256);
            if (class_prefix.Compare(CString(class_name).Left(class_prefix.GetLength())) == 0)
            {
                m_hFluentFlyout = hwnd;
                break;
            }
        }
    }
    if (m_hFluentFlyout == nullptr || !::IsWindowVisible(m_hFluentFlyout))
        return 0;

    //FluentFlyout的窗口覆盖整个任务栏，实际显示的范围由窗口区域（region）决定
    CRect rc_window, rc_region;
    int region_type = ::GetWindowRgnBox(m_hFluentFlyout, rc_region);
    if ((region_type != SIMPLEREGION && region_type != COMPLEXREGION) || !::GetWindowRect(m_hFluentFlyout, rc_window))
        return 0;
    rc_region.OffsetRect(rc_window.left - m_rcTaskbar.left, 0);

    //组件显示在任务栏中间或右侧时不跟随
    if (rc_region.IsRectEmpty() || (m_rcStart.left > 0 && rc_region.left >= m_rcStart.left))
        return 0;
    return rc_region.right;
}

void CWin11TaskbarDlg::AdjustTaskbarWndPos(bool force_adjust)
{
    ::GetWindowRect(m_hNotify, m_rcNotify);
    ::GetWindowRect(m_hStart, m_rcStart);
    m_rcStart.MoveToXY(m_rcStart.left - m_rcTaskbar.left, m_rcStart.top - m_rcTaskbar.top);

    //FluentFlyout任务栏组件的宽度会随歌曲名称变化，因此需要跟踪它的右边缘
    int fluent_flyout_right = theApp.m_taskbar_data.follow_fluent_flyout ? GetFluentFlyoutRight() : 0;

    //设置窗口大小
    m_rect.right = m_rect.left + m_window_width;
    m_rect.bottom = m_rect.top + m_window_height;
    if (force_adjust || m_rcNotify.Width() != m_last_notify_width || m_rcStart.left != m_last_start_pos
        || fluent_flyout_right != m_last_fluent_flyout_right)   //如果最小化窗口的宽度改变了，重新设置任务栏窗口的位置
    {
        m_last_notify_width = m_rcNotify.Width();
        m_last_start_pos = m_rcStart.left;
        m_last_fluent_flyout_right = fluent_flyout_right;
        //任务窗口显示在右侧时，或者Windows11下任务栏左对齐时
        //（Windows11下，如果任务栏设置为左对齐，即使在“任务栏窗口设置”中设置了任务窗口显示在左边，窗口仍然显示在右边）
        if (!theApp.m_taskbar_data.tbar_wnd_on_left || !CWindowsSettingHelper::IsTaskbarCenterAlign())
        {
            ////靠近任务栏图标的情况
            //if (theApp.m_taskbar_data.tbar_wnd_snap && IsTaskbarCloseToIconEnable(theApp.m_taskbar_data.tbar_wnd_on_left))
            //{
            //    m_rect.MoveToX(m_rcMin.right + 2);
            //}
            ////靠近通知区的情况
            //else
            //{
            //通知区窗口的水平位置
            int notify_x_pos = m_rcNotify.left;
            //没有获取到通知区位置的情况
            if (notify_x_pos == 0)
            {
                //Win11副屏没有通知区窗口，这里使用固定的值（88像素的系统时间区域）
                if (m_is_secondary_display)
                    notify_x_pos = m_rcTaskbar.Width() - DPI(88);
                //如果不是副屏，但是仍然没有获取到通知区域的位置，使用配置文件中taskbar_right_space_win11指定的值
                else
                    notify_x_pos = m_rcTaskbar.Width() - DPI(theApp.m_taskbar_data.taskbar_right_space_win11);
            }
            //如果显示了小组件，并且任务栏靠左显示，则留出小组件的位置
            if (theApp.m_taskbar_data.avoid_overlap_with_widgets && CWindowsSettingHelper::IsTaskbarWidgetsBtnShown() && !CWindowsSettingHelper::IsTaskbarCenterAlign())
                m_rect.MoveToX(notify_x_pos - m_rect.Width() + 2 - DPI(theApp.m_taskbar_data.taskbar_left_space_win11));
            else
                m_rect.MoveToX(notify_x_pos - m_rect.Width() + 2);
            //}
        }
        //任务栏窗口显示在左侧时
        else
        {
            //靠近“开始”按钮
            if (theApp.m_taskbar_data.tbar_wnd_snap)
            {
                m_rect.MoveToX(m_rcStart.left - m_rect.Width() - 2);
            }
            //紧贴FluentFlyout任务栏组件的右侧，但不遮挡开始按钮
            else if (fluent_flyout_right > 0)
            {
                //水平偏移会在下面统一加上，这里先计入再限制范围，避免设置了偏移量时遮挡开始按钮
                const int offset = DPI(theApp.m_taskbar_data.window_offset_left);
                int x_pos = fluent_flyout_right + DPI(4) + offset;
                if (m_rcStart.left > 0)
                    x_pos = max(2, min(x_pos, m_rcStart.left - m_rect.Width() - 2));
                m_rect.MoveToX(x_pos - offset);
            }
            //靠近最左侧
            else
            {
                if (CWindowsSettingHelper::IsTaskbarWidgetsBtnShown())
                    m_rect.MoveToX(2 + DPI(theApp.m_taskbar_data.taskbar_left_space_win11));
                else
                    m_rect.MoveToX(2);
            }
        }
        //水平偏移
        m_rect.MoveToX(m_rect.left + DPI(theApp.m_taskbar_data.window_offset_left));
        ////确保水平方向不超出屏幕边界
        //if (m_rect.left < 0)
        //    m_rect.MoveToX(0);
        //if (m_rcTaskbar.Width() > m_rect.Width() && m_rect.right > m_rcTaskbar.Width())
        //    m_rect.MoveToX(m_rcTaskbar.Width() - m_rect.Width());

        //设置任务栏窗口的垂直位置
        //注：这里加上(m_rcTaskbar.Height() - rcStart.Height())用于修正Windows11 build 22621版本后触屏设备任务栏窗口位置不正确的问题。
        //在这种情况下m_rcTaskbar的高度要大于m_rcBar的高度，正常情况下，它们的高度相同
        //但是当任务栏上没有任何图标时，m_rcBar的高度会变为0，因此使用rcStart代替
        m_rect.MoveToY((m_rcStart.Height() - m_rect.Height()) / 2 + (m_rcTaskbar.Height() - m_rcStart.Height()) + DPI(theApp.m_taskbar_data.window_offset_top));
        ////确保垂直方向不超出屏幕边界
        //if (m_rect.top < 0)
        //    m_rect.MoveToY(0);
        //if (m_rcTaskbar.Height() > m_rect.Height() && m_rect.bottom > m_rcTaskbar.Height())
        //    m_rect.MoveToY(m_rcTaskbar.Height() - m_rect.Height());

        MoveWindow(m_rect);
    }
}

void CWin11TaskbarDlg::InitTaskbarWnd()
{
    m_hNotify = ::FindWindowEx(m_hTaskbar, 0, L"TrayNotifyWnd", NULL);
    m_hStart = ::FindWindowEx(m_hTaskbar, nullptr, L"Start", NULL);
    ::GetWindowRect(m_hNotify, m_rcNotify);
}

void CWin11TaskbarDlg::ResetTaskbarPos()
{
}

HWND CWin11TaskbarDlg::GetParentHwnd()
{
    return m_hTaskbar;
}

void CWin11TaskbarDlg::CheckTaskbarOnTopOrBottom()
{
    m_taskbar_on_top_or_bottom = true;
}
