#pragma once
// ============================================================
// RobotForm.h — Форма «Robot Interpreter»
// ============================================================

#include "../Theme.h"
#include "RobotLogic.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

namespace RobotInterpreter {

    public ref class RobotForm : public Form {
    private:
        // Логика
        Robot^ robot;
        List<Command^>^ flatCommands;
        int currentStep;
        bool isRunning;

        // Элементы UI
        RichTextBox^ codeEditor;
        Panel^ gridPanel;
        Button^ btnRun;
        Button^ btnStop;
        Button^ btnReset;
        Button^ btnBack;
        Label^ lblStatus;
        Label^ lblTitle;
        Panel^ editorPanel;
        Timer^ animTimer;

        static const int GRID_SIZE = 10;
        static const int CELL_SIZE = 45;

    public:
        RobotForm() {
            robot = gcnew Robot();
            flatCommands = gcnew List<Command^>();
            currentStep = 0;
            isRunning = false;
            InitializeComponent();
        }

    private:
        void InitializeComponent() {
            // Настройка формы
            this->Text = L"Robot Interpreter";
            this->Size = Drawing::Size(950, 620);
            this->StartPosition = FormStartPosition::CenterParent;
            this->FormBorderStyle = FormBorderStyle::None;
            this->Dock = DockStyle::Fill;
            Theme::StyleForm(this);

            // Заголовок
            lblTitle = gcnew Label();
            lblTitle->Text = L"\x1F916 Robot Interpreter";
            lblTitle->Font = Theme::Heading;
            lblTitle->ForeColor = Theme::Accent;
            lblTitle->Location = Point(20, 10);
            lblTitle->AutoSize = true;
            this->Controls->Add(lblTitle);

            // Кнопка «Назад»
            btnBack = gcnew Button();
            btnBack->Text = L"\x2190 Назад";
            btnBack->Size = Drawing::Size(100, 32);
            btnBack->Location = Point(820, 10);
            Theme::StyleButton(btnBack);
            btnBack->BackColor = Theme::Border;
            btnBack->Click += gcnew EventHandler(this, &RobotForm::OnBack);
            this->Controls->Add(btnBack);

            // Панель редактора кода (левая часть)
            editorPanel = gcnew Panel();
            editorPanel->Location = Point(20, 50);
            editorPanel->Size = Drawing::Size(380, 460);
            editorPanel->BackColor = Theme::Panel;
            editorPanel->BorderStyle = BorderStyle::FixedSingle;
            this->Controls->Add(editorPanel);

            Label^ lblEditor = gcnew Label();
            lblEditor->Text = L"Редактор команд:";
            lblEditor->Font = Theme::Normal;
            lblEditor->ForeColor = Theme::Text;
            lblEditor->Location = Point(10, 5);
            lblEditor->AutoSize = true;
            editorPanel->Controls->Add(lblEditor);

            codeEditor = gcnew RichTextBox();
            codeEditor->Location = Point(10, 30);
            codeEditor->Size = Drawing::Size(355, 340);
            codeEditor->BackColor = Color::FromArgb(30, 30, 30);
            codeEditor->ForeColor = Theme::Success;
            codeEditor->Font = Theme::Code;
            codeEditor->Text = L"FORWARD\nFORWARD\nRIGHT\nLOOP 3 {\n  FORWARD\n  FORWARD\n  LEFT\n}\nFORWARD";
            editorPanel->Controls->Add(codeEditor);

            // Кнопки управления
            btnRun = gcnew Button();
            btnRun->Text = L"\x25B6 Запуск";
            btnRun->Size = Drawing::Size(110, 35);
            btnRun->Location = Point(10, 380);
            Theme::StyleButton(btnRun);
            btnRun->Click += gcnew EventHandler(this, &RobotForm::OnRun);
            editorPanel->Controls->Add(btnRun);

            btnStop = gcnew Button();
            btnStop->Text = L"\x25A0 Стоп";
            btnStop->Size = Drawing::Size(110, 35);
            btnStop->Location = Point(130, 380);
            Theme::StyleButton(btnStop);
            btnStop->BackColor = Theme::Error;
            btnStop->Click += gcnew EventHandler(this, &RobotForm::OnStop);
            editorPanel->Controls->Add(btnStop);

            btnReset = gcnew Button();
            btnReset->Text = L"\x21BA Сброс";
            btnReset->Size = Drawing::Size(110, 35);
            btnReset->Location = Point(250, 380);
            Theme::StyleButton(btnReset);
            btnReset->BackColor = Theme::Border;
            btnReset->Click += gcnew EventHandler(this, &RobotForm::OnReset);
            editorPanel->Controls->Add(btnReset);

            // Статус
            lblStatus = gcnew Label();
            lblStatus->Text = L"Готов к запуску";
            lblStatus->Font = Theme::Normal;
            lblStatus->ForeColor = Theme::Text;
            lblStatus->Location = Point(10, 425);
            lblStatus->AutoSize = true;
            editorPanel->Controls->Add(lblStatus);

            // Панель сетки (правая часть)
            gridPanel = gcnew Panel();
            gridPanel->Location = Point(420, 50);
            gridPanel->Size = Drawing::Size(CELL_SIZE * GRID_SIZE + 20, CELL_SIZE * GRID_SIZE + 20);
            gridPanel->BackColor = Theme::Panel;
            gridPanel->BorderStyle = BorderStyle::FixedSingle;
            gridPanel->Paint += gcnew PaintEventHandler(this, &RobotForm::OnGridPaint);
            this->Controls->Add(gridPanel);

            // Подсказка (команды)
            Label^ lblHelp = gcnew Label();
            lblHelp->Text = L"Команды: FORWARD, LEFT, RIGHT, LOOP n { ... }";
            lblHelp->Font = gcnew Font("Segoe UI", 9);
            lblHelp->ForeColor = Theme::Border;
            lblHelp->Location = Point(20, 520);
            lblHelp->AutoSize = true;
            this->Controls->Add(lblHelp);

            // Таймер анимации
            animTimer = gcnew Timer();
            animTimer->Interval = 300;
            animTimer->Tick += gcnew EventHandler(this, &RobotForm::OnTimerTick);
        }

        // Отрисовка сетки и робота
        void OnGridPaint(Object^ sender, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            int ox = 10, oy = 10; // отступ

            // Рисуем сетку
            Pen^ gridPen = gcnew Pen(Theme::GridLine, 1);
            for (int i = 0; i <= GRID_SIZE; i++) {
                g->DrawLine(gridPen, ox + i * CELL_SIZE, oy, ox + i * CELL_SIZE, oy + GRID_SIZE * CELL_SIZE);
                g->DrawLine(gridPen, ox, oy + i * CELL_SIZE, ox + GRID_SIZE * CELL_SIZE, oy + i * CELL_SIZE);
            }

            // Рисуем след робота
            SolidBrush^ trailBrush = gcnew SolidBrush(Color::FromArgb(60, 0, 122, 204));
            for each (Point p in robot->Trail) {
                g->FillRectangle(trailBrush, ox + p.X * CELL_SIZE + 2, oy + p.Y * CELL_SIZE + 2,
                    CELL_SIZE - 4, CELL_SIZE - 4);
            }

            // Рисуем робота
            SolidBrush^ robotBrush = gcnew SolidBrush(Theme::Accent);
            int rx = ox + robot->X * CELL_SIZE + 5;
            int ry = oy + robot->Y * CELL_SIZE + 5;
            int rs = CELL_SIZE - 10;
            g->FillEllipse(robotBrush, rx, ry, rs, rs);

            // Стрелка направления
            Pen^ arrowPen = gcnew Pen(Theme::Text, 2);
            int cx = rx + rs / 2, cy = ry + rs / 2;
            int ax = cx, ay = cy;
            switch (robot->Dir) {
                case Direction::Up:    ay = cy - rs / 3; break;
                case Direction::Right: ax = cx + rs / 3; break;
                case Direction::Down:  ay = cy + rs / 3; break;
                case Direction::Left:  ax = cx - rs / 3; break;
            }
            g->DrawLine(arrowPen, cx, cy, ax, ay);

            delete gridPen;
            delete trailBrush;
            delete robotBrush;
            delete arrowPen;
        }

        // Запуск выполнения
        void OnRun(Object^ sender, EventArgs^ e) {
            if (isRunning) return;
            try {
                auto parsed = CommandParser::Parse(codeEditor->Text);
                flatCommands = CommandFlattener::Flatten(parsed);
                currentStep = 0;
                robot->Reset();
                isRunning = true;
                lblStatus->Text = L"Выполнение... шаг 0/" + flatCommands->Count;
                lblStatus->ForeColor = Theme::Success;
                animTimer->Start();
            }
            catch (Exception^ ex) {
                lblStatus->Text = L"Ошибка: " + ex->Message;
                lblStatus->ForeColor = Theme::Error;
            }
        }

        // Остановка
        void OnStop(Object^ sender, EventArgs^ e) {
            animTimer->Stop();
            isRunning = false;
            lblStatus->Text = L"Остановлено";
            lblStatus->ForeColor = Theme::Text;
        }

        // Сброс
        void OnReset(Object^ sender, EventArgs^ e) {
            animTimer->Stop();
            isRunning = false;
            robot->Reset();
            currentStep = 0;
            lblStatus->Text = L"Готов к запуску";
            lblStatus->ForeColor = Theme::Text;
            gridPanel->Invalidate();
        }

        // Тик таймера — выполнение одного шага
        void OnTimerTick(Object^ sender, EventArgs^ e) {
            if (currentStep >= flatCommands->Count) {
                animTimer->Stop();
                isRunning = false;
                lblStatus->Text = L"Выполнено! Шагов: " + flatCommands->Count;
                lblStatus->ForeColor = Theme::Success;
                return;
            }

            Command^ cmd = flatCommands[currentStep];
            switch (cmd->Type) {
                case CommandType::Forward: robot->MoveForward(); break;
                case CommandType::Left:    robot->TurnLeft();    break;
                case CommandType::Right:   robot->TurnRight();   break;
            }
            currentStep++;
            lblStatus->Text = L"Шаг " + currentStep + L"/" + flatCommands->Count;
            gridPanel->Invalidate();
        }

        // Возврат в главное меню
        void OnBack(Object^ sender, EventArgs^ e) {
            animTimer->Stop();
            this->Parent->Controls->Remove(this);
        }
    };
}
