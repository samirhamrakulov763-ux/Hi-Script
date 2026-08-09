#pragma once
// ============================================================
// RobotLogic.h — Логика робота и парсер команд
// ============================================================

using namespace System;
using namespace System::Collections::Generic;

namespace RobotInterpreter {

    // Направления робота
    enum class Direction { Up = 0, Right = 1, Down = 2, Left = 3 };

    // Типы команд
    enum class CommandType { Forward, Left, Right, Loop };

    // Команда робота
    ref class Command {
    public:
        CommandType Type;
        int LoopCount;                    // количество повторений (для LOOP)
        List<Command^>^ Body;            // тело цикла (для LOOP)

        Command(CommandType type) : Type(type), LoopCount(0) {
            Body = gcnew List<Command^>();
        }
    };

    // Класс робота
    ref class Robot {
    private:
        static const int GRID_SIZE = 10;

    public:
        int X, Y;                         // позиция на сетке
        Direction Dir;                    // текущее направление
        List<Drawing::Point>^ Trail;     // след робота

        Robot() {
            Reset();
        }

        // Сброс в начальное состояние
        void Reset() {
            X = 0;
            Y = 0;
            Dir = Direction::Up;
            Trail = gcnew List<Drawing::Point>();
            Trail->Add(Drawing::Point(X, Y));
        }

        // Движение вперёд
        bool MoveForward() {
            int nx = X, ny = Y;
            switch (Dir) {
                case Direction::Up:    ny--; break;
                case Direction::Right: nx++; break;
                case Direction::Down:  ny++; break;
                case Direction::Left:  nx--; break;
            }
            if (nx >= 0 && nx < GRID_SIZE && ny >= 0 && ny < GRID_SIZE) {
                X = nx; Y = ny;
                Trail->Add(Drawing::Point(X, Y));
                return true;
            }
            return false;
        }

        // Поворот налево
        void TurnLeft() {
            Dir = (Direction)(((int)Dir + 3) % 4);
        }

        // Поворот направо
        void TurnRight() {
            Dir = (Direction)(((int)Dir + 1) % 4);
        }
    };

    // Парсер команд
    ref class CommandParser {
    public:
        // Разбор текста в список команд
        static List<Command^>^ Parse(String^ text) {
            auto lines = text->Replace("\r\n", "\n")->Split('\n');
            auto tokens = gcnew List<String^>();
            for each (String^ line in lines) {
                String^ trimmed = line->Trim();
                if (trimmed->Length > 0)
                    tokens->Add(trimmed);
            }
            int index = 0;
            return ParseBlock(tokens, index);
        }

    private:
        // Рекурсивный разбор блока команд
        static List<Command^>^ ParseBlock(List<String^>^ tokens, int% index) {
            auto commands = gcnew List<Command^>();
            while (index < tokens->Count) {
                String^ token = tokens[index]->ToUpper()->Trim();

                if (token == "}" || token->EndsWith("}")) {
                    index++;
                    break;
                }
                else if (token == "FORWARD") {
                    commands->Add(gcnew Command(CommandType::Forward));
                    index++;
                }
                else if (token == "LEFT") {
                    commands->Add(gcnew Command(CommandType::Left));
                    index++;
                }
                else if (token == "RIGHT") {
                    commands->Add(gcnew Command(CommandType::Right));
                    index++;
                }
                else if (token->StartsWith("LOOP")) {
                    auto cmd = gcnew Command(CommandType::Loop);
                    // Извлечение числа повторений
                    String^ rest = tokens[index]->Trim()->Substring(4)->Trim();
                    // Удаляем '{' если на той же строке
                    rest = rest->Replace("{", "")->Trim();
                    int count = 1;
                    Int32::TryParse(rest, count);
                    cmd->LoopCount = Math::Max(1, count);
                    index++;
                    // Если '{' на следующей строке, пропустить
                    if (index < tokens->Count && tokens[index]->Trim() == "{")
                        index++;
                    cmd->Body = ParseBlock(tokens, index);
                    commands->Add(cmd);
                }
                else {
                    index++; // пропуск неизвестных команд
                }
            }
            return commands;
        }
    };

    // Развёртка команд в плоский список шагов для анимации
    ref class CommandFlattener {
    public:
        static List<Command^>^ Flatten(List<Command^>^ commands) {
            auto result = gcnew List<Command^>();
            FlattenRecursive(commands, result);
            return result;
        }

    private:
        static void FlattenRecursive(List<Command^>^ commands, List<Command^>^ result) {
            for each (Command^ cmd in commands) {
                if (cmd->Type == CommandType::Loop) {
                    for (int i = 0; i < cmd->LoopCount; i++) {
                        FlattenRecursive(cmd->Body, result);
                    }
                }
                else {
                    result->Add(cmd);
                }
            }
        }
    };
}
