#pragma once
// ============================================================
// LifeLogic.h — Логика игры «Жизнь» Конвея
// ============================================================

using namespace System;

namespace ConwaysLife {

    ref class LifeEngine {
    public:
        static const int WIDTH = 50;
        static const int HEIGHT = 50;

        array<bool, 2>^ World;       // текущее состояние
        int Generation;               // номер поколения
        int AliveCells;               // количество живых клеток

        LifeEngine() {
            World = gcnew array<bool, 2>(WIDTH, HEIGHT);
            Generation = 0;
            AliveCells = 0;
        }

        // Подсчёт живых соседей с учётом границ
        int CountNeighbors(int x, int y) {
            int count = 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) continue;
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                        if (World[nx, ny]) count++;
                    }
                }
            }
            return count;
        }

        // Один шаг симуляции
        void Step() {
            auto newWorld = gcnew array<bool, 2>(WIDTH, HEIGHT);
            AliveCells = 0;

            for (int x = 0; x < WIDTH; x++) {
                for (int y = 0; y < HEIGHT; y++) {
                    int neighbors = CountNeighbors(x, y);
                    bool alive = World[x, y];

                    // Правила Конвея:
                    // 1. Живая клетка с 2-3 соседями выживает
                    // 2. Мёртвая клетка с ровно 3 соседями оживает
                    // 3. В остальных случаях клетка умирает
                    if (alive && (neighbors == 2 || neighbors == 3)) {
                        newWorld[x, y] = true;
                        AliveCells++;
                    }
                    else if (!alive && neighbors == 3) {
                        newWorld[x, y] = true;
                        AliveCells++;
                    }
                }
            }

            World = newWorld;
            Generation++;
        }

        // Переключение состояния клетки
        void ToggleCell(int x, int y) {
            if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                World[x, y] = !World[x, y];
                RecountAlive();
            }
        }

        // Установить клетку живой
        void SetCell(int x, int y, bool alive) {
            if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                World[x, y] = alive;
            }
        }

        // Очистка поля
        void Clear() {
            World = gcnew array<bool, 2>(WIDTH, HEIGHT);
            Generation = 0;
            AliveCells = 0;
        }

        // Случайное заполнение
        void Randomize() {
            Random^ rng = gcnew Random();
            AliveCells = 0;
            for (int x = 0; x < WIDTH; x++) {
                for (int y = 0; y < HEIGHT; y++) {
                    World[x, y] = rng->NextDouble() < 0.3;
                    if (World[x, y]) AliveCells++;
                }
            }
            Generation = 0;
        }

    private:
        void RecountAlive() {
            AliveCells = 0;
            for (int x = 0; x < WIDTH; x++)
                for (int y = 0; y < HEIGHT; y++)
                    if (World[x, y]) AliveCells++;
        }
    };
}
