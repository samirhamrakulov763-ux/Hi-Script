#pragma once
// ============================================================
// GeneticForm.h — Форма «Genetic Dots»
// ============================================================

#include "../Theme.h"
#include "GeneticLogic.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace GeneticDots {

    public ref class GeneticForm : public Form {
    private:
        Population^ population;
        Timer^ simTimer;
        Panel^ simPanel;
        Label^ lblGeneration;
        Label^ lblFitness;
        Label^ lblTitle;
        Button^ btnStart;
        Button^ btnReset;
        Button^ btnBack;
        bool isRunning;

        static const int SIM_WIDTH = 600;
        static const int SIM_HEIGHT = 450;
        static const int POP_SIZE = 50;

    public:
        GeneticForm() {
            isRunning = false;
            InitializeComponent();
            ResetSimulation();
        }

    private:
        void InitializeComponent() {
            this->Text = L"Genetic Dots";
            this->Size = Drawing::Size(950, 620);
            this->FormBorderStyle = FormBorderStyle::None;
            this->Dock = DockStyle::Fill;
            Theme::StyleForm(this);

            // Заголовок
            lblTitle = gcnew Label();
            lblTitle->Text = L"\x1F9EC Genetic Dots";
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
            btnBack->Click += gcnew EventHandler(this, &GeneticForm::OnBack);
            this->Controls->Add(btnBack);

            // Информационная панель
            lblGeneration = gcnew Label();
            lblGeneration->Text = L"Поколение: 1";
            lblGeneration->Font = Theme::Normal;
            lblGeneration->ForeColor = Theme::Text;
            lblGeneration->Location = Point(20, 45);
            lblGeneration->AutoSize = true;
            this->Controls->Add(lblGeneration);

            lblFitness = gcnew Label();
            lblFitness->Text = L"Лучшая приспособленность: 0.00";
            lblFitness->Font = Theme::Normal;
            lblFitness->ForeColor = Theme::Success;
            lblFitness->Location = Point(200, 45);
            lblFitness->AutoSize = true;
            this->Controls->Add(lblFitness);

            // Панель симуляции
            simPanel = gcnew Panel();
            simPanel->Location = Point(20, 75);
            simPanel->Size = Drawing::Size(SIM_WIDTH, SIM_HEIGHT);
            simPanel->BackColor = Color::FromArgb(25, 25, 28);
            simPanel->BorderStyle = BorderStyle::FixedSingle;
            simPanel->Paint += gcnew PaintEventHandler(this, &GeneticForm::OnSimPaint);
            this->Controls->Add(simPanel);

            // Включаем двойную буферизацию через рефлексию
            auto flags = System::Reflection::BindingFlags::Instance |
                         System::Reflection::BindingFlags::NonPublic;
            auto method = (simPanel->GetType())->GetMethod("SetStyle", flags);
            if (method != nullptr) {
                method->Invoke(simPanel, gcnew array<Object^>{
                    (Object^)(int)(ControlStyles::DoubleBuffer |
                                    ControlStyles::UserPaint |
                                    ControlStyles::AllPaintingInWmPaint),
                    (Object^)true
                });
            }

            // Кнопки управления
            btnStart = gcnew Button();
            btnStart->Text = L"\x25B6 Старт";
            btnStart->Size = Drawing::Size(120, 38);
            btnStart->Location = Point(650, 75);
            Theme::StyleButton(btnStart);
            btnStart->Click += gcnew EventHandler(this, &GeneticForm::OnStart);
            this->Controls->Add(btnStart);

            btnReset = gcnew Button();
            btnReset->Text = L"\x21BA Сброс";
            btnReset->Size = Drawing::Size(120, 38);
            btnReset->Location = Point(650, 125);
            Theme::StyleButton(btnReset);
            btnReset->BackColor = Theme::Border;
            btnReset->Click += gcnew EventHandler(this, &GeneticForm::OnReset);
            this->Controls->Add(btnReset);

            // Пояснения
            Label^ lblInfo = gcnew Label();
            lblInfo->Text = L"50 точек эволюционируют,\nчтобы достичь красной цели,\nобходя препятствие.\n\nИспользуется:\n- Отбор (рулетка)\n- Скрещивание\n- Мутация (2%)";
            lblInfo->Font = Theme::Normal;
            lblInfo->ForeColor = Theme::Text;
            lblInfo->Location = Point(650, 180);
            lblInfo->Size = Drawing::Size(250, 200);
            this->Controls->Add(lblInfo);

            // Таймер
            simTimer = gcnew Timer();
            simTimer->Interval = 16; // ~60 FPS
            simTimer->Tick += gcnew EventHandler(this, &GeneticForm::OnTick);
        }

        void ResetSimulation() {
            PointF start = PointF((float)(SIM_WIDTH / 2), (float)(SIM_HEIGHT - 30));
            PointF goal = PointF((float)(SIM_WIDTH / 2), 25.0f);
            population = gcnew Population(POP_SIZE, start, goal, SIM_WIDTH, SIM_HEIGHT);
            UpdateLabels();
        }

        // Отрисовка симуляции
        void OnSimPaint(Object^ sender, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;

            // Препятствия
            SolidBrush^ obsBrush = gcnew SolidBrush(Theme::Border);
            for each (Obstacle^ obs in population->Obstacles) {
                g->FillRectangle(obsBrush, obs->Bounds);
            }

            // Цель
            SolidBrush^ goalBrush = gcnew SolidBrush(Theme::GoalColor);
            g->FillEllipse(goalBrush, population->Goal.X - 8, population->Goal.Y - 8, 16, 16);

            // Точки
            SolidBrush^ dotBrush = gcnew SolidBrush(Theme::DotColor);
            SolidBrush^ deadBrush = gcnew SolidBrush(Color::FromArgb(80, 100, 100, 100));
            for each (Dot^ d in population->Dots) {
                if (d->Dead)
                    g->FillEllipse(deadBrush, d->Position.X - 3, d->Position.Y - 3, 6, 6);
                else
                    g->FillEllipse(dotBrush, d->Position.X - 4, d->Position.Y - 4, 8, 8);
            }

            // Старт
            SolidBrush^ startBrush = gcnew SolidBrush(Theme::Accent);
            g->FillEllipse(startBrush, population->StartPos.X - 5, population->StartPos.Y - 5, 10, 10);

            delete obsBrush;
            delete goalBrush;
            delete dotBrush;
            delete deadBrush;
            delete startBrush;
        }

        void UpdateLabels() {
            lblGeneration->Text = L"Поколение: " + population->Generation;
            lblFitness->Text = L"Лучшая приспособленность: " + population->BestFitness.ToString("F4");
        }

        // Тик симуляции
        void OnTick(Object^ sender, EventArgs^ e) {
            bool allDone = population->Update();
            simPanel->Invalidate();

            if (allDone) {
                population->NaturalSelection();
                UpdateLabels();
            }
        }

        void OnStart(Object^ sender, EventArgs^ e) {
            if (isRunning) {
                simTimer->Stop();
                btnStart->Text = L"\x25B6 Старт";
                isRunning = false;
            }
            else {
                simTimer->Start();
                btnStart->Text = L"\x23F8 Пауза";
                isRunning = true;
            }
        }

        void OnReset(Object^ sender, EventArgs^ e) {
            simTimer->Stop();
            isRunning = false;
            btnStart->Text = L"\x25B6 Старт";
            ResetSimulation();
            simPanel->Invalidate();
        }

        void OnBack(Object^ sender, EventArgs^ e) {
            simTimer->Stop();
            this->Parent->Controls->Remove(this);
        }
    };
}
