#pragma once
// ============================================================
// MainForm.h — Главное окно с навигацией между 5 мини-играми
// ============================================================

#include "Theme.h"
#include "RobotInterpreter/RobotForm.h"
#include "GeneticDots/GeneticForm.h"
#include "BinaryMaster/BinaryForm.h"
#include "ConwaysLife/LifeForm.h"
#include "TerminalRPG/RPGForm.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace ProgrammingLearningHub {

    public ref class MainForm : public Form {
    private:
        Panel^ menuPanel;        // панель главного меню
        Panel^ gameContainer;    // контейнер для текущей игры
        Label^ lblTitle;
        Label^ lblSubtitle;

        // Кнопки мини-игр
        Button^ btnRobot;
        Button^ btnGenetic;
        Button^ btnBinary;
        Button^ btnLife;
        Button^ btnRPG;

    public:
        MainForm() {
            InitializeComponent();
        }

    private:
        void InitializeComponent() {
            // Настройка главного окна
            this->Text = L"Programming Learning Hub";
            this->Size = Drawing::Size(960, 640);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->FormBorderStyle = FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            Theme::StyleForm(this);

            // Контейнер для игры (поверх всего)
            gameContainer = gcnew Panel();
            gameContainer->Dock = DockStyle::Fill;
            gameContainer->Visible = false;
            gameContainer->BackColor = Theme::Background;
            this->Controls->Add(gameContainer);

            // Панель главного меню
            menuPanel = gcnew Panel();
            menuPanel->Dock = DockStyle::Fill;
            menuPanel->BackColor = Theme::Background;
            this->Controls->Add(menuPanel);

            // Заголовок
            lblTitle = gcnew Label();
            lblTitle->Text = L"Programming Learning Hub";
            lblTitle->Font = Theme::Title;
            lblTitle->ForeColor = Theme::Accent;
            lblTitle->TextAlign = ContentAlignment::MiddleCenter;
            lblTitle->Size = Drawing::Size(920, 50);
            lblTitle->Location = Point(10, 25);
            menuPanel->Controls->Add(lblTitle);

            lblSubtitle = gcnew Label();
            lblSubtitle->Text = L"5 мини-игр для изучения программирования на C++";
            lblSubtitle->Font = Theme::Normal;
            lblSubtitle->ForeColor = Theme::Text;
            lblSubtitle->TextAlign = ContentAlignment::MiddleCenter;
            lblSubtitle->Size = Drawing::Size(920, 25);
            lblSubtitle->Location = Point(10, 75);
            menuPanel->Controls->Add(lblSubtitle);

            // Создаём кнопки мини-игр
            int startY = 130;
            int btnWidth = 860;
            int btnHeight = 80;
            int gap = 12;

            btnRobot = CreateGameButton(
                L"\x1F916  Robot Interpreter",
                L"Логика и парсинг — программируйте робота на сетке 10x10 командами FORWARD, LEFT, RIGHT, LOOP",
                Point(40, startY),
                Drawing::Size(btnWidth, btnHeight),
                gcnew EventHandler(this, &MainForm::OnRobot));

            btnGenetic = CreateGameButton(
                L"\x1F9EC  Genetic Dots",
                L"Алгоритмы ИИ — 50 точек эволюционируют с помощью генетического алгоритма, обходя препятствия",
                Point(40, startY + (btnHeight + gap) * 1),
                Drawing::Size(btnWidth, btnHeight),
                gcnew EventHandler(this, &MainForm::OnGenetic));

            btnBinary = CreateGameButton(
                L"\x1F4BB  Binary Master",
                L"Битовые операции — переводите десятичные числа в двоичную систему на скорость",
                Point(40, startY + (btnHeight + gap) * 2),
                Drawing::Size(btnWidth, btnHeight),
                gcnew EventHandler(this, &MainForm::OnBinary));

            btnLife = CreateGameButton(
                L"\x1F9CA  Conway's Game of Life",
                L"Массивы и оптимизация — клеточный автомат на сетке 50x50 с правилами Конвея",
                Point(40, startY + (btnHeight + gap) * 3),
                Drawing::Size(btnWidth, btnHeight),
                gcnew EventHandler(this, &MainForm::OnLife));

            btnRPG = CreateGameButton(
                L"\x2694  Terminal RPG",
                L"Структуры данных — текстовая RPG с инвентарём, боями и исследованием подземелья",
                Point(40, startY + (btnHeight + gap) * 4),
                Drawing::Size(btnWidth, btnHeight),
                gcnew EventHandler(this, &MainForm::OnRPG));

            // Футер
            Label^ lblFooter = gcnew Label();
            lblFooter->Text = L"C++/CLI \x2022 Windows Forms \x2022 GDI+ \x2022 Dark Mode";
            lblFooter->Font = gcnew Font("Segoe UI", 9);
            lblFooter->ForeColor = Theme::Border;
            lblFooter->TextAlign = ContentAlignment::MiddleCenter;
            lblFooter->Size = Drawing::Size(920, 20);
            lblFooter->Location = Point(10, 590);
            menuPanel->Controls->Add(lblFooter);
        }

        // Создание стилизованной кнопки для мини-игры
        Button^ CreateGameButton(String^ title, String^ description,
                                  Point location, Drawing::Size size, EventHandler^ handler) {
            Button^ btn = gcnew Button();
            btn->Text = title + L"\n" + description;
            btn->Location = location;
            btn->Size = size;
            btn->FlatStyle = FlatStyle::Flat;
            btn->FlatAppearance->BorderColor = Theme::Border;
            btn->FlatAppearance->BorderSize = 1;
            btn->FlatAppearance->MouseOverBackColor = Color::FromArgb(60, 60, 65);
            btn->BackColor = Theme::Panel;
            btn->ForeColor = Theme::Text;
            btn->Font = gcnew Font("Segoe UI", 10);
            btn->TextAlign = ContentAlignment::MiddleLeft;
            btn->Padding = System::Windows::Forms::Padding(15, 0, 0, 0);
            btn->Cursor = Cursors::Hand;
            btn->Click += handler;
            menuPanel->Controls->Add(btn);
            return btn;
        }

        // Показать игровую форму
        void ShowGame(Form^ gameForm) {
            menuPanel->Visible = false;
            gameContainer->Controls->Clear();
            gameContainer->Controls->Add(gameForm);
            gameContainer->Visible = true;
            gameForm->Show();

            // Подписка на удаление формы — возврат в меню
            gameContainer->ControlRemoved += gcnew ControlEventHandler(this, &MainForm::OnGameClosed);
        }

        void OnGameClosed(Object^ sender, ControlEventArgs^ e) {
            gameContainer->ControlRemoved -= gcnew ControlEventHandler(this, &MainForm::OnGameClosed);
            gameContainer->Visible = false;
            menuPanel->Visible = true;
        }

        // Обработчики кнопок
        void OnRobot(Object^ sender, EventArgs^ e) {
            ShowGame(gcnew RobotInterpreter::RobotForm());
        }

        void OnGenetic(Object^ sender, EventArgs^ e) {
            ShowGame(gcnew GeneticDots::GeneticForm());
        }

        void OnBinary(Object^ sender, EventArgs^ e) {
            ShowGame(gcnew BinaryMaster::BinaryForm());
        }

        void OnLife(Object^ sender, EventArgs^ e) {
            ShowGame(gcnew ConwaysLife::LifeForm());
        }

        void OnRPG(Object^ sender, EventArgs^ e) {
            ShowGame(gcnew TerminalRPG::RPGForm());
        }
    };
}
