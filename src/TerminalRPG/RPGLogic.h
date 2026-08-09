#pragma once
// ============================================================
// RPGLogic.h — Логика текстовой RPG
// ============================================================

using namespace System;
using namespace System::Collections::Generic;

namespace TerminalRPG {

    // Предмет
    ref class Item {
    public:
        String^ Name;
        String^ Type;     // weapon, armor, potion
        int Value;         // урон / защита / лечение
        String^ Description;

        Item(String^ name, String^ type, int value, String^ desc) {
            Name = name;
            Type = type;
            Value = value;
            Description = desc;
        }

        String^ ToString() override {
            return Name + L" (" + Type + L", +" + Value + L")";
        }
    };

    // Враг
    ref class Enemy {
    public:
        String^ Name;
        int HP, MaxHP;
        int Attack;
        int Defense;
        List<Item^>^ Loot;

        Enemy(String^ name, int hp, int atk, int def) {
            Name = name;
            HP = hp;
            MaxHP = hp;
            Attack = atk;
            Defense = def;
            Loot = gcnew List<Item^>();
        }

        bool IsAlive() { return HP > 0; }

        void TakeDamage(int dmg) {
            int actual = Math::Max(1, dmg - Defense);
            HP = Math::Max(0, HP - actual);
        }
    };

    // Комната
    ref class Room {
    public:
        String^ Name;
        String^ Description;
        List<Item^>^ Items;
        Enemy^ CurrentEnemy;
        // Выходы: индексы комнат (-1 = нет выхода)
        int North, South, East, West;

        Room(String^ name, String^ desc) {
            Name = name;
            Description = desc;
            Items = gcnew List<Item^>();
            CurrentEnemy = nullptr;
            North = South = East = West = -1;
        }
    };

    // Персонаж игрока
    ref class Character {
    public:
        String^ Name;
        int HP, MaxHP;
        int Attack, Defense;
        int Level, XP;
        List<Item^>^ Inventory;
        Item^ EquippedWeapon;
        Item^ EquippedArmor;

        Character(String^ name) {
            Name = name;
            HP = MaxHP = 100;
            Attack = 10;
            Defense = 5;
            Level = 1;
            XP = 0;
            Inventory = gcnew List<Item^>();
            EquippedWeapon = nullptr;
            EquippedArmor = nullptr;
        }

        int GetTotalAttack() {
            int total = Attack;
            if (EquippedWeapon != nullptr) total += EquippedWeapon->Value;
            return total;
        }

        int GetTotalDefense() {
            int total = Defense;
            if (EquippedArmor != nullptr) total += EquippedArmor->Value;
            return total;
        }

        void TakeDamage(int dmg) {
            int actual = Math::Max(1, dmg - GetTotalDefense());
            HP = Math::Max(0, HP - actual);
        }

        void Heal(int amount) {
            HP = Math::Min(MaxHP, HP + amount);
        }

        bool IsAlive() { return HP > 0; }

        // Проверка повышения уровня
        bool CheckLevelUp() {
            int needed = Level * 50;
            if (XP >= needed) {
                XP -= needed;
                Level++;
                MaxHP += 10;
                HP = MaxHP;
                Attack += 3;
                Defense += 2;
                return true;
            }
            return false;
        }
    };

