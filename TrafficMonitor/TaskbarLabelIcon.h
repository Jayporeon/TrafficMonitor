#pragma once
#include <map>
#include <tuple>
#include "DisplayItem.h"

//任务栏窗口中用于代替文本标签的小图标
//图标使用矢量绘制，因此可以适应任意的大小和颜色
class CTaskbarLabelIcon
{
public:
    CTaskbarLabelIcon() = default;
    ~CTaskbarLabelIcon();
    CTaskbarLabelIcon(const CTaskbarLabelIcon&) = delete;
    CTaskbarLabelIcon& operator=(const CTaskbarLabelIcon&) = delete;

    //指定的显示项目是否有图标
    static bool HasIcon(DisplayItem type);

    //获取图标，返回32位预乘Alpha的DIB位图，由此类负责释放。失败时返回nullptr
    HBITMAP GetIcon(DisplayItem type, int size, COLORREF color);

private:
    void Clear();

    std::map<std::tuple<DisplayItem, int, COLORREF>, HBITMAP> m_icons;
};
