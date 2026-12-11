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
string SysData::last_used_path()
{
    return get_player_data_field("last_used_path");
}
string SysData::last_used_name()
{
    return get_player_data_field("last_used_name");
}