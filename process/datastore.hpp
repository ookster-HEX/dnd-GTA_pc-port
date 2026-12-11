#pragma once

#include <string>
#include <vector>
#include <tuple>

#include "datatypes.hpp"

class CharStore
{
    private:
        std::string file_path;
        Character character;
        void save();
        void load();
    public:
        CharStore(std::string file_path);
        void update_field(std::string field, std::string value);
        Character get_character();
};

class CharExtraStore
{
    private:
        std::string file_base;
        std::string extra_index;
        std::vector<extra_index_entry> index_extras(std::string type);
        std::tuple<std::string, std::string, std::vector<std::string>> get_extra(extra_index_entry entry);
    public:
        CharExtraStore(std::string file_path);
        std::vector<extra_index_entry> get_spells();
        std::vector<extra_index_entry> get_items();
        Spell get_spell(extra_index_entry entry);
};