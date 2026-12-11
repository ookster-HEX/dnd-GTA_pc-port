#include "datastore.hpp"
#include "datatypes.hpp"
#include <string>

using namespace std;

class Player
{
    private:
        string playerpath;
        CharStore character_store;

    public:
        Player(string playerpath)
            : playerpath(playerpath),
              character_store(playerpath + "/character.dnd")
        {
        }
        Character get_character()
        {
            return character_store.get_character();
        }
};

class Dm
{

};