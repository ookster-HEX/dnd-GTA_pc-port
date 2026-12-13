#include "datastore.hpp"
#include "datatypes.hpp"
#include <string>
#include <fstream>
#include "process.hpp"

using namespace std;


Player::Player(string playerpath)
    : playerpath(playerpath),
      character_store(playerpath + "/character.dnd")
{
}

Character Player::get_character()
{
    return character_store.get_character();
}


class Dm
{

};
string SysData::appdata_path = getenv("APPDATA");
string SysData::data_path = appdata_path + "/DnD-GTA";
string SysData::player_data_path = data_path + "/player_data.dnd";

string SysData::get_player_data_field(string field)
{
    fstream file = fstream(player_data_path);
    for (string line; getline(file, line); )
    {
        size_t delimiter_pos = line.find(":");
        if (delimiter_pos != string::npos)
        {
            string key = line.substr(0, delimiter_pos);
            string value = line.substr(delimiter_pos + 1);
            if (key == field)
            {
                return value;
            }
        }
    }
    return "";
}
void SysData::set_player_data_field(string field, string value)
{
    fstream file = fstream(player_data_path);
    vector<string> lines;
    bool field_found = false;
    for (string line; getline(file, line); )
    {
        size_t delimiter_pos = line.find(":");
        if (delimiter_pos != string::npos)
        {
            string key = line.substr(0, delimiter_pos);
            if (key == field)
            {
                line = field + ":" + value;
                field_found = true;
            }
        }
        lines.push_back(line);
    }
    if (!field_found)
    {
        lines.push_back(field + ":" + value);
    }
    file.close();
    file.open(player_data_path, ios::out | ios::trunc);
    for (const string& l : lines)
    {
        file << l << endl;
    }
    file.close();
}
string SysData::last_used_path()
{
    string path = get_player_data_field("last_used_path");
    if (path.empty())
    {
        return data_path + "/default_player";
    }
    return path;
}
string SysData::last_used_name()
{
    return get_player_data_field("last_used_name");
}
string SysData::get_player_data_path()
{
    return player_data_path;
}
void SysData::set_last_used_path(string path)
{
    set_player_data_field("last_used_path", path);
}
void SysData::set_last_used_name(string name)
{
    set_player_data_field("last_used_name", name);
}

bool SysData::first_run()
{
    ifstream file(player_data_path);
    return !file.is_open();
}