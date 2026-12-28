#include "stdafx.h"
#include "TaskbarLabelIcon.h"
#include <gdiplus.h>

namespace
{
    //图标的设计尺寸，以下绘图函数中的坐标均以此为基准
    constexpr float DESIGN_SIZE = 14.0f;

    //芯片
    void DrawCpu(Gdiplus::Graphics& graphics, const Gdiplus::Pen& pen, const Gdiplus::Brush& brush)
    {
        graphics.DrawRectangle(&pen, 2.5f, 2.5f, 9.0f, 9.0f);
        graphics.FillRectangle(&brush, 5.0f, 5.0f, 4.0f, 4.0f);
        for (float pos : { 4.0f, 9.0f })        //四边的引脚
        {
            graphics.FillRectangle(&brush, pos, 0.0f, 1.0f, 2.0f);
            graphics.FillRectangle(&brush, pos, 12.0f, 1.0f, 2.0f);
            graphics.FillRectangle(&brush, 0.0f, pos, 2.0f, 1.0f);
            graphics.FillRectangle(&brush, 12.0f, pos, 2.0f, 1.0f);
        }
    }

    //内存条
    void DrawMemory(Gdiplus::Graphics& graphics, const Gdiplus::Pen& pen, const Gdiplus::Brush& brush)
    {
        graphics.DrawRectangle(&pen, 0.5f, 3.5f, 13.0f, 6.0f);
        for (float pos : { 2.0f, 6.0f, 10.0f })     //内存颗粒
            graphics.FillRectangle(&brush, pos, 5.0f, 2.0f, 3.0f);
        for (float pos : { 1.0f, 3.0f, 5.0f, 8.0f, 10.0f, 12.0f })     //金手指，中间留出缺口
            graphics.FillRectangle(&brush, pos, 10.0f, 1.0f, 2.0f);
    }

    //温度计
    void DrawTemperature(Gdiplus::Graphics& graphics, const Gdiplus::Pen& pen, const Gdiplus::Brush& brush)
    {
        Gdiplus::GraphicsPath path;
        path.AddArc(3.5f, 0.5f, 5.0f, 5.0f, 180.0f, 180.0f);        //顶部
        path.AddArc(2.5f, 6.5f, 7.0f, 7.0f, -44.4f, 268.8f);        //底部的球
        path.CloseFigure();
        graphics.DrawPath(&pen, &path);
        graphics.FillRectangle(&brush, 5.0f, 4.0f, 2.0f, 6.0f);
        graphics.FillEllipse(&brush, 4.0f, 8.0f, 4.0f, 4.0f);
        for (float pos : { 1.0f, 4.0f, 7.0f })      //刻度
            graphics.FillRectangle(&brush, 11.0f, pos, 2.0f, 1.0f);
    }
}

CTaskbarLabelIcon::~CTaskbarLabelIcon()
{
    Clear();
}

bool CTaskbarLabelIcon::HasIcon(DisplayItem type)
{
    return type == TDI_CPU || type == TDI_MEMORY || type == TDI_CPU_TEMP;
}

HBITMAP CTaskbarLabelIcon::GetIcon(DisplayItem type, int size, COLORREF color)
{
    if (!HasIcon(type) || size <= 0)
        return nullptr;

    const auto key = std::make_tuple(type, size, color);
    auto iter = m_icons.find(key);
    if (iter != m_icons.end())
        return iter->second;

    //颜色或大小多次更改后，清除不再使用的图标
    if (m_icons.size() >= 16)
        Clear();

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;    //自上而下
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits{};
    HBITMAP hbitmap = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (hbitmap == nullptr)
        return nullptr;

    {
        Gdiplus::Bitmap bitmap(size, size, size * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(bits));
        Gdiplus::Graphics graphics(&bitmap);
        graphics.Clear(Gdiplus::Color(0, 0, 0, 0));
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);  //使整数坐标对应像素的边缘
        const float scale = size / DESIGN_SIZE;
        graphics.ScaleTransform(scale, scale);

        const Gdiplus::Color icon_color(255, GetRValue(color), GetGValue(color), GetBValue(color));
        Gdiplus::Pen pen(icon_color, 1.0f);
        Gdiplus::SolidBrush brush(icon_color);
        switch (type)
        {
        case TDI_CPU: DrawCpu(graphics, pen, brush); break;
        case TDI_MEMORY: DrawMemory(graphics, pen, brush); break;
        case TDI_CPU_TEMP: DrawTemperature(graphics, pen, brush); break;
        default: break;
        }
        graphics.Flush(Gdiplus::FlushIntentionSync);
    }

    m_icons[key] = hbitmap;
    return hbitmap;
}

void CTaskbarLabelIcon::Clear()
{
    for (const auto& icon : m_icons)
        ::DeleteObject(icon.second);
    m_icons.clear();
}
