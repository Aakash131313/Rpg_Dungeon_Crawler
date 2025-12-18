#include "Game.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

// TODO: Implement Game constructor
Game::Game() : player(NULL), current_room(NULL), 
               game_over(false), victory(false) {
} //initialize base state, no player, no victory, no game over


// TODO: Implement Game destructor
Game::~Game() {
    // TODO: Clean up player and all rooms
    if (player != NULL) {
        delete player;
        player = NULL;
    } //game owns player so frees it

    for (std::map<std::string, Room*>::iterator it = world.begin();
         it != world.end(); ++it) {
        delete it->second; //each entry in world map dynamically allocated so needs to be looped through and freed
    }
    world.clear(); //dangling pointers
}


// TODO: Implement initializeWorld
// HINTS:
// - Create all rooms with new
// - Add each room to world using addRoom()
// - Connect rooms using connectRooms()
// - Add monsters to appropriate rooms using room->setMonster()
// - Add items to rooms using room->addItem()
// - Set current_room to starting room (entrance)
//
// SUGGESTED WORLD LAYOUT:
//                [Throne Room]
//                     |
//     [Armory] - [Hallway] - [Treasury]
//                     |
//                 [Entrance]
//
// MONSTERS:
// - Hallway: Goblin
// - Armory: Skeleton
// - Treasury: Skeleton
// - Throne Room: Dragon (boss!)
//
// ITEMS:
// - Entrance: Small Potion
// - Armory: Iron Sword, Chain Mail
// - Treasury: Health Potion
//
void Game::initializeWorld() {
    // TODO: Create rooms
    Room* entrance    = new Room("Dungeon Entrance", "A dark stone corridor with flickering torches. The air is damp and cold.");
    Room* hallway     = new Room("Hallway", "A long narrow hallway lined with cracked stone bricks.");
    Room* armory      = new Room("Armory", "Rusty weapons and dented armor pieces are scattered around.");
    Room* treasury    = new Room("Treasury", "A small chamber filled with old chests and scattered coins.");
    Room* throne_room = new Room("Throne Room", "A vast chamber with a crumbling stone throne at the far end.");
    //creates the base room with small description
    // TODO: Add rooms to world
    addRoom(entrance);
    addRoom(hallway);
    addRoom(armory);
    addRoom(treasury);
    addRoom(throne_room);
    // adds the room to the world itself - world map
    // TODO: Connect rooms bidirectionally
    connectRooms("Dungeon Entrance", "north", "Hallway");
    connectRooms("Hallway", "west", "Armory");
    connectRooms("Hallway", "east", "Treasury");
    connectRooms("Hallway", "north", "Throne Room");
    //connect rooms - this builds the layout
    // TODO: Add monsters
    hallway->setMonster(new Goblin());
    armory->setMonster(new Skeleton());
    treasury->setMonster(new Skeleton());
    throne_room->setMonster(new Dragon());
    //set the monsters to the room
    // TODO: Add items
    entrance->addItem(new Consumable("Small Potion", "A tiny vial that restores a little health.", 10));

    armory->addItem(new Weapon("Iron Sword", "A sturdy but worn iron sword.", 5));
    armory->addItem(new Armor("Chain Mail", "A rusty chain mail that still offers some protection.", 3));

    treasury->addItem(new Consumable("Health Potion", "A red potion that restores a fair amount of health.", 25));
    //items placed in separate rooms
    // TODO: Set starting room
    current_room = entrance; //dungeon entrance
}


// TODO: Implement createStartingInventory
// HINTS:
// - Give player starting weapon: Rusty Dagger (damage +2)
// - Give player starting food: Bread (heals 5 HP)
// - Use: player->addItem(new Weapon(...))
//
void Game::createStartingInventory() {
    // TODO: Give player starting items
    if (player == NULL) {
        return;
    } //defensive check

    player->addItem(new Weapon("Rusty Dagger", "A dull dagger, but better than bare hands.", 2));
    player->addItem(new Consumable("Bread", "A small loaf of bread. Restores a bit of health.", 5));
} //base items so a little easier


