#pragma once
// ============================================================
// BinaryForm.h — Форма «Binary Master»
// ============================================================

#include "../Theme.h"
#include "BinaryLogic.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace BinaryMaster {

    public ref class BinaryForm : public Form {
    private:
        BinaryGame^ game;
        Timer^ gameTimer;

        // Элементы UI
        Label^ lblTitle;
        Label^ lblNumber;
        Label^ lblScore;
        Label^ lblRound;
        Label^ lblResult;
        Label^ lblBinary;
        ProgressBar^ progressTime;
        array<CheckBox^>^ bitChecks;
        Button^ btnCheck;
        Button^ btnStart;
        Button^ btnBack;
        Panel^ bitsPanel;

    public:
        BinaryForm() {
            game = gcnew BinaryGame();
            InitializeComponent();
        }

    private:
        void InitializeComponent() {
            this->Text = L"Binary Master";
            this->Size = Drawing::Size(950, 620);
            this->FormBorderStyle = FormBorderStyle::None;
            this->Dock = DockStyle::Fill;
            Theme::StyleForm(this);

            // Заголовок
            lblTitle = gcnew Label();
            lblTitle->Text = L"\x1F4BB Binary Master";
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
            btnBack->Click += gcnew EventHandler(this, &BinaryForm::OnBack);
            this->Controls->Add(btnBack);

            // Число для перевода
            lblNumber = gcnew Label();
            lblNumber->Text = L"---";
            lblNumber->Font = Theme::Big;
            lblNumber->ForeColor = Theme::Accent;
            lblNumber->TextAlign = ContentAlignment::MiddleCenter;
            lblNumber->Size = Drawing::Size(300, 80);
            lblNumber->Location = Point(325, 60);
            this->Controls->Add(lblNumber);

            Label^ lblHint = gcnew Label();
            lblHint->Text = L"Переведите это число в двоичную систему:";
            lblHint->Font = Theme::Normal;
            lblHint->ForeColor = Theme::Text;
            lblHint->TextAlign = ContentAlignment::MiddleCenter;
            lblHint->Size = Drawing::Size(400, 25);
            lblHint->Location = Point(275, 145);
            this->Controls->Add(lblHint);

            // Панель с битами
            bitsPanel = gcnew Panel();
            bitsPanel->Size = Drawing::Size(700, 100);
            bitsPanel->Location = Point(125, 185);
            bitsPanel->BackColor = Theme::Panel;
            bitsPanel->BorderStyle = BorderStyle::FixedSingle;
            this->Controls->Add(bitsPanel);

            // Подписи разрядов
            bitChecks = gcnew array<CheckBox^>(8);
            for (int i = 7; i >= 0; i--) {
                int visualIdx = 7 - i;

                // Подпись разряда
                Label^ lblBit = gcnew Label();
                lblBit->Text = L"2^" + i;
                lblBit->Font = gcnew Font("Segoe UI", 9);
                lblBit->ForeColor = Theme::Accent;
                lblBit->TextAlign = ContentAlignment::MiddleCenter;
                lblBit->Size = Drawing::Size(70, 20);
                lblBit->Location = Point(20 + visualIdx * 82, 5);
                bitsPanel->Controls->Add(lblBit);

                // Подпись значения
                Label^ lblVal = gcnew Label();
                lblVal->Text = ((int)Math::Pow(2, i)).ToString();
                lblVal->Font = gcnew Font("Segoe UI", 8);
                lblVal->ForeColor = Theme::Border;
                lblVal->TextAlign = ContentAlignment::MiddleCenter;
                lblVal->Size = Drawing::Size(70, 18);
                lblVal->Location = Point(20 + visualIdx * 82, 25);
                bitsPanel->Controls->Add(lblVal);

                // Переключатель бита
                bitChecks[i] = gcnew CheckBox();
                bitChecks[i]->Appearance = Appearance::Button;
                bitChecks[i]->Text = L"0";
                bitChecks[i]->Font = gcnew Font("Consolas", 16, FontStyle::Bold);
                bitChecks[i]->ForeColor = Theme::Text;
                bitChecks[i]->BackColor = Color::FromArgb(55, 55, 60);
                bitChecks[i]->FlatStyle = FlatStyle::Flat;
                bitChecks[i]->FlatAppearance->BorderColor = Theme::Border;
                bitChecks[i]->FlatAppearance->CheckedBackColor = Theme::Accent;
                bitChecks[i]->TextAlign = ContentAlignment::MiddleCenter;
                bitChecks[i]->Size = Drawing::Size(70, 40);
                bitChecks[i]->Location = Point(20 + visualIdx * 82, 48);
                bitChecks[i]->Tag = i;
                bitChecks[i]->CheckedChanged += gcnew EventHandler(this, &BinaryForm::OnBitChanged);
                bitsPanel->Controls->Add(bitChecks[i]);
            }

            // Текущее двоичное представление
            lblBinary = gcnew Label();
            lblBinary->Text = L"0b 0000 0000 = 0";
            lblBinary->Font = Theme::Code;
            lblBinary->ForeColor = Theme::Text;
            lblBinary->TextAlign = ContentAlignment::MiddleCenter;
            lblBinary->Size = Drawing::Size(400, 25);
            lblBinary->Location = Point(275, 295);
            this->Controls->Add(lblBinary);

            // Шкала времени
            progressTime = gcnew ProgressBar();
            progressTime->Size = Drawing::Size(700, 25);
            progressTime->Location = Point(125, 330);
            progressTime->Maximum = BinaryGame::TIME_PER_ROUND;
            progressTime->Value = BinaryGame::TIME_PER_ROUND;
            progressTime->Style = ProgressBarStyle::Continuous;
            this->Controls->Add(progressTime);

            Label^ lblTimeLbl = gcnew Label();
            lblTimeLbl->Text = L"Время:";
            lblTimeLbl->Font = Theme::Normal;
            lblTimeLbl->ForeColor = Theme::Text;
            lblTimeLbl->Location = Point(60, 332);
            lblTimeLbl->AutoSize = true;
            this->Controls->Add(lblTimeLbl);

            // Кнопки
            btnCheck = gcnew Button();
            btnCheck->Text = L"\x2714 Проверить";
            btnCheck->Size = Drawing::Size(160, 45);
            btnCheck->Location = Point(310, 380);
            Theme::StyleButton(btnCheck);
            btnCheck->Font = Theme::Heading;
            btnCheck->Click += gcnew EventHandler(this, &BinaryForm::OnCheck);
            btnCheck->Enabled = false;
            this->Controls->Add(btnCheck);

            btnStart = gcnew Button();
            btnStart->Text = L"\x25B6 Начать игру";
            btnStart->Size = Drawing::Size(160, 45);
            btnStart->Location = Point(500, 380);
            Theme::StyleButton(btnStart);
            btnStart->Font = Theme::Heading;
            btnStart->Click += gcnew EventHandler(this, &BinaryForm::OnStart);
            this->Controls->Add(btnStart);

            // Результат
            lblResult = gcnew Label();
            lblResult->Text = L"";
            lblResult->Font = Theme::Heading;
            lblResult->ForeColor = Theme::Success;
            lblResult->TextAlign = ContentAlignment::MiddleCenter;
            lblResult->Size = Drawing::Size(600, 30);
            lblResult->Location = Point(175, 440);
            this->Controls->Add(lblResult);

            // Счёт и раунд
            lblScore = gcnew Label();
            lblScore->Text = L"Очки: 0";
            lblScore->Font = Theme::Heading;
            lblScore->ForeColor = Theme::Accent;
            lblScore->Location = Point(125, 485);
            lblScore->AutoSize = true;
            this->Controls->Add(lblScore);

            lblRound = gcnew Label();
            lblRound->Text = L"Раунд: 0";
            lblRound->Font = Theme::Heading;
            lblRound->ForeColor = Theme::Text;
            lblRound->Location = Point(350, 485);
            lblRound->AutoSize = true;
            this->Controls->Add(lblRound);

            // Таймер
            gameTimer = gcnew Timer();
            gameTimer->Interval = 100;
            gameTimer->Tick += gcnew EventHandler(this, &BinaryForm::OnTimerTick);
        }

        void OnBitChanged(Object^ sender, EventArgs^ e) {
            CheckBox^ cb = safe_cast<CheckBox^>(sender);
            cb->Text = cb->Checked ? L"1" : L"0";
            UpdateBinaryLabel();
        }

        void UpdateBinaryLabel() {
            String^ binary = L"0b ";
            int value = 0;
            for (int i = 7; i >= 0; i--) {
                binary += bitChecks[i]->Checked ? L"1" : L"0";
                if (i == 4) binary += L" ";
                if (bitChecks[i]->Checked) value |= (1 << i);
            }
            lblBinary->Text = binary + L" = " + value;
        }

        void ClearBits() {
            for (int i = 0; i < 8; i++) {
                bitChecks[i]->Checked = false;
                bitChecks[i]->Text = L"0";
            }
            UpdateBinaryLabel();
        }

        void OnStart(Object^ sender, EventArgs^ e) {
            game->Reset();
            NextRound();
        }

        void NextRound() {
            ClearBits();
            game->GenerateNewNumber();
            lblNumber->Text = game->CurrentNumber.ToString();
            lblResult->Text = L"";
            progressTime->Value = game->MaxTime;
            btnCheck->Enabled = true;
            lblScore->Text = L"Очки: " + game->Score;
            lblRound->Text = L"Раунд: " + game->Round;
            gameTimer->Start();
        }

        void OnCheck(Object^ sender, EventArgs^ e) {
            if (!game->IsActive) return;

            auto bits = gcnew array<bool>(8);
            for (int i = 0; i < 8; i++)
                bits[i] = bitChecks[i]->Checked;

            int answer = BinaryGame::BitsToNumber(bits);
            if (game->CheckAnswer(answer)) {
                lblResult->Text = L"\x2714 Верно! +" + game->TimeLeft + L" очков";
                lblResult->ForeColor = Theme::Success;
                gameTimer->Stop();
                lblScore->Text = L"Очки: " + game->Score;
                // Следующий раунд через 1 секунду
                Timer^ delayTimer = gcnew Timer();
                delayTimer->Interval = 1000;
                delayTimer->Tick += gcnew EventHandler(this, &BinaryForm::OnNextRound);
                delayTimer->Start();
            }
            else {
                lblResult->Text = L"\x2718 Неверно! Правильный ответ: " +
                    Convert::ToString(game->CurrentNumber, 2)->PadLeft(8, '0');
                lblResult->ForeColor = Theme::Error;
            }
        }

        void OnNextRound(Object^ sender, EventArgs^ e) {
            Timer^ t = safe_cast<Timer^>(sender);
            t->Stop();
            NextRound();
        }

        void OnTimerTick(Object^ sender, EventArgs^ e) {
            if (!game->TimerTick()) {
                gameTimer->Stop();
                btnCheck->Enabled = false;
                lblResult->Text = L"\x231B Время вышло! Ответ: " +
                    Convert::ToString(game->CurrentNumber, 2)->PadLeft(8, '0');
                lblResult->ForeColor = Theme::Error;
                // Следующий раунд через 2 секунды
                Timer^ delayTimer = gcnew Timer();
                delayTimer->Interval = 2000;
                delayTimer->Tick += gcnew EventHandler(this, &BinaryForm::OnNextRound);
                delayTimer->Start();
            }
            progressTime->Value = Math::Max(0, game->TimeLeft);
        }

        void OnBack(Object^ sender, EventArgs^ e) {
            gameTimer->Stop();
            this->Parent->Controls->Remove(this);
        }
    };
}
