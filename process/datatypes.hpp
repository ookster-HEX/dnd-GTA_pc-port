#pragma once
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
};

enum stattype : uint8_t
{
    STR,
    CON,
    CHA,
    WIS,
    DEX,
    INT
};

enum dnd_classes : uint8_t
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

struct extra_index_entry
{
    string name;
    string type;
    string path;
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
        );
        string get_name();
        statsblock get_stats();
        health get_health();
        vector<class_level> get_class_levels();
        string get_race();
        string get_background();
        string get_alignment();
        void set_name(string name);
        void set_stat(stattype stat, int value);
        void set_max_health(int max_health);
        void set_current_health(int current_health);
        void set_temp_health(int temp_health);
        void add_class_level(class_level level);
        void set_race(string race);
        void set_background(string background);
        void set_alignment(string alignment);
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
        );
        string get_name();
        string get_description();
        int get_level();
        string get_school();
        string get_casting_time();
        string get_range();
        string get_components();
        string get_duration();
};

class item
{
    private:
        string name;
        string description;
        string type;
        string rarity;
        bool attunement;

    public:
        item(
            string name,
            string description,
            string type,
            string rarity,
            bool attunement
        );
        string get_name();
        string get_description();
        string get_type();
        string get_rarity();
        bool requires_attunement();
};