#pragma once
// ============================================================
// LifeForm.h — Форма «Conway's Life»
// ============================================================

#include "../Theme.h"
#include "LifeLogic.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace ConwaysLife {

    public ref class LifeForm : public Form {
    private:
        LifeEngine^ engine;
        Timer^ simTimer;
        Panel^ gridPanel;
        Label^ lblTitle;
        Label^ lblGeneration;
        Label^ lblAlive;
        Button^ btnStart;
        Button^ btnStop;
        Button^ btnClear;
        Button^ btnRandom;
        Button^ btnBack;
        TrackBar^ speedSlider;
        Label^ lblSpeed;
        bool isRunning;
        bool isDrawing;

        static const int CELL_SIZE = 10;

    public:
        LifeForm() {
            engine = gcnew LifeEngine();
            isRunning = false;
            isDrawing = false;
            InitializeComponent();
        }

    private:
        void InitializeComponent() {
            this->Text = L"Conway's Life";
            this->Size = Drawing::Size(950, 620);
            this->FormBorderStyle = FormBorderStyle::None;
            this->Dock = DockStyle::Fill;
            Theme::StyleForm(this);

            // Заголовок
            lblTitle = gcnew Label();
            lblTitle->Text = L"\x1F9CA Conway's Game of Life";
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
            btnBack->Click += gcnew EventHandler(this, &LifeForm::OnBack);
            this->Controls->Add(btnBack);

            // Информация
            lblGeneration = gcnew Label();
            lblGeneration->Text = L"Поколение: 0";
            lblGeneration->Font = Theme::Normal;
            lblGeneration->ForeColor = Theme::Text;
            lblGeneration->Location = Point(20, 45);
            lblGeneration->AutoSize = true;
            this->Controls->Add(lblGeneration);

            lblAlive = gcnew Label();
            lblAlive->Text = L"Живых: 0";
            lblAlive->Font = Theme::Normal;
            lblAlive->ForeColor = Theme::Success;
            lblAlive->Location = Point(200, 45);
            lblAlive->AutoSize = true;
            this->Controls->Add(lblAlive);

            // Панель сетки
            gridPanel = gcnew Panel();
            gridPanel->Location = Point(20, 70);
            gridPanel->Size = Drawing::Size(
                LifeEngine::WIDTH * CELL_SIZE + 2,
                LifeEngine::HEIGHT * CELL_SIZE + 2);
            gridPanel->BackColor = Color::FromArgb(25, 25, 28);
            gridPanel->BorderStyle = BorderStyle::FixedSingle;
            gridPanel->Paint += gcnew PaintEventHandler(this, &LifeForm::OnGridPaint);
            gridPanel->MouseDown += gcnew MouseEventHandler(this, &LifeForm::OnGridMouseDown);
            gridPanel->MouseMove += gcnew MouseEventHandler(this, &LifeForm::OnGridMouseMove);
            gridPanel->MouseUp += gcnew MouseEventHandler(this, &LifeForm::OnGridMouseUp);
            this->Controls->Add(gridPanel);

            // Включаем двойную буферизацию
            auto flags = System::Reflection::BindingFlags::Instance |
                         System::Reflection::BindingFlags::NonPublic;
            auto method = (gridPanel->GetType())->GetMethod("SetStyle", flags);
            if (method != nullptr) {
                method->Invoke(gridPanel, gcnew array<Object^>{
                    (Object^)(int)(ControlStyles::DoubleBuffer |
                                    ControlStyles::UserPaint |
                                    ControlStyles::AllPaintingInWmPaint),
                    (Object^)true
                });
            }

            // Панель управления (справа)
            int panelX = LifeEngine::WIDTH * CELL_SIZE + 50;

            btnStart = gcnew Button();
            btnStart->Text = L"\x25B6 Старт";
            btnStart->Size = Drawing::Size(130, 38);
            btnStart->Location = Point(panelX, 70);
            Theme::StyleButton(btnStart);
            btnStart->Click += gcnew EventHandler(this, &LifeForm::OnStart);
            this->Controls->Add(btnStart);

            btnStop = gcnew Button();
            btnStop->Text = L"\x25A0 Стоп";
            btnStop->Size = Drawing::Size(130, 38);
            btnStop->Location = Point(panelX, 118);
            Theme::StyleButton(btnStop);
            btnStop->BackColor = Theme::Error;
            btnStop->Click += gcnew EventHandler(this, &LifeForm::OnStopSim);
            this->Controls->Add(btnStop);

            btnClear = gcnew Button();
            btnClear->Text = L"\x2716 Очистить";
            btnClear->Size = Drawing::Size(130, 38);
            btnClear->Location = Point(panelX, 166);
            Theme::StyleButton(btnClear);
            btnClear->BackColor = Theme::Border;
            btnClear->Click += gcnew EventHandler(this, &LifeForm::OnClear);
            this->Controls->Add(btnClear);

            btnRandom = gcnew Button();
            btnRandom->Text = L"\x1F3B2 Случайно";
            btnRandom->Size = Drawing::Size(130, 38);
            btnRandom->Location = Point(panelX, 214);
            Theme::StyleButton(btnRandom);
            btnRandom->BackColor = Color::FromArgb(100, 80, 160);
            btnRandom->Click += gcnew EventHandler(this, &LifeForm::OnRandom);
            this->Controls->Add(btnRandom);

            // Ползунок скорости
            Label^ lblSpeedTitle = gcnew Label();
            lblSpeedTitle->Text = L"Скорость:";
            lblSpeedTitle->Font = Theme::Normal;
            lblSpeedTitle->ForeColor = Theme::Text;
            lblSpeedTitle->Location = Point(panelX, 270);
            lblSpeedTitle->AutoSize = true;
            this->Controls->Add(lblSpeedTitle);

            speedSlider = gcnew TrackBar();
            speedSlider->Location = Point(panelX, 295);
            speedSlider->Size = Drawing::Size(180, 45);
            speedSlider->Minimum = 1;
            speedSlider->Maximum = 20;
            speedSlider->Value = 10;
            speedSlider->TickFrequency = 2;
            speedSlider->BackColor = Theme::Background;
            speedSlider->ValueChanged += gcnew EventHandler(this, &LifeForm::OnSpeedChanged);
            this->Controls->Add(speedSlider);

            lblSpeed = gcnew Label();
            lblSpeed->Text = L"100 мс";
            lblSpeed->Font = Theme::Normal;
            lblSpeed->ForeColor = Theme::Accent;
            lblSpeed->Location = Point(panelX + 130, 270);
            lblSpeed->AutoSize = true;
            this->Controls->Add(lblSpeed);

            // Подсказки
            Label^ lblHint = gcnew Label();
            lblHint->Text = L"Кликните по сетке,\nчтобы оживить клетки.\nЗатем нажмите «Старт».";
            lblHint->Font = Theme::Normal;
            lblHint->ForeColor = Theme::Border;
            lblHint->Location = Point(panelX, 360);
            lblHint->Size = Drawing::Size(200, 80);
            this->Controls->Add(lblHint);

            // Правила
            Label^ lblRules = gcnew Label();
            lblRules->Text = L"Правила Конвея:\n" +
                L"- Живая клетка с 2-3\n  соседями выживает\n" +
                L"- Мёртвая клетка с 3\n  соседями оживает\n" +
                L"- Иначе клетка умирает";
            lblRules->Font = gcnew Font("Segoe UI", 9);
            lblRules->ForeColor = Theme::Text;
            lblRules->Location = Point(panelX, 450);
            lblRules->Size = Drawing::Size(200, 120);
            this->Controls->Add(lblRules);

            // Таймер
            simTimer = gcnew Timer();
            simTimer->Interval = 100;
            simTimer->Tick += gcnew EventHandler(this, &LifeForm::OnTick);
        }

        // Отрисовка сетки
        void OnGridPaint(Object^ sender, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            SolidBrush^ aliveBrush = gcnew SolidBrush(Theme::CellAlive);
            Pen^ gridPen = gcnew Pen(Color::FromArgb(40, 60, 60, 65), 1);

            for (int x = 0; x < LifeEngine::WIDTH; x++) {
                for (int y = 0; y < LifeEngine::HEIGHT; y++) {
                    int px = x * CELL_SIZE;
                    int py = y * CELL_SIZE;
                    if (engine->World[x, y]) {
                        g->FillRectangle(aliveBrush, px, py, CELL_SIZE - 1, CELL_SIZE - 1);
                    }
                    g->DrawRectangle(gridPen, px, py, CELL_SIZE, CELL_SIZE);
                }
            }

            delete aliveBrush;
            delete gridPen;
        }

        // Обработка кликов по сетке
        void OnGridMouseDown(Object^ sender, MouseEventArgs^ e) {
            if (isRunning) return;
            isDrawing = true;
            ToggleCellAt(e->X, e->Y);
        }

        void OnGridMouseMove(Object^ sender, MouseEventArgs^ e) {
            if (!isDrawing || isRunning) return;
            int cx = e->X / CELL_SIZE;
            int cy = e->Y / CELL_SIZE;
            if (cx >= 0 && cx < LifeEngine::WIDTH && cy >= 0 && cy < LifeEngine::HEIGHT) {
                engine->SetCell(cx, cy, true);
                UpdateInfo();
                gridPanel->Invalidate();
            }
        }

        void OnGridMouseUp(Object^ sender, MouseEventArgs^ e) {
            isDrawing = false;
        }

        void ToggleCellAt(int mx, int my) {
            int cx = mx / CELL_SIZE;
            int cy = my / CELL_SIZE;
            engine->ToggleCell(cx, cy);
            UpdateInfo();
            gridPanel->Invalidate();
        }

        void UpdateInfo() {
            lblGeneration->Text = L"Поколение: " + engine->Generation;
            lblAlive->Text = L"Живых: " + engine->AliveCells;
        }

        void OnTick(Object^ sender, EventArgs^ e) {
            engine->Step();
            UpdateInfo();
            gridPanel->Invalidate();
        }

        void OnStart(Object^ sender, EventArgs^ e) {
            isRunning = true;
            simTimer->Start();
        }

        void OnStopSim(Object^ sender, EventArgs^ e) {
            isRunning = false;
            simTimer->Stop();
        }

        void OnClear(Object^ sender, EventArgs^ e) {
            simTimer->Stop();
            isRunning = false;
            engine->Clear();
            UpdateInfo();
            gridPanel->Invalidate();
        }

        void OnRandom(Object^ sender, EventArgs^ e) {
            simTimer->Stop();
            isRunning = false;
            engine->Randomize();
            UpdateInfo();
            gridPanel->Invalidate();
        }

        void OnSpeedChanged(Object^ sender, EventArgs^ e) {
            int ms = (21 - speedSlider->Value) * 20;
            simTimer->Interval = Math::Max(20, ms);
            lblSpeed->Text = ms + L" мс";
        }

        void OnBack(Object^ sender, EventArgs^ e) {
            simTimer->Stop();
            this->Parent->Controls->Remove(this);
        }
    };
}
