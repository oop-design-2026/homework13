/*
 * Problem 3: Factory Method Pattern — Character Creator
 * 학번:
 * 이름:
 *
 *
 * ─────────────────────────────────────────────────────────────
 * 제공 코드와 runner 는 수정하지 마세요.
 * ─────────────────────────────────────────────────────────────
 */
#include <iostream>
#include <string>
using namespace std;

// ── Product (수정하지 마세요) ──────────────────────────────────
class Character {
protected:
    string name;
    int hp;
    int damage;
public:
    Character(const string& name, int hp, int damage)
        : name(name), hp(hp), damage(damage) {}
    virtual void attack() const = 0;
    virtual void status() const = 0;
    virtual string getType() const = 0;
    virtual ~Character() {
        cout << "[Character] destructor: " << name << "\n";
    }
    string getName() const { return name; }
};


// ════════════════════════════════════════════════════════════════
//   Creator — CharacterCreator
//
//   TODO: Factory Method  createCharacter()  를 선언하세요.
//     - Parameter 없음, Character* 반환
//     - Pure Virtual Function
//     - protected
// ════════════════════════════════════════════════════════════════
class CharacterCreator {
public:
    // 공통 로직 (수정하지 마세요)
    void play() {
        Character* character = createCharacter();
        if (character == nullptr) {
            cout << "[play] no character" << "\n";
            return;
        }
        cout << "[play] " << character->getType() << " created" << "\n";
        character->status();
        character->attack();
        delete character;
    }

    virtual ~CharacterCreator() = default;

protected:
    // TODO: Factory Method 선언
};


// ── Concrete Products (수정하지 마세요) ─────────────────────────
class Knight : public Character {
public:
    Knight(const string& name, int hp, int damage) : Character(name, hp, damage) {}
    void attack() const override {
        cout << "Knight " << name << " attacks with sword! Deals " << damage << " damage." << "\n";
    }
    void status() const override {
        cout << "Knight | Name: " << name << " | HP: " << hp << "\n";
    }
    string getType() const override { return "Knight"; }
    ~Knight() override { cout << "[Knight] destructor: " << name << "\n"; }
};

class Wizard : public Character {
public:
    Wizard(const string& name, int hp, int damage) : Character(name, hp, damage) {}
    void attack() const override {
        cout << "Wizard " << name << " casts a spell! Deals " << damage << " damage." << "\n";
    }
    void status() const override {
        cout << "Wizard | Name: " << name << " | HP: " << hp << "\n";
    }
    string getType() const override { return "Wizard"; }
    ~Wizard() override { cout << "[Wizard] destructor: " << name << "\n"; }
};

class Archer : public Character {
public:
    Archer(const string& name, int hp, int damage) : Character(name, hp, damage) {}
    void attack() const override {
        cout << "Archer " << name << " shoots an arrow! Deals " << damage << " damage." << "\n";
    }
    void status() const override {
        cout << "Archer | Name: " << name << " | HP: " << hp << "\n";
    }
    string getType() const override { return "Archer"; }
    ~Archer() override { cout << "[Archer] destructor: " << name << "\n"; }
};


// ════════════════════════════════════════════════════════════════
//   Concrete Creators — KnightCreator / WizardCreator / ArcherCreator
//
//   TODO: CharacterCreator 를 상속받고, createCharacter() 를 Overriding 하여
//         자신에게 해당하는 Character 를 new 로 생성해 반환하세요.
//
//     Concrete Creator  |  생성하는 Object
//     ------------------+------------------------------
//     KnightCreator     |  Knight("Arthur", 120, 15)
//     WizardCreator     |  Wizard("Merlin",  80, 30)
//     ArcherCreator     |  Archer("Robin",  100, 20)
//
//   - override 키워드를 사용하세요.
//   - play() 를 다시 구현하지 마세요.
// ════════════════════════════════════════════════════════════════
class KnightCreator /* TODO */ {
    // TODO
};

class WizardCreator /* TODO */ {
    // TODO
};

class ArcherCreator /* TODO */ {
    // TODO
};


// ════════════════════════════════════════════════════════════════
//   [Part 3] 확장 — 새로운 Character 추가
//
//   TODO: Healer("Mercy", 90, 8) 를 생성하는 HealerCreator 를 구현하세요.
//         (Healer 는 제공됩니다. CharacterCreator 는 수정하지 마세요.)
// ════════════════════════════════════════════════════════════════
class Healer : public Character {
public:
    Healer(const string& name, int hp, int damage) : Character(name, hp, damage) {}
    void attack() const override {
        cout << "Healer " << name << " swings a staff! Deals " << damage << " damage." << "\n";
    }
    void status() const override {
        cout << "Healer | Name: " << name << " | HP: " << hp << "\n";
    }
    string getType() const override { return "Healer"; }
    ~Healer() override { cout << "[Healer] destructor: " << name << "\n"; }
};

class HealerCreator /* TODO */ {
    // TODO
};


// ── runner (수정하지 마세요) ───────────────────────────────────
int main() {
    cout << "=== Problem 3: Factory Method Pattern ===" << "\n";

    KnightCreator knightCreator;
    WizardCreator wizardCreator;
    ArcherCreator archerCreator;

    cout << "[Part 1] Concrete Creators" << "\n";
    knightCreator.play();
    wizardCreator.play();
    archerCreator.play();

    cout << "[Part 2] Creator Interface" << "\n";
    CharacterCreator* creators[] = { &archerCreator, &knightCreator, &wizardCreator };
    for (CharacterCreator* creator : creators)
        creator->play();

    cout << "[Part 3] Extension: HealerCreator" << "\n";
    CharacterCreator* healerCreator = new HealerCreator();
    healerCreator->play();
    delete healerCreator;

    return 0;
}
// ─────────────────────────────────────────────────────────────