// TODO: Implement addRoom
// HINTS:
// - Check if room pointer is not NULL
// - Add to world map using room's name as key
// - Use: world[room->getName()] = room
//
void Game::addRoom(Room* room) {
    // TODO: Add room to world map
    if (room == NULL) {
        return;
    } //if invalid room pointer, it is ignored
    world[room->getName()] = room; //room name = key for lookup
}


// TODO: Implement connectRooms
// HINTS:
// - Look up both rooms in world map
// - If both exist:
//   - Add forward direction: room1->addExit(direction, room2)
//   - Determine reverse direction:
//     * north ↔ south
//     * east ↔ west
//   - Add reverse direction: room2->addExit(reverse, room1)
//
void Game::connectRooms(const std::string& room1_name, const std::string& direction,
                       const std::string& room2_name) {
    // TODO: Connect rooms bidirectionally
    std::map<std::string, Room*>::iterator it1 = world.find(room1_name);
    std::map<std::string, Room*>::iterator it2 = world.find(room2_name);

    if (it1 == world.end() || it2 == world.end()) {
        return;
    } //if either room name is unknown, there is no connection

    Room* room1 = it1->second;
    Room* room2 = it2->second;

    room1->addExit(direction, room2);
    //set the forward direction from room1 to room2
    std::string reverse;
    if (direction == "north") reverse = "south";
    else if (direction == "south") reverse = "north";
    else if (direction == "east") reverse = "west";
    else if (direction == "west") reverse = "east";
    //computes the reverse direction based on given direction
    if (!reverse.empty()) {
        room2->addExit(reverse, room1);
    } //link room2 back to room1 so bidirectional
}


// TODO: Implement run - main game loop
// HINTS:
// - Print welcome message and game title
// - Get player name from input 
// - Create player: player
// - Call initializeWorld()
// - Call createStartingInventory()
// - Display starting room
// - Mark starting room as visited
// - Main loop: 
//   - Print prompt: "> "
//   - Get command (use std::getline)
//   - Convert to lowercase (use std::transform)
//   - Call processCommand()
//   - Check victory condition
//   - Check defeat condition (player dead)
//
void Game::run() {
    // TODO: Implement main game loop
    std::cout << "========================================" << std::endl;
    std::cout << "        DUNGEON CRAWLER RPG" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Enter your name, brave adventurer: ";
    //simple header and asks for name to make it personalized
    std::string name;
    std::getline(std::cin, name);
    if (name.empty()) {
        name = "Hero";
    }
    
    player = new Player(name); //creates the player
    
    initializeWorld();
    createStartingInventory();
    //build dungeon and starting gear
    
    std::cout << std::endl;
    current_room->display();
    current_room->markVisited();
    //show the current room and set visited flag
    while (!game_over) { //checks to see if game is over
        if (!player->isAlive()) {//if dead
            std::cout << "You have fallen in the dungeon. Game over." << std::endl;
            game_over = true;
            break;
        }
        
        if (victory) { //if win
            std::cout << "You have triumphed over the dungeon! Congratulations!" << std::endl;
            game_over = true;
            break;
        }
        
        std::cout << std::endl << "> "; //that for prompting
        std::string command;
        std::getline(std::cin, command);
        
        if (command.empty()) {
            continue;
        } //just continue the loop
        
        // Convert entire command to lowercase for parsing
        for (std::size_t i = 0; i < command.size(); ++i) {
            command[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(command[i])));
        } 
        
        processCommand(command); //hand off to process
    }
}