    // Игровой движок
    ref class RPGEngine {
    private:
        Random^ rng;

        // Создание игрового мира
        void BuildWorld() {
            // Комната 0: Вход в подземелье
            auto r0 = gcnew Room(L"Вход в подземелье",
                L"Тёмный каменный коридор. Факелы мерцают на стенах.\nПахнет сыростью и чем-то древним.");
            r0->Items->Add(gcnew Item(L"Факел", L"misc", 0, L"Старый факел"));

            // Комната 1: Оружейная
            auto r1 = gcnew Room(L"Оружейная",
                L"Комната полна стоек с ржавым оружием.\nНекоторые клинки ещё остры.");
            r1->Items->Add(gcnew Item(L"Железный меч", L"weapon", 8, L"Простой, но надёжный меч"));
            r1->Items->Add(gcnew Item(L"Кожаный щит", L"armor", 4, L"Потёртый, но крепкий щит"));

            // Комната 2: Зал скелетов
            auto r2 = gcnew Room(L"Зал скелетов",
                L"Огромный зал с колоннами. Кости хрустят под ногами.");
            auto skeleton = gcnew Enemy(L"Скелет-воин", 40, 12, 3);
            skeleton->Loot->Add(gcnew Item(L"Костяной амулет", L"misc", 0, L"Мерцает тусклым светом"));
            r2->CurrentEnemy = skeleton;

            // Комната 3: Алхимическая лаборатория
            auto r3 = gcnew Room(L"Лаборатория алхимика",
                L"Пузырьки и колбы стоят на столах.\nНекоторые зелья ещё годны.");
            r3->Items->Add(gcnew Item(L"Зелье лечения", L"potion", 30, L"Восстанавливает 30 HP"));
            r3->Items->Add(gcnew Item(L"Зелье силы", L"potion", 50, L"Восстанавливает 50 HP"));

            // Комната 4: Тронный зал
            auto r4 = gcnew Room(L"Тронный зал",
                L"Величественный зал с огромным каменным троном.\nНа троне сидит тёмная фигура...");
            auto boss = gcnew Enemy(L"Тёмный рыцарь", 80, 18, 8);
            boss->Loot->Add(gcnew Item(L"Меч Тьмы", L"weapon", 20, L"Легендарный клинок"));
            r4->CurrentEnemy = boss;

            // Комната 5: Сокровищница
            auto r5 = gcnew Room(L"Сокровищница",
                L"Горы золота и драгоценностей!\nВы нашли сокровище подземелья!");
            r5->Items->Add(gcnew Item(L"Корона короля", L"misc", 0, L"Бесценная реликвия"));
            r5->Items->Add(gcnew Item(L"Зелье бессмертия", L"potion", 100, L"Полное исцеление"));

            // Комната 6: Библиотека
            auto r6 = gcnew Room(L"Древняя библиотека",
                L"Полки до потолка забиты пыльными томами.\nЗдесь можно найти полезные знания.");
            r6->Items->Add(gcnew Item(L"Свиток защиты", L"armor", 6, L"Магическая защита"));

            // Связи между комнатами
            r0->North = 1; r0->East = 2;
            r1->South = 0; r1->East = 3; r1->North = 6;
            r2->West = 0; r2->North = 3; r2->East = 4;
            r3->West = 1; r3->South = 2; r3->East = 4;
            r4->West = 2; r4->North = 5; r4->West = 3;
            r5->South = 4;
            r6->South = 1;

            Rooms = gcnew List<Room^>();
            Rooms->Add(r0); Rooms->Add(r1); Rooms->Add(r2);
            Rooms->Add(r3); Rooms->Add(r4); Rooms->Add(r5);
            Rooms->Add(r6);
        }

    public:
        Character^ Player;
        List<Room^>^ Rooms;
        int CurrentRoomIndex;

        RPGEngine() {
            rng = gcnew Random();
            Player = gcnew Character(L"Герой");
            BuildWorld();
            CurrentRoomIndex = 0;
        }

        Room^ CurrentRoom() {
            return Rooms[CurrentRoomIndex];
        }

        // Обработка команды игрока
        String^ ProcessCommand(String^ input) {
            if (String::IsNullOrWhiteSpace(input))
                return L"Введите команду. Наберите 'help' для списка команд.";

            String^ cmd = input->Trim()->ToLower();
            array<String^>^ parts = cmd->Split(' ');
            String^ action = parts[0];

            // Команда помощи
            if (action == "help" || action == L"помощь") {
                return GetHelpText();
            }
            // Перемещение
            else if (action == "go" || action == L"идти") {
                if (parts->Length < 2)
                    return L"Куда идти? (go north/south/east/west)";
                return Move(parts[1]);
            }
            // Осмотр
            else if (action == "look" || action == L"осмотр") {
                return Look();
            }
            // Подбор предмета
            else if (action == "take" || action == L"взять") {
                if (parts->Length < 2)
                    return L"Что взять? (take <название>)";
                return Take(String::Join(" ", parts, 1, parts->Length - 1));
            }
            // Использование предмета
            else if (action == "use" || action == L"использовать") {
                if (parts->Length < 2)
                    return L"Что использовать? (use <название>)";
                return Use(String::Join(" ", parts, 1, parts->Length - 1));
            }
            // Экипировка
            else if (action == "equip" || action == L"надеть") {
                if (parts->Length < 2)
                    return L"Что экипировать? (equip <название>)";
                return Equip(String::Join(" ", parts, 1, parts->Length - 1));
            }
            // Атака
            else if (action == "attack" || action == L"атака") {
                return Attack();
            }
            // Инвентарь
            else if (action == "inventory" || action == "inv" || action == L"инвентарь") {
                return ShowInventory();
            }
            // Статус
            else if (action == "status" || action == L"статус") {
                return ShowStatus();
            }

            return L"Неизвестная команда. Наберите 'help' для справки.";
        }

    private:
        String^ GetHelpText() {
            return L"=== КОМАНДЫ ===\n" +
                L"  look         - Осмотреть комнату\n" +
                L"  go <dir>     - Идти (north/south/east/west)\n" +
                L"  take <item>  - Подобрать предмет\n" +
                L"  use <item>   - Использовать предмет\n" +
                L"  equip <item> - Экипировать оружие/броню\n" +
                L"  attack       - Атаковать врага\n" +
                L"  inventory    - Показать инвентарь\n" +
                L"  status       - Показать статус персонажа\n" +
                L"  help         - Показать эту справку";
        }

        String^ Look() {
            Room^ room = CurrentRoom();
            String^ result = L"=== " + room->Name + L" ===\n" + room->Description + L"\n";

            if (room->CurrentEnemy != nullptr && room->CurrentEnemy->IsAlive()) {
                result += L"\n[!] Здесь враг: " + room->CurrentEnemy->Name +
                    L" (HP: " + room->CurrentEnemy->HP + L"/" + room->CurrentEnemy->MaxHP + L")";
            }

            if (room->Items->Count > 0) {
                result += L"\n\nПредметы на полу:";
                for each (Item^ item in room->Items)
                    result += L"\n  - " + item->Name + L": " + item->Description;
            }

            result += L"\n\nВыходы:";
            if (room->North >= 0) result += L" [Север]";
            if (room->South >= 0) result += L" [Юг]";
            if (room->East >= 0)  result += L" [Восток]";
            if (room->West >= 0)  result += L" [Запад]";

            return result;
        }

        String^ Move(String^ direction) {
            Room^ room = CurrentRoom();
            // Нельзя уйти, если есть живой враг
            if (room->CurrentEnemy != nullptr && room->CurrentEnemy->IsAlive())
                return L"Нельзя уйти! " + room->CurrentEnemy->Name + L" блокирует путь!";

            int nextRoom = -1;
            if (direction == "north" || direction == L"север") nextRoom = room->North;
            else if (direction == "south" || direction == L"юг")  nextRoom = room->South;
            else if (direction == "east" || direction == L"восток")  nextRoom = room->East;
            else if (direction == "west" || direction == L"запад")  nextRoom = room->West;
            else return L"Неизвестное направление. Используйте: north, south, east, west";

            if (nextRoom < 0)
                return L"Там нет прохода.";

            CurrentRoomIndex = nextRoom;
            return L"Вы перешли в: " + CurrentRoom()->Name + L"\n\n" + Look();
        }

        String^ Take(String^ itemName) {
            Room^ room = CurrentRoom();
            for (int i = 0; i < room->Items->Count; i++) {
                if (room->Items[i]->Name->ToLower()->Contains(itemName->ToLower())) {
                    Item^ item = room->Items[i];
                    Player->Inventory->Add(item);
                    room->Items->RemoveAt(i);
                    return L"Вы подобрали: " + item->Name;
                }
            }
            return L"Предмет не найден.";
        }

        String^ Use(String^ itemName) {
            for (int i = 0; i < Player->Inventory->Count; i++) {
                Item^ item = Player->Inventory[i];
                if (item->Name->ToLower()->Contains(itemName->ToLower())) {
                    if (item->Type == "potion") {
                        Player->Heal(item->Value);
                        Player->Inventory->RemoveAt(i);
                        return L"Вы использовали " + item->Name +
                            L". HP: " + Player->HP + L"/" + Player->MaxHP;
                    }
                    return L"Этот предмет нельзя использовать.";
                }
            }
            return L"Предмет не найден в инвентаре.";
        }

        String^ Equip(String^ itemName) {
            for each (Item^ item in Player->Inventory) {
                if (item->Name->ToLower()->Contains(itemName->ToLower())) {
                    if (item->Type == "weapon") {
                        Player->EquippedWeapon = item;
                        return L"Вы экипировали оружие: " + item->Name +
                            L" (Атака: " + Player->GetTotalAttack() + L")";
                    }
                    else if (item->Type == "armor") {
                        Player->EquippedArmor = item;
                        return L"Вы экипировали броню: " + item->Name +
                            L" (Защита: " + Player->GetTotalDefense() + L")";
                    }
                    return L"Этот предмет нельзя экипировать.";
                }
            }
            return L"Предмет не найден в инвентаре.";
        }

        String^ Attack() {
            Room^ room = CurrentRoom();
            if (room->CurrentEnemy == nullptr || !room->CurrentEnemy->IsAlive())
                return L"Здесь некого атаковать.";

            Enemy^ enemy = room->CurrentEnemy;
            String^ result = L"";

            // Удар игрока
            int playerDmg = Math::Max(1, Player->GetTotalAttack() - enemy->Defense);
            int variance = rng->Next(-2, 3);
            playerDmg = Math::Max(1, playerDmg + variance);
            enemy->TakeDamage(playerDmg + enemy->Defense); // передаём полный урон, TakeDamage вычтет Defense
            result += L"Вы атакуете " + enemy->Name + L" и наносите " + playerDmg + L" урона.";

            // Враг мёртв?
            if (!enemy->IsAlive()) {
                int xpGain = 20 + enemy->MaxHP / 2;
                Player->XP += xpGain;
                result += L"\n" + enemy->Name + L" повержен! +" + xpGain + L" XP";

                // Лут
                for each (Item^ loot in enemy->Loot) {
                    room->Items->Add(loot);
                    result += L"\n  Выпал предмет: " + loot->Name;
                }

                if (Player->CheckLevelUp()) {
                    result += L"\n\n*** УРОВЕНЬ ПОВЫШЕН! Уровень " + Player->Level + L" ***";
                    result += L"\nHP: " + Player->MaxHP + L" Атака: " +
                        Player->Attack + L" Защита: " + Player->Defense;
                }
                return result;
            }

            // Контратака врага
            int enemyDmg = Math::Max(1, enemy->Attack - Player->GetTotalDefense());
            enemyDmg += rng->Next(-2, 3);
            enemyDmg = Math::Max(1, enemyDmg);
            Player->TakeDamage(enemyDmg + Player->GetTotalDefense());
            result += L"\n" + enemy->Name + L" атакует вас и наносит " + enemyDmg + L" урона.";
            result += L"\nВаше HP: " + Player->HP + L"/" + Player->MaxHP +
                L" | " + enemy->Name + L" HP: " + enemy->HP + L"/" + enemy->MaxHP;

            if (!Player->IsAlive()) {
                result += L"\n\n=== ВЫ ПОГИБЛИ ===\nИгра окончена. Наберите 'look' для начала.";
                // Воскрешение
                Player->HP = Player->MaxHP;
                CurrentRoomIndex = 0;
            }

            return result;
        }

        String^ ShowInventory() {
            if (Player->Inventory->Count == 0)
                return L"Инвентарь пуст.";

            String^ result = L"=== ИНВЕНТАРЬ ===";
            for each (Item^ item in Player->Inventory) {
                result += L"\n  " + item->ToString();
                if (item == Player->EquippedWeapon) result += L" [экипировано]";
                if (item == Player->EquippedArmor) result += L" [экипировано]";
            }
            return result;
        }

        String^ ShowStatus() {
            return L"=== " + Player->Name + L" (Ур. " + Player->Level + L") ===\n" +
                L"HP: " + Player->HP + L"/" + Player->MaxHP + L"\n" +
                L"Атака: " + Player->GetTotalAttack() + L"\n" +
                L"Защита: " + Player->GetTotalDefense() + L"\n" +
                L"XP: " + Player->XP + L"/" + (Player->Level * 50) + L"\n" +
                L"Оружие: " + (Player->EquippedWeapon != nullptr ? Player->EquippedWeapon->Name : L"нет") + L"\n" +
                L"Броня: " + (Player->EquippedArmor != nullptr ? Player->EquippedArmor->Name : L"нет");
        }
    };
}
