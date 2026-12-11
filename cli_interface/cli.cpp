#include "process/datatypes.hpp"
#include "process/process.hpp"
#include <string>
#include <iostream>

using namespace std;
SysData sysdata = SysData();
Player player;
Character character;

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
    player = Player(playerpath);
    character = player.get_character();
}