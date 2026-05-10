#pragma once
// ============================================================
// RPGForm.h — Форма «Terminal RPG»
// ============================================================

#include "../Theme.h"
#include "RPGLogic.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace TerminalRPG {

    public ref class RPGForm : public Form {
    private:
        RPGEngine^ engine;

        // Элементы UI
        Label^ lblTitle;
        TextBox^ txtOutput;
        TextBox^ txtInput;
        Button^ btnSend;
        Button^ btnBack;
        Label^ lblHP;
        Label^ lblLevel;
        Panel^ statusBar;

    public:
        RPGForm() {
            engine = gcnew RPGEngine();
            InitializeComponent();
            PrintWelcome();
        }

    private:
        void InitializeComponent() {
            this->Text = L"Terminal RPG";
            this->Size = Drawing::Size(950, 620);
            this->FormBorderStyle = FormBorderStyle::None;
            this->Dock = DockStyle::Fill;
            Theme::StyleForm(this);

            // Заголовок
            lblTitle = gcnew Label();
            lblTitle->Text = L"\x2694 Terminal RPG";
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
            btnBack->Click += gcnew EventHandler(this, &RPGForm::OnBack);
            this->Controls->Add(btnBack);

            // Статус-бар
            statusBar = gcnew Panel();
            statusBar->Size = Drawing::Size(900, 30);
            statusBar->Location = Point(20, 45);
            statusBar->BackColor = Theme::Panel;
            statusBar->BorderStyle = BorderStyle::FixedSingle;
            this->Controls->Add(statusBar);

            lblHP = gcnew Label();
            lblHP->Text = L"HP: 100/100";
            lblHP->Font = Theme::Code;
            lblHP->ForeColor = Theme::Success;
            lblHP->Location = Point(10, 5);
            lblHP->AutoSize = true;
            statusBar->Controls->Add(lblHP);

            lblLevel = gcnew Label();
            lblLevel->Text = L"Уровень: 1 | XP: 0/50";
            lblLevel->Font = Theme::Code;
            lblLevel->ForeColor = Theme::Accent;
            lblLevel->Location = Point(200, 5);
            lblLevel->AutoSize = true;
            statusBar->Controls->Add(lblLevel);

            // Терминальный вывод
            txtOutput = gcnew TextBox();
            txtOutput->Multiline = true;
            txtOutput->ReadOnly = true;
            txtOutput->ScrollBars = ScrollBars::Vertical;
            txtOutput->Location = Point(20, 80);
            txtOutput->Size = Drawing::Size(900, 440);
            txtOutput->BackColor = Color::Black;
            txtOutput->ForeColor = Color::FromArgb(0, 200, 0); // зелёный терминал
            txtOutput->Font = Theme::Terminal;
            txtOutput->WordWrap = true;
            this->Controls->Add(txtOutput);

            // Строка ввода
            txtInput = gcnew TextBox();
            txtInput->Location = Point(20, 530);
            txtInput->Size = Drawing::Size(780, 30);
            txtInput->BackColor = Color::FromArgb(20, 20, 20);
            txtInput->ForeColor = Color::FromArgb(0, 255, 0);
            txtInput->Font = Theme::Terminal;
            txtInput->KeyDown += gcnew KeyEventHandler(this, &RPGForm::OnInputKeyDown);
            this->Controls->Add(txtInput);

            // Кнопка отправки
            btnSend = gcnew Button();
            btnSend->Text = L"Send";
            btnSend->Size = Drawing::Size(130, 30);
            btnSend->Location = Point(810, 530);
            Theme::StyleButton(btnSend);
            btnSend->Click += gcnew EventHandler(this, &RPGForm::OnSend);
            this->Controls->Add(btnSend);
        }

        void PrintWelcome() {
            String^ welcome =
                L"========================================\r\n" +
                L"   TERMINAL RPG — Подземелье Теней\r\n" +
                L"========================================\r\n" +
                L"\r\n" +
                L"Добро пожаловать, " + engine->Player->Name + L"!\r\n" +
                L"Вы стоите у входа в древнее подземелье.\r\n" +
                L"Исследуйте его, сражайтесь с монстрами\r\n" +
                L"и найдите сокровище!\r\n" +
                L"\r\n" +
                L"Наберите 'help' для списка команд.\r\n" +
                L"Наберите 'look' для осмотра.\r\n" +
                L"----------------------------------------\r\n";

            AppendText(welcome);
            // Автоматический осмотр начальной комнаты
            String^ lookResult = engine->ProcessCommand("look");
            AppendText(lookResult + "\r\n");
        }

        void AppendText(String^ text) {
            txtOutput->AppendText(text + "\r\n");
            txtOutput->SelectionStart = txtOutput->TextLength;
            txtOutput->ScrollToCaret();
        }

        void UpdateStatus() {
            lblHP->Text = L"HP: " + engine->Player->HP + L"/" + engine->Player->MaxHP;
            lblHP->ForeColor = (engine->Player->HP < engine->Player->MaxHP / 3)
                ? Theme::Error : Theme::Success;
            lblLevel->Text = L"Уровень: " + engine->Player->Level +
                L" | XP: " + engine->Player->XP + L"/" + (engine->Player->Level * 50);
        }

        void ProcessInput() {
            String^ input = txtInput->Text->Trim();
            if (String::IsNullOrEmpty(input)) return;

            AppendText(L"> " + input);
            txtInput->Clear();

            String^ result = engine->ProcessCommand(input);
            AppendText(result);
            AppendText(L"");
            UpdateStatus();
        }

        void OnSend(Object^ sender, EventArgs^ e) {
            ProcessInput();
            txtInput->Focus();
        }

        void OnInputKeyDown(Object^ sender, KeyEventArgs^ e) {
            if (e->KeyCode == Keys::Enter) {
                e->SuppressKeyPress = true;
                ProcessInput();
            }
        }

        void OnBack(Object^ sender, EventArgs^ e) {
            this->Parent->Controls->Remove(this);
        }
    };
}
