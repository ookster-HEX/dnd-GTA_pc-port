#include "datatypes.hpp"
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

enum class stattype : uint8_t
{
    STR,
    CON,
    CHA,
    WIS,
    DEX,
    INT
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
        string get_name() { return name; }
        statsblock get_stats() { return stats; }
        health get_health() { return hp; }
        vector<class_level> get_class_levels() { return classes; }
        string get_race() { return race; }
        string get_background() { return background; }
        string get_alignment() { return alignment; }
        void set_name(string name) { this->name = name; }
        void set_stat(stattype stat, int value) {
            switch (stat) {
                case stattype::STR:
                    stats.str = value;
                    break;
                case stattype::CON:
                    stats.con = value;
                    break;
                case stattype::CHA:
                    stats.cha = value;
                    break;
                case stattype::WIS:
                    stats.wis = value;
                    break;
                case stattype::DEX:
                    stats.dex = value;
                    break;
                case stattype::INT:
                    stats.inte = value;
                    break;
            }
        }
        void set_max_health(int max_health) { this->hp.max = max_health; }
        void set_current_health(int current_health) { this->hp.current = current_health; }
        void set_temp_health(int temp_health) { this->hp.temp = temp_health; }
        void add_class_level(class_level level) { this->classes.push_back(level); }
        void set_race(string race) { this->race = race; }
        void set_background(string background) { this->background = background; }
        void set_alignment(string alignment) { this->alignment = alignment; }

};

class spell
{
    private:
        string name;
        string description;
        int level;
        string school;
        string casting_time;
        string range;
        string components;
        string duration;
    public:
        spell(
            string name,
            string description,
            int level,
            string school,
            string casting_time,
            string range,
            string components,
            string duration
        )
        {
            this->name = name;
            this->description = description;
            this->level = level;
            this->school = school;
            this->casting_time = casting_time;
            this->range = range;
            this->components = components;
            this->duration = duration;
        }
        string get_name() { return name; }
        string get_description() { return description; }
        int get_level() { return level; }
        string get_school() { return school; }
        string get_casting_time() { return casting_time; }
        string get_range() { return range; }
        string get_components() { return components; }
        string get_duration() { return duration; }
    };

struct extra_index_entry
{
    string type;
    string name;
    string path;
};

class item
{
    private:
        string name;
        string description;
        int value;
        string weight;
    public:
        item(
            string name,
            string description,
            int value,
            string weight
        )
        {
            this->name = name;
            this->description = description;
            this->value = value;
            this->weight = weight;
        }
        string get_name() { return name; }
        string get_description() { return description; }
        int get_value() { return value; }
        string get_weight() { return weight; }
};