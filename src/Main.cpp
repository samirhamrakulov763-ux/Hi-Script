// ============================================================
// Main.cpp — Точка входа приложения Programming Learning Hub
// ============================================================

#include "MainForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew ProgrammingLearningHub::MainForm());
    return 0;
}
