
#include "datastore.hpp"
#include <string>
#include "datatypes.hpp"
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

class CharStore
{
    private:
        string file_path;
        Character character;
        void save()
        {
            ofstream file(file_path);
            file << "name:" << character.get_name() << endl;
            file << "stat/STR:" << character.get_stats().str << endl;
            file << "stat/DEX:" << character.get_stats().dex << endl;
            file << "stat/CON:" << character.get_stats().con << endl;
            file << "stat/INT:" << character.get_stats().inte << endl;
            file << "stat/WIS:" << character.get_stats().wis << endl;
            file << "stat/CHA:" << character.get_stats().cha << endl;
            file << "health/max:" << character.get_health().max << endl;
            file << "health/current:" << character.get_health().current << endl;
            file << "health/temp:" << character.get_health().temp << endl;
            for (const class_level level : character.get_class_levels())
            {
                file << "class:" << int(level.char_class) << "(" << level.level << ")" << endl;
            }
            file << "race:" << character.get_race() << endl;
            file << "background:" << character.get_background() << endl;
            file << "alignment:" << character.get_alignment() << endl;
            file.close();
        }
        void load()
        {
            ifstream file(file_path);
            vector<string> lines;
            string line;
            while (getline(file, line))
            {
                lines.push_back(line);
            }
            for (const string line : lines)
            {
                string key = line.substr(0, line.find(":"));
                string value = line.substr(line.find(":") + 1);
                if (key == "name")
                {
                    character.set_name(value);
                }
                else if (key == "stat/STR")
                {
                    character.set_stat(stattype::STR, stoi(value));
                }
                else if (key == "stat/DEX")
                {
                    character.set_stat(stattype::DEX, stoi(value));
                }
                else if (key == "stat/CON")
                {
                    character.set_stat(stattype::CON, stoi(value));
                }
                else if (key == "stat/INT")
                {
                    character.set_stat(stattype::INT, stoi(value));
                }
                else if (key == "stat/WIS")
                {
                    character.set_stat(stattype::WIS, stoi(value));
                }
                else if (key == "stat/CHA")
                {
                    character.set_stat(stattype::CHA, stoi(value));
                }
                else if (key == "health/max")
                {
                    character.set_max_health(stoi(value));
                }
                else if (key == "health/current")
                {
                    character.set_current_health(stoi(value));
                }
                else if (key == "health/temp")
                {
                    character.set_temp_health(stoi(value));
                }
                else if (key == "class")
                {
                    size_t class_end = value.find("(");
                    size_t level_start = class_end + 1;
                    size_t level_end = value.find(")");
                    string class_str = value.substr(0, class_end);
                    string level_str = value.substr(level_start, level_end - level_start);
                    class_level level;
                    level.char_class = static_cast<dnd_classes>(stoi(class_str));
                    level.level = stoi(level_str);
                    character.add_class_level(level);
                }
                else if (key == "race")
                {
                    character.set_race(value);
                }
                else if (key == "background")
                {
                    character.set_background(value);
                }
                else if (key == "alignment")
                {
                    character.set_alignment(value);
                }
            }
            file.close();
        }
    public:
        CharStore(string file_path)
            : file_path(file_path),
              character("", 0, 0, 0, 0, 0, 0,
                        {0, 0, 0},
                        {}, "", "", "")
        {
            try
            {
                load();
            }
            catch (const exception& e)
            {
                throw runtime_error("Error loading character data: " + string(e.what()));
            }
        }
    void update_field(string field, string value)
    {
        if (field == "name")
        {
            character.set_name(value);
        }
        else if (field == "stat/STR")
        {
            character.set_stat(stattype::STR, stoi(value));
        }
        else if (field == "stat/DEX")
        {
            character.set_stat(stattype::DEX, stoi(value));
        }
        else if (field == "stat/CON")
        {
            character.set_stat(stattype::CON, stoi(value));
        }
        else if (field == "stat/INT")
        {
            character.set_stat(stattype::INT, stoi(value));
        }
        else if (field == "stat/WIS")
        {
            character.set_stat(stattype::WIS, stoi(value));
        }
        else if (field == "stat/CHA")
        {
            character.set_stat(stattype::CHA, stoi(value));
        }
        else if (field == "health/max")
        {
            character.set_max_health(stoi(value));
        }
        else if (field == "health/current")
        {
            character.set_current_health(stoi(value));
        }
        else if (field == "health/temp")
        {
            character.set_temp_health(stoi(value));
        }
        else if (field == "race")
        {
            character.set_race(value);
        }
        else if (field == "background")
        {
            character.set_background(value);
        }
        else if (field == "alignment")
        {
            character.set_alignment(value);
        }
        save();
    }
    Character get_character()
    {
        return character;
    }
};

class CharExtraStore
{
    private:
        string file_base;
        string extra_index = "";
        vector<extra_index_entry> index_extras(string type)
        {
            vector<extra_index_entry> result;
            ifstream file(extra_index);
            string line;
            while (getline(file, line))
            {
                size_t type_end = line.find(":");
                size_t name_start = type_end + 1;
                size_t name_end = line.find("|", name_start);
                size_t path_start = name_end + 1;
                string entry_type = line.substr(0, type_end);
                string entry_name = line.substr(name_start, name_end - name_start);
                string entry_path = line.substr(path_start);
                if (entry_type == type)
                {
                    extra_index_entry entry;
                    entry.type = entry_type;
                    entry.name = entry_name;
                    entry.path = entry_path;   
                    result.push_back(entry);
                }
            }
            return result;
        }
    public:
        CharExtraStore(string file_path)
            : file_base(file_path)
        {
            extra_index = this->file_base + "/index.dnd";
        }
        vector<extra_index_entry> get_spells()
        {
            return index_extras("spell");
        }
        vector<extra_index_entry> get_items()
        {
            return index_extras("item");
        }
};
