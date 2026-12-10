#include <string>
#include <vector>

using namespace std;   

struct statsblock
{
    int str;
    int con;
    int cha;
    int wis;
    int dex;
    int inte;
};

struct health
{
    int max;
    int current;
    int temp;
    int save_pass[3];
    int save_fail[3];
};

enum class dnd_classes : uint8_t
{
    Artificer,
    Barbarian,
    Bard,
    Cleric,
    Druid,
    Fighter,
    Monk,
    Paladin,
    Ranger,
    Rogue,
    Sorcerer,
    Warlock,
    Wizard
};

struct class_level
{
    dnd_classes char_class;
    int level;
};


class Character {
    private:
        string name;
        statsblock stats;
        health hp;
        vector<class_level> classes;
        string race;
        string background;
        string alignment;
    public:
        Character(
            string name,
            int str,
            int con,
            int cha,
            int wis,
            int dex,
            int inte,
            health hp,
            vector<class_level> classes,
            string race,
            string background,
            string alignment
        )
        {
            this->name = name;
            stats.str = str;
            stats.con = con;
            stats.cha = cha;
            stats.wis = wis;
            stats.dex = dex;
            stats.inte=inte;
            this->hp = hp;
            this->classes = classes;
            this->race = race;
            this->background = background;
            this->alignment = alignment;
        }
};