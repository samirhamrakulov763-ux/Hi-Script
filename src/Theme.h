#pragma once
// ============================================================
// Theme.h — Константы тёмной темы для всего приложения
// ============================================================

using namespace System::Drawing;

namespace Theme {
    // Основные цвета Dark Mode
    static Color Background  = Color::FromArgb(45, 45, 48);      // #2D2D30 — фон
    static Color Panel        = Color::FromArgb(37, 37, 38);      // #252526 — панели
    static Color Text         = Color::FromArgb(241, 241, 241);   // #F1F1F1 — текст
    static Color Accent       = Color::FromArgb(0, 122, 204);     // #007ACC — акцент
    static Color Border       = Color::FromArgb(63, 63, 70);      // #3F3F46 — границы
    static Color Success      = Color::FromArgb(78, 201, 176);    // зелёный
    static Color Error        = Color::FromArgb(244, 71, 71);     // красный
    static Color GridLine     = Color::FromArgb(80, 80, 85);      // линии сетки
    static Color CellAlive    = Color::FromArgb(0, 200, 150);     // живая клетка
    static Color DotColor     = Color::FromArgb(100, 180, 255);   // цвет точек
    static Color GoalColor    = Color::FromArgb(255, 100, 100);   // цвет цели

    // Шрифты
    static Font^ Title        = gcnew Font("Segoe UI", 18, FontStyle::Bold);
    static Font^ Heading      = gcnew Font("Segoe UI", 14, FontStyle::Bold);
    static Font^ Normal       = gcnew Font("Segoe UI", 11);
    static Font^ Code         = gcnew Font("Consolas", 11);
    static Font^ Terminal     = gcnew Font("Courier New", 11);
    static Font^ Big          = gcnew Font("Segoe UI", 36, FontStyle::Bold);

    // Утилита для стилизации кнопки
    static void StyleButton(System::Windows::Forms::Button^ btn) {
        btn->BackColor = Accent;
        btn->ForeColor = Text;
        btn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
        btn->FlatAppearance->BorderSize = 0;
        btn->Font = Normal;
        btn->Cursor = System::Windows::Forms::Cursors::Hand;
    }

    // Утилита для стилизации формы
    static void StyleForm(System::Windows::Forms::Form^ frm) {
        frm->BackColor = Background;
        frm->ForeColor = Text;
        frm->Font = Normal;
    }
}
