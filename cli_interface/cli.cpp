#include "process/datatypes.hpp"
#include "process/process.hpp"
#include <string>
#include <iostream>
#include <memory>

using namespace std;
SysData sysdata = SysData();
std::unique_ptr<Player> player;

void setup_player()
{
    string last_used_path = sysdata.last_used_path();
    string last_uesd_name = sysdata.last_used_name();
    cout << "The last used player is: \"" << last_used_path << "\"(" << last_uesd_name << "). press [enter] to use this player, or enter a new player path.\n>";
    string input;
    getline(cin, input);
    string playerpath;
    if (input.empty())
    {
        playerpath = last_used_path;
    }
    else
    {
        playerpath = input;
    }
    player = std::make_unique<Player>(playerpath);
}
void create_character()
{
    cout << "Character Creation\n";
    cout << "\tEnter character name: ";
    string name;
    getline(cin, name);
    cout << "\tEnter character race: ";
    string race;
    getline(cin, race);
    cout << "\tEnter character background: ";
    string background;
    getline(cin, background);
    cout << "\tEnter character alignment: ";
    string alignment;
    getline(cin, alignment);
    cout << "\tEnter character classes, pressing [enter] after each class. Press [enter] on an empty line to finish.\n";
    vector<string> class_inputs;
    while (true)
    {
        cout << "\t>";
        string class_input;
        getline(cin, class_input);
        if (class_input.empty())
        {
            cout << "\bdone";
            break;
        }
        class_inputs.push_back(class_input);
    }
    vector<class_level> classes;
    for (const string class_input : class_inputs)
    {
        string level;
        cout << "\tEnter level for class \"" << class_input << "\": ";
        getline(cin, level);
        class_level cl;
        cl.char_class = static_cast<dnd_classes>(stoi(class_input));
        cl.level = stoi(level);
        classes.push_back(cl);
    }
    cout << "\tEnter character stats (STR, DEX, CON, INT, WIS, CHA), pressing [enter] after each stat.\n";
    int str, dex, con, inte, wis, cha;
    cout << "\tSTR: ";
    cin >> str;
    cout << "\tDEX: ";
    cin >> dex;
    cout << "\tCON: ";
    cin >> con;
    cout << "\tINT: ";
    cin >> inte;
    cout << "\tWIS: ";
    cin >> wis;
    cout << "\tCHA: ";
    cin >> cha;
    int max_health;
    if (classes[1].char_class == dnd_classes::Barbarian)
    {
        int health_base = 12;
        int health_per_level = 7;
        max_health = health_base + con + (health_per_level * (classes[1].level - 1));
        health hp = {max_health, max_health, 0};
    }
    else if (classes[1].char_class == dnd_classes::Fighter || classes[1].char_class == dnd_classes::Paladin || classes[1].char_class == dnd_classes::Ranger)
    {
        int health_base = 10;
        int health_per_level = 6;
        max_health = health_base  + con + (health_per_level * (classes[1].level - 1));
        health hp = {max_health, max_health, 0};
    }
    else if (classes[1].char_class == dnd_classes::Wizard || classes[1].char_class == dnd_classes::Sorcerer)
    {
        int health_base = 6;
        int health_per_level = 4;
        max_health = health_base + con + (health_per_level * (classes[1].level - 1));
        health hp = {max_health, max_health, 0};
    }
    else
    {
        int health_base = 8;
        int health_per_level = 5;
        max_health = health_base + con + (health_per_level * (classes[1].level - 1));
        health hp = {max_health, max_health, 0};
    }
    health hp;
    hp.max = max_health;
    hp.current = max_health;
    hp.temp = 0;
    player->get_character().set_name(name);
    player->get_character().set_race(race);
    player->get_character().set_background(background);
    player->get_character().set_alignment(alignment);
    player->get_character().set_stats(statsblock{str, dex, con, inte, wis, cha});
    player->get_character().set_health(hp);
    player->get_character().set_class_levels(classes);
}

void setup(SysData sysdata)
{
    cout << "DnD-GTA Setup\n";
    cout << "\tEnter Player Data Path (default: " << sysdata.get_player_data_path() << "): ";
    cout << "\t>";
    string playerpath;
    getline(cin, playerpath);
    if (playerpath.empty())
    {
        playerpath = sysdata.get_player_data_path();
    }
    cout << "\tEnter Player Name: ";
    cout << "\t>";
    string playername;
    getline(cin, playername);
    sysdata.set_last_used_path(playerpath);
    sysdata.set_last_used_name(playername);
}


int main()
{
    if (sysdata.first_run())
    {
        setup(sysdata);
        cout << "No player found. Starting Character Creation.\n";
        create_character();
    }
    else
    {
        setup_player();
    }
}