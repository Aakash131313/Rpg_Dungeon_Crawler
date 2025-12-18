#include "Room.h"
#include <iostream>
#include <algorithm>
#include <cctype>

// TODO: Implement Room constructor
Room::Room(const std::string& name, const std::string& description)
    : name(name), description(description), visited(false), monster(NULL) {
} //initializes room - unvisited, no monsters


// TODO: Implement Room destructor
Room::~Room() {
    // TODO: Clean up monster and items
    if (monster != NULL) {
        delete monster;
        monster = NULL;
    } //frees monster since the room owns it

    for (std::size_t i = 0; i < items.size(); ++i) {
        delete items[i];
    } //frees items since room also owns pickups
    items.clear(); //dangling pointers cleared
}


// TODO: Implement display
// HINTS:
// - Print formatted room information with decorative borders
// - Format:
//   ========================================
//   Room Name
//   ========================================
//   Description text
//   
//   [If monster] A MonsterName blocks your path!
//   
//   [If items] Items here:
//     - item1
//     - item2
//   
//   Exits: north, south, east
//   ========================================
//
void Room::display() const {
    // TODO: Display room information
    //as per format
    std::cout << "========================================" << std::endl;
    std::cout << name << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << description << std::endl;
    std::cout << std::endl;

    if (monster != NULL && monster->isAlive()) {
        std::cout << "A " << monster->getName() << " blocks your path!" << std::endl;
        std::cout << std::endl;
    } //only shows if monster is alive

    if (!items.empty()) {
        std::cout << "Items here:" << std::endl;
        displayItems();
        std::cout << std::endl;
    } //shows all items listing and uses displayItems()

    displayExits(); //used this to simplify
    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
}


// TODO: Implement displayExits
// HINTS:
// - Print "Exits: "
// - Iterate through exits map using iterator
// - Print each direction (the key) separated by commas
// - Example output: "Exits: north, south, east"
//
void Room::displayExits() const {
    // TODO: Display available exits
    std::cout << "Exits: ";
    if (exits.empty()) {
        std::cout << "none"; //in case dead-end room
    } else { 
        std::map<std::string, Room*>::const_iterator it = exits.begin();
        while (it != exits.end()) {
            std::cout << it->first; //direction name
            ++it;
            if (it != exits.end()) {
                std::cout << ", ";
            }
        }
    } //iterates through map keys to list all the directions, and separates it with commas
}


// TODO: Implement addExit
// HINTS:
// - Check if room pointer is not NULL
// - Add to exits map: exits[direction] = room
//
void Room::addExit(const std::string& direction, Room* room) {
    // TODO: Add exit to map
    if (room != NULL) {
        exits[direction] = room;
    } //exits map stores the direction for room but doesn't own the room
}


// TODO: Implement getExit
// HINTS:
// - Look up direction in exits map
// - Use exits.find(direction)
// - If not found, return NULL
//
Room* Room::getExit(const std::string& direction) const {
    // TODO: Look up and return exit
    std::map<std::string, Room*>::const_iterator it = exits.find(direction);
    if (it != exits.end()) {
        return it->second;
        //if successful the lookup returns the adjacent room
    }
    return NULL;  
    //if the direction isn't in the map, movement isn't possible
}


// TODO: Implement hasExit
// HINTS:
// - Check if direction exists in exits map
bool Room::hasExit(const std::string& direction) const {
    // TODO: Check if exit exists
    return exits.find(direction) != exits.end(); 
} //boolean helper so can check for if movement valid


// TODO: Implement clearMonster
// HINTS:
// - If monster exists, delete it
// - Set monster pointer to NULL
//
void Room::clearMonster() {
    // TODO: Delete and clear monster
    if (monster != NULL) {
        delete monster;
        monster = NULL;
    } //used after combat so the monster is freed
}


// TODO: Implement addItem
// HINTS:
// - Check if item pointer is not NULL
// - Add to items vector using push_back()
//
void Room::addItem(Item* item) {
    // TODO: Add item to room
    if (item != NULL) {
        items.push_back(item);
    } //room owns the item unless picked up by player
}


// TODO: Implement removeItem
// HINTS:
// - Search items vector for item by name (case-insensitive)
// - If found: erase from vector (DON'T delete - ownership transferred)
//
void Room::removeItem(const std::string& item_name) {
    // TODO: Find and remove item from room
    std::string target = item_name;
    for (std::size_t i = 0; i < target.size(); ++i) {
        target[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(target[i])));
    }
    // conver to lowercase
    for (std::size_t i = 0; i < items.size(); ++i) {
        std::string current = items[i]->getName();
        //convert to lowercase here for comparison
        for (std::size_t j = 0; j < current.size(); ++j) {
            current[j] = static_cast<char>(std::tolower(static_cast<unsigned char>(current[j])));
        }

        if (current == target) {
            items.erase(items.begin() + static_cast<long>(i));
            return;
            //doesn't delete item here or the ownership changes
            // to the player
        }
    }
}


// TODO: Implement displayItems
// HINTS:
// - Print each item's name in a list
// - Format: "  - ItemName"
//
void Room::displayItems() const {
    // TODO: Display all items in room
    for (std::size_t i = 0; i < items.size(); ++i) {
        std::cout << "  - " << items[i]->getName() << std::endl;
    } //simple bullet list
}


// TODO: Implement getItem
// HINTS:
// - Search items vector for item by name (case-insensitive)
// - If found, return pointer to item
// - If not found, return NULL
//
Item* Room::getItem(const std::string& item_name) {
    // TODO: Find and return item pointer
    //lowercase conversion
    std::string target = item_name;
    for (std::size_t i = 0; i < target.size(); ++i) {
        target[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(target[i])));
    }

    for (std::size_t i = 0; i < items.size(); ++i) {
        std::string current = items[i]->getName();
        //lowercase conversion for comparisons
        for (std::size_t j = 0; j < current.size(); ++j) {
            current[j] = static_cast<char>(std::tolower(static_cast<unsigned char>(current[j])));
        }

        if (current == target) {
            return items[i];
        }//the caller decides what to do with pointer
    }
    return NULL; //no matching items
}
