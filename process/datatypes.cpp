#include "datatypes.hpp"
#include <string>
#include <vector>

using namespace std;   




Character::Character(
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
string Character::get_name() { return name; }
statsblock Character::get_stats() { return stats; }
health Character::get_health() { return hp; }
vector<class_level> Character::get_class_levels() { return classes; }
string Character::get_race() { return race; }
string Character::get_background() { return background; }
string Character::get_alignment() { return alignment; }
void Character::set_name(string character_name) { this->name = character_name; }
void Character::set_stat(stattype stat, int value) {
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
void Character::set_max_health(int max_health) { this->hp.max = max_health; }
void Character::set_current_health(int current_health) { this->hp.current = current_health; }
void Character::set_temp_health(int temp_health) { this->hp.temp = temp_health; }
void Character::add_class_level(class_level level) { this->classes.push_back(level); }
void Character::set_race(string character_race) { this->race = character_race; }
void Character::set_background(string character_background) { this->background = character_background; }
void Character::set_alignment(string character_alignment) { this->alignment = character_alignment; }
void Character::set_stats(statsblock stats) { this->stats = stats; }
void Character::set_health(health hp) { this->hp = hp; }
void Character::set_class_levels(vector<class_level> classes) { this->classes = classes; }


Spell::Spell(
    string name,
    string description,
    string path,
    data d
)
{
    this->name = name;
    this->description = description;
    this->path = path;
    this->d.level = d.level;
    this->d.school = d.school;
    this->d.casting_time = d.casting_time;
    this->d.range = d.range;
    this->d.components = d.components;
    this->d.duration = d.duration;
}
string Spell::get_name() { return name; }
string Spell::get_description() { return description; }
int Spell::get_level() { return d.level; }
string Spell::get_path() { return path; }
string Spell::get_school() { return d.school; }
string Spell::get_casting_time() { return d.casting_time; }
string Spell::get_range() { return d.range; }
string Spell::get_components() { return d.components; }
string Spell::get_duration() { return d.duration; }


Item::Item(
    string name,
    string description,
    string type,
    string rarity,
    bool attunement,
    int weight,
    int value,
    int quantity
)
{
    this->name = name;
    this->description = description;
    this->type = type;
    this->d.rarity = rarity;
    this->d.attunement = attunement;
    this->d.weight = weight;
    this->d.value = value;
    this->d.quantity = quantity;
}
string Item::get_name() { return name; }
string Item::get_description() { return description; }
string Item::get_type() { return type; }
string Item::get_rarity() { return d.rarity; }
bool Item::requires_attunement() { return d.attunement; }
int Item::get_weight() { return d.weight; }
int Item::get_value() { return d.value; }
int Item::get_quantity() { return d.quantity; }