// TODO: Implement processCommand
// HINTS:
// - Parse command into verb and object
// - Extract first word as verb
// - Rest of line is object
// - Dispatch to appropriate method based on verb:
//   * "go" or "move" → move(object)
//   * "look" or "l" → look()
//   * "attack" or "fight" → attack()
//   * "pickup" or "get" or "take" → pickupItem(object)
//   * "inventory" or "i" → inventory()
//   * "use" → useItem(object)
//   * "equip" or "e" → equip(object)
//   * "stats" → player->displayStats()
//   * "help" or "h" or "?" → help()
//   * "quit" or "exit" → set game_over to true
//
void Game::processCommand(const std::string& command) {
    // TODO: Parse and dispatch command
    std::istringstream iss(command);
    std::string verb;
    iss >> verb;
    //first token is the command verb
    if (verb.empty()) {
        return;
    } //nothing to process

    std::string object;
    std::getline(iss, object);
    //rest of the line is taken
    // trim leading spaces from object
    while (!object.empty() && std::isspace(static_cast<unsigned char>(object[0]))) {
        object.erase(0, 1);
    } //trim any spaces and normalize it

    if (verb == "go" || verb == "move") { //for move command
        if (object.empty()) {
            std::cout << "Go where?" << std::endl;
        } else {
            move(object);
        }
    } else if (verb == "look" || verb == "l") { //to see the room
        look();
    } else if (verb == "attack" || verb == "fight") { //to fight current monster in room
        attack();
    } else if (verb == "pickup" || verb == "get" || verb == "take") {
        if (object.empty()) { //pick up the item - needs to be exact wording
            std::cout << "Pick up what?" << std::endl;
        } else {
            pickupItem(object);
        }
    } else if (verb == "inventory" || verb == "i") { //displays inventory
        inventory();
    } else if (verb == "use") { //uses items
        if (object.empty()) {
            std::cout << "Use what?" << std::endl;
        } else {
            useItem(object);
        }
    } else if (verb == "equip" || verb == "e") { //equip weapon or armor
        if (object.empty()) {
            std::cout << "Equip what?" << std::endl;
        } else {
            equip(object);
        }
    } else if (verb == "stats") { //show my stats
        if (player != NULL) {
            player->displayStats();
        }
    } else if (verb == "help" || verb == "h" || verb == "?") { //displays long help with other actions
        help();
    } else if (verb == "quit" || verb == "exit") { //sets gameover to true and exits game
        game_over = true;
        std::cout << "You decide to leave the dungeon for now." << std::endl;
    } else {
        std::cout << "I don't understand that command. Type 'help' for a list of commands." << std::endl;
    } //just in case bad command
}


// TODO: Implement move
// HINTS:
// - Check if monster blocks path (current_room->hasMonster())
// - If blocked, print message and return
// - Get exit in specified direction
// - If exit exists:
//   - Update current_room
//   - Display new room
//   - Mark as visited
// - Otherwise print error: "You can't go that way!"
//
void Game::move(const std::string& direction) {
    // TODO: Move to adjacent room
    if (current_room == NULL) {
        return;
    } //safety check

    if (current_room->hasMonster()) {
        std::cout << "A monster blocks your path! You must defeat it before moving on." << std::endl;
        return; //in case monster still alive
    }

    Room* next = current_room->getExit(direction);
    if (next == NULL) {
        std::cout << "You can't go that way!" << std::endl;
        return;
    } //check if valid direction

    current_room = next;
    current_room->display();
    current_room->markVisited();
} //show the new room and set flag visited


// TODO: Implement look
// HINTS:
// - Simply display current room
//
void Game::look() {
    // TODO: Display current room
    if (current_room != NULL) {
        current_room->display();
    } //simply display description items and monster
}


// TODO: Implement attack
// HINTS:
// - Check if monster in room
// - If no monster, print message and return
// - If monster present, call combat()
//
void Game::attack() {
    // TODO: Attack monster in room
    if (current_room == NULL) {
        return; //jic
    }

    if (!current_room->hasMonster()) {
        std::cout << "There is nothing here to attack." << std::endl;
        return;
    } //avoid entering combat if nothing there

    Monster* monster = current_room->getMonster();
    if (monster != NULL) {
        combat(monster);
    } //turn based combat
}


