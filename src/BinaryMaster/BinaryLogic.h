#pragma once
// ============================================================
// BinaryLogic.h — Логика игры «Binary Master»
// ============================================================

using namespace System;

namespace BinaryMaster {

    ref class BinaryGame {
    private:
        Random^ rng;

    public:
        int CurrentNumber;        // текущее число (0-255)
        int Score;                // очки
        int Round;                // номер раунда
        int TimeLeft;             // оставшееся время (в десятых долях секунды)
        int MaxTime;              // максимальное время
        bool IsActive;            // идёт ли игра

        static const int TIME_PER_ROUND = 100; // 10 секунд (в десятых)

        BinaryGame() {
            rng = gcnew Random();
            Reset();
        }

        // Сброс игры
        void Reset() {
            Score = 0;
            Round = 0;
            IsActive = false;
            MaxTime = TIME_PER_ROUND;
            TimeLeft = MaxTime;
        }

        // Генерация нового числа
        void GenerateNewNumber() {
            CurrentNumber = rng->Next(0, 256);
            TimeLeft = MaxTime;
            Round++;
            IsActive = true;
        }

        // Проверка ответа игрока
        bool CheckAnswer(int playerAnswer) {
            if (playerAnswer == CurrentNumber) {
                Score += TimeLeft; // чем быстрее, тем больше очков
                return true;
            }
            return false;
        }

        // Уменьшение таймера (вызывается каждые 100мс)
        bool TimerTick() {
            if (!IsActive) return false;
            TimeLeft--;
            if (TimeLeft <= 0) {
                IsActive = false;
                return false; // время вышло
            }
            return true;
        }

        // Получение значения бита
        static bool GetBit(int number, int bit) {
            return ((number >> bit) & 1) == 1;
        }

        // Составление числа из битов
        static int BitsToNumber(array<bool>^ bits) {
            int result = 0;
            for (int i = 0; i < 8; i++) {
                if (bits[i]) result |= (1 << i);
            }
            return result;
        }
    };
}
