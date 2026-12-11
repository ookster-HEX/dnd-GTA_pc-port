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

enum class stattype{
    STR,
    CON,
    CHA,
    WIS,
    DEX,
    INT
};

enum class dnd_classes{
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
        void set_stats(statsblock stats);
        void set_health(health hp);
        void set_class_levels(vector<class_level> classes);
        void set_max_health(int max_health);
        void set_current_health(int current_health);
        void set_temp_health(int temp_health);
        void add_class_level(class_level level);
        void set_race(string race);
        void set_background(string background);
        void set_alignment(string alignment);
};



class Spell
{
    public:
        struct data{
            int level;
            string school;
            string casting_time;
            string range;
            string components;
            string duration;
        };
    private:
        string name;
        string description;
        string type = "spell";
        string path;
        data d;

    public:
        Spell(
            string name,
            string description,
            string path,
            data d
        );
        string get_name();
        string get_description();
        string get_path();
        int get_level();
        string get_school();
        string get_casting_time();
        string get_range();
        string get_components();
        string get_duration();
};

class Item
{
    public:
        struct data{
            string rarity;
            bool attunement;
            int weight;
            int value;
            int quantity;
        };
    private:
        string name;
        string description;
        string type;
        data d;

    public:
        Item(
            string name,
            string description,
            string type,
            string rarity,
            bool attunement,
            int weight,
            int value,
            int quantity
        );
        string get_name();
        string get_description();
        string get_type();
        string get_rarity();
        bool requires_attunement();
        int get_weight();
        int get_value();
        int get_quantity();
};