// TODO: Implement combat
// HINTS:
// - Print "=== COMBAT BEGINS ==="
// - Combat loop: while both player and monster are alive
//   - Prompt for player action: attack/use <item>/flee
//   - If attack:
//     * Calculate player damage
//     * Monster takes damage
//     * If monster dead:
//       - Print victory
//       - Player gains exp and gold
//       - Get loot from monster
//       - Add loot to current room
//       - Check if Dragon 
//       - Clear monster from room
//       - Break from loop
//   - If use:
//     * Extract item name from command
//     * Call player->useItem()
//   - If flee:
//     * Print message and break
//   - Monster turn (if alive):
//     * Print attack message
//     * Calculate monster damage
//     * Player takes damage
// - Print "=== COMBAT ENDS ==="
//
void Game::combat(Monster* monster) {
    // TODO: Implement turn-based combat
    if (player == NULL || monster == NULL) {
        return;
    } //saefty
    
    std::cout << "=== COMBAT BEGINS ===" << std::endl;
    //loop while both are alive
    while (player->isAlive() && monster->isAlive()) {
        std::cout << std::endl;
        player->displayStatus();
        std::cout << "   vs   ";
        monster->displayStatus();
        std::cout << std::endl;
        //one line stats for each side so its easy to read
        std::cout << "Choose action (attack/use <item>/flee): ";
        std::string line;
        std::getline(std::cin, line);
        if (line.empty()) {
            continue;
        } //get action, prompt again if empty or incorrect
        
        //convert to lowercase
        for (std::size_t i = 0; i < line.size(); ++i) {
            line[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(line[i])));
        }
        
        //same pattern as earlier with the first word being verb and second being item name
        std::istringstream iss(line);
        std::string verb;
        iss >> verb;
        
        std::string object;
        std::getline(iss, object);
        if (!object.empty()) {
            std::size_t pos = object.find_first_not_of(' ');
            if (pos != std::string::npos) {
                object = object.substr(pos);
            } else {
                object.clear();
            }
        }
        
        if (verb == "attack" || verb == "a") {
            int dmg = player->calculateDamage();
            std::cout << player->getName() << " attacks for " << dmg << " damage!" << std::endl;
            monster->takeDamage(dmg);
            //compute + apply damage on player turn
            if (!monster->isAlive()) {
                std::cout << "You have defeated the " << monster->getName() << "!" << std::endl;
                
                // Rewards
                player->gainExperience(monster->getExperienceReward());
                player->addGold(monster->getGoldReward());
                //on kill get exp and gold
                // Loot
                std::vector<Item*> loot = monster->dropLoot();
                if (!loot.empty()) {
                    std::cout << "The " << monster->getName() << " dropped:" << std::endl;
                    for (std::size_t i = 0; i < loot.size(); ++i) {
                        std::cout << "  - " << loot[i]->getName() << std::endl;
                        current_room->addItem(loot[i]);
                    } //loot shifts to be controlled by the room so the player can pick it up
                }
                
                // Check victory (if dragon)
                Dragon* dragon = dynamic_cast<Dragon*>(monster);
                if (dragon != NULL) {
                    std::cout << "You have slain the Dragon and cleared the dungeon!" << std::endl;
                    victory = true;
                } //if dragon then victory and set flag for game to end
                
                // Remove monster from room (room deletes it)
                current_room->clearMonster(); //frees monster
                break;
            }
        } else if (verb == "use" || verb == "u") {
            if (object.empty()) {
                std::cout << "Use what?" << std::endl;
            } else {
                player->useItem(object);
            } //allows for healing during combat if item is consumable
        } else if (verb == "flee") {
            std::cout << "You flee from combat!" << std::endl;
            break; //gauranteed exit from combat
        } else {
            std::cout << "Unknown action. Use 'attack', 'use <item>', or 'flee'." << std::endl;
        } //edge case handling
        
        // Monster turn if still alive and player hasn't fled
        if (player->isAlive() && monster->isAlive()) {
            std::cout << std::endl;
            std::cout << monster->getAttackMessage() << std::endl;
            int dmg = monster->calculateDamage();
            player->takeDamage(dmg);
            //monster has own damage calculations and gives player damage
            if (!player->isAlive()) {
                std::cout << "You have been defeated by the " << monster->getName() << "..." << std::endl;
                break; //above handles game over flag
            }
        }
    }
    
    std::cout << "=== COMBAT ENDS ===" << std::endl;
}


