#pragma once

#ifdef WINDOWS

#include <Windows.h>

void SetFontWindows(const wchar_t* fontName)
{
    CONSOLE_FONT_INFOEX cfi{};
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 0; // Width, 0 = auto
    cfi.dwFontSize.Y = 24; // Height
    wcscpy_s(cfi.FaceName, fontName); // Font name
    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
}

#define SET_FONT(fontName) SetFontWindows(fontName)

#endif 

#ifndef WINDOWS

#include <print>

#define SET_FONT(fontName) std::print("\033[1m");

#endif