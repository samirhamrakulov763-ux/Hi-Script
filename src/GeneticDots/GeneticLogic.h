#pragma once
// ============================================================
// GeneticLogic.h — Генетический алгоритм: точки, популяция
// ============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

namespace GeneticDots {

    // Одна точка (особь)
    ref class Dot {
    public:
        array<PointF>^ Genome;       // геном — массив векторов ускорения
        PointF Position;              // текущая позиция
        PointF Velocity;              // текущая скорость
        float Fitness;                // приспособленность
        bool Dead;                    // мертва ли точка
        bool ReachedGoal;            // достигла ли цели
        int Step;                     // текущий шаг

        static const int GENOME_SIZE = 200;

        Dot(PointF startPos) {
            Position = startPos;
            Velocity = PointF(0, 0);
            Fitness = 0;
            Dead = false;
            ReachedGoal = false;
            Step = 0;
            Genome = gcnew array<PointF>(GENOME_SIZE);
            Randomize();
        }

        // Создание копии с тем же геномом
        Dot^ Clone(PointF startPos) {
            auto d = gcnew Dot(startPos);
            for (int i = 0; i < GENOME_SIZE; i++)
                d->Genome[i] = this->Genome[i];
            return d;
        }

        // Случайная инициализация генома
        void Randomize() {
            Random^ rnd = gcnew Random();
            for (int i = 0; i < GENOME_SIZE; i++) {
                float angle = (float)(rnd->NextDouble() * Math::PI * 2);
                Genome[i] = PointF((float)Math::Cos(angle), (float)Math::Sin(angle));
            }
        }

        // Один шаг движения
        void Move(int areaWidth, int areaHeight) {
            if (Dead || ReachedGoal) return;
            if (Step >= GENOME_SIZE) { Dead = true; return; }

            PointF acc = Genome[Step];
            Velocity = PointF(Velocity.X + acc.X, Velocity.Y + acc.Y);

            // Ограничение скорости
            float maxSpeed = 4.0f;
            float speed = (float)Math::Sqrt(Velocity.X * Velocity.X + Velocity.Y * Velocity.Y);
            if (speed > maxSpeed) {
                Velocity = PointF(Velocity.X / speed * maxSpeed, Velocity.Y / speed * maxSpeed);
            }

            Position = PointF(Position.X + Velocity.X, Position.Y + Velocity.Y);
            Step++;

            // Проверка границ
            if (Position.X < 0 || Position.X > areaWidth ||
                Position.Y < 0 || Position.Y > areaHeight) {
                Dead = true;
            }
        }

        // Расчёт приспособленности
        void CalculateFitness(PointF goal) {
            float dx = Position.X - goal.X;
            float dy = Position.Y - goal.Y;
            float dist = (float)Math::Sqrt(dx * dx + dy * dy);

            if (ReachedGoal) {
                Fitness = 10000.0f / (float)(Step * Step);
            }
            else {
                Fitness = 1.0f / (dist * dist + 1.0f);
            }
        }
    };

    // Препятствие
    ref class Obstacle {
    public:
        Rectangle Bounds;
        Obstacle(int x, int y, int w, int h) : Bounds(x, y, w, h) {}
    };

    // Популяция точек
    ref class Population {
    private:
        static Random^ rng = gcnew Random();

    public:
        array<Dot^>^ Dots;
        int Generation;
        float BestFitness;
        PointF StartPos;
        PointF Goal;
        int AreaWidth, AreaHeight;
        List<Obstacle^>^ Obstacles;

        Population(int size, PointF start, PointF goal, int w, int h) {
            StartPos = start;
            Goal = goal;
            AreaWidth = w;
            AreaHeight = h;
            Generation = 1;
            BestFitness = 0;
            Obstacles = gcnew List<Obstacle^>();
            // Добавляем препятствие по центру
            Obstacles->Add(gcnew Obstacle(w / 4, h / 2 - 10, w / 2, 20));

            Dots = gcnew array<Dot^>(size);
            for (int i = 0; i < size; i++)
                Dots[i] = gcnew Dot(start);
        }

        // Обновление всех точек
        bool Update() {
            bool allDone = true;
            for each (Dot^ d in Dots) {
                if (!d->Dead && !d->ReachedGoal) {
                    d->Move(AreaWidth, AreaHeight);
                    // Проверка цели
                    float dx = d->Position.X - Goal.X;
                    float dy = d->Position.Y - Goal.Y;
                    if (Math::Sqrt(dx * dx + dy * dy) < 10)
                        d->ReachedGoal = true;
                    // Проверка препятствий
                    for each (Obstacle^ obs in Obstacles) {
                        if (obs->Bounds.Contains((int)d->Position.X, (int)d->Position.Y))
                            d->Dead = true;
                    }
                    if (!d->Dead && !d->ReachedGoal)
                        allDone = false;
                }
            }
            return allDone;
        }

        // Естественный отбор и создание нового поколения
        void NaturalSelection() {
            // Расчёт приспособленности
            float totalFitness = 0;
            BestFitness = 0;
            for each (Dot^ d in Dots) {
                d->CalculateFitness(Goal);
                totalFitness += d->Fitness;
                if (d->Fitness > BestFitness)
                    BestFitness = d->Fitness;
            }

            // Отбор родителей методом рулетки и скрещивание
            auto newDots = gcnew array<Dot^>(Dots->Length);
            for (int i = 0; i < Dots->Length; i++) {
                Dot^ parent1 = SelectParent(totalFitness);
                Dot^ parent2 = SelectParent(totalFitness);
                newDots[i] = Crossover(parent1, parent2);
                Mutate(newDots[i]);
            }

            Dots = newDots;
            Generation++;
        }

        // Скрещивание двух родителей
        Dot^ Crossover(Dot^ p1, Dot^ p2) {
            auto child = gcnew Dot(StartPos);
            int mid = rng->Next(Dot::GENOME_SIZE);
            for (int i = 0; i < Dot::GENOME_SIZE; i++) {
                child->Genome[i] = (i < mid) ? p1->Genome[i] : p2->Genome[i];
            }
            return child;
        }

        // Мутация генома
        void Mutate(Dot^ d) {
            float mutationRate = 0.02f;
            for (int i = 0; i < Dot::GENOME_SIZE; i++) {
                if (rng->NextDouble() < mutationRate) {
                    float angle = (float)(rng->NextDouble() * Math::PI * 2);
                    d->Genome[i] = PointF((float)Math::Cos(angle), (float)Math::Sin(angle));
                }
            }
        }

    private:
        // Выбор родителя методом рулетки
        Dot^ SelectParent(float totalFitness) {
            float target = (float)(rng->NextDouble() * totalFitness);
            float running = 0;
            for each (Dot^ d in Dots) {
                running += d->Fitness;
                if (running >= target)
                    return d;
            }
            return Dots[Dots->Length - 1];
        }
    };
}