// TODO: Implement pickupItem
// HINTS:
// - Get item from current room
// - If exists:
//   - Add to player inventory
//   - Remove from room (ownership transfer!)
// - Otherwise print error
//
void Game::pickupItem(const std::string& item_name) {
    // TODO: Pick up item from room
    if (current_room == NULL || player == NULL) {
        return;
    } //safety

    Item* item = current_room->getItem(item_name);
    if (item == NULL) {
        std::cout << "There is no \"" << item_name << "\" here." << std::endl;
        return;
    } //makes sure there item is present

    player->addItem(item);
    current_room->removeItem(item_name);
    //shifts ownership from room to player  
}


// TODO: Implement inventory
//
void Game::inventory() {
    // TODO: Display player inventory
    if (player != NULL) {
        player->displayInventory();
    }//mostly just a wrapper - just displays inventory
}


// TODO: Implement useItem
// HINTS:
// - Call player->useItem(item_name)
//
void Game::useItem(const std::string& item_name) {
    // TODO: Use item from inventory
    if (player != NULL) {
        player->useItem(item_name);
    } //another wrapper
}


// TODO: Implement equip
// HINTS:
// - Get item from player inventory
// - Check if item exists
// - Check item type:
//   - If "Weapon": call player->equipWeapon()
//   - If "Armor": call player->equipArmor()
//   - Otherwise: print error (can't equip consumables)
//
void Game::equip(const std::string& item_name) {
    // TODO: Equip weapon or armor
    if (player == NULL) {
        return;
    }

    Item* item = player->getItem(item_name);
    if (item == NULL) {
        std::cout << "You don't have \"" << item_name << "\" to equip." << std::endl;
        return;
    } //can't equipt item if not in inventory

    std::string type = item->getType();
    if (type == "Weapon") {
        player->equipWeapon(item_name);
    } else if (type == "Armor") {
        player->equipArmor(item_name);
    } else {
        std::cout << "You can't equip \"" << item->getName() << "\"." << std::endl;
    } //stops from equipping consumables or other things
}


// TODO: Implement help
// HINTS:
// - Print all available commands with descriptions
// - Format nicely with headers
// - Commands:
//   * go <direction> - Move
//   * look - Look around
//   * attack - Attack monster
//   * pickup <item> - Pick up item
//   * inventory - Show inventory
//   * use <item> - Use consumable
//   * equip <item> - Equip weapon/armor
//   * stats - Show character stats
//   * help - Show this help
//   * quit - Exit game
//
void Game::help() {
    // TODO: Display help message
    std::cout << "=========== Help ===========" << std::endl;
    std::cout << "go <direction>   - Move north, south, east, or west" << std::endl;
    std::cout << "move <direction> - Same as 'go'" << std::endl;
    std::cout << "look             - Look around the current room" << std::endl;
    std::cout << "attack           - Attack the monster in the room" << std::endl;
    std::cout << "fight            - Same as 'attack'" << std::endl;
    std::cout << "pickup <item>    - Pick up an item from the room" << std::endl;
    std::cout << "get <item>       - Same as 'pickup'" << std::endl;
    std::cout << "take <item>      - Same as 'pickup'" << std::endl;
    std::cout << "inventory        - Show your inventory" << std::endl;
    std::cout << "i                - Shortcut for inventory" << std::endl;
    std::cout << "use <item>       - Use a consumable item" << std::endl;
    std::cout << "equip <item>     - Equip a weapon or armor" << std::endl;
    std::cout << "e <item>         - Shortcut for equip" << std::endl;
    std::cout << "stats            - Show your character stats" << std::endl;
    std::cout << "help             - Show this help message" << std::endl;
    std::cout << "quit             - Exit the game" << std::endl;
    std::cout << "============================" << std::endl;
}
