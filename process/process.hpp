#pragma once

#include "datastore.hpp"
#include "datatypes.hpp"
#include <string>

class Player
{
    private:
        string playerpath;
        CharStore character_store;

    public:
        Player(string playerpath)
            : playerpath(playerpath),
              character_store(playerpath + "/character.dnd"){}
        Character get_character();
};

class SysData
{
    private:
        static std::string appdata_path;
        static std::string data_path;
        static std::string player_data_path;
        static std::string get_player_data_field(std::string field);
    public:
        std::string last_used_path();
        std::string last_used_name();
};