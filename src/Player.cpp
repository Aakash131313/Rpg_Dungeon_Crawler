#include "Player.h"
#include <iostream>
#include <algorithm>
#include <cctype>

// TODO: Implement Player constructor
// HINTS:
// - MUST call Character base constructor. 
//
Player::Player(const std::string& name)
    : Character(name, 100, 10, 5),
      level(1), experience(0), gold(0),
      equipped_weapon(NULL), equipped_armor(NULL) {
} //Initializes character and leveling system, setting equipment to empty


// TODO: Implement Player destructor
// HINTS:
// - CRITICAL: Must delete all items in inventory to prevent memory leaks!
// - DON'T delete equipped_weapon or equipped_armor - they point to items
//   already in the inventory, so they're already deleted!
//
Player::~Player() {
    // TODO: Delete all inventory items
    for (std::size_t i = 0; i < inventory.size(); ++i) {
        delete inventory[i];
    } //since all inventory is stored on heap it is looped through and freed
    inventory.clear(); //this just removes any other dangling pointer
}


// TODO: Override displayStats
// HINTS:
// - Show player-specific information
// - Include: level, HP, attack (with weapon bonus), defense (with armor bonus), gold, experience
// - Show equipped weapon and armor names if any
// - Use decorative formatting (borders, headers)
// - Use getters to access inherited Character data
//
void Player::displayStats() const {
    // TODO: Display comprehensive player stats
    // calculates bonuses if items are equipped
    int base_attack = getAttack();
    int base_defense = getDefense();
    int weapon_bonus = 0;
    int armor_bonus = 0;
    std::string weapon_name = "None";
    std::string armor_name = "None";
    
    // this is where the bonus logic comes into play, gets the general weapon/armor name and bonus via pointers
    if (equipped_weapon != NULL) {
        const Weapon* w = dynamic_cast<const Weapon*>(equipped_weapon);
        if (w != NULL) {
            weapon_bonus = w->getDamageBonus();
            weapon_name = w->getName();
        } else {
            weapon_name = equipped_weapon->getName();
        }
    }
    
    if (equipped_armor != NULL) {
        const Armor* a = dynamic_cast<const Armor*>(equipped_armor);
        if (a != NULL) {
            armor_bonus = a->getDefenseBonus();
            armor_name = a->getName();
        } else {
            armor_name = equipped_armor->getName();
        }
    }
    

    //added some decorative borders and just called the references
    std::cout << "========================================" << std::endl;
    std::cout << "Player: " << getName() << "  (Level " << level << ")" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "HP:      " << getCurrentHP() << "/" << getMaxHP() << std::endl;
    std::cout << "Attack:  " << base_attack;
    if (weapon_bonus > 0) {
        std::cout << "  (+" << weapon_bonus << " from weapon)";
    }
    std::cout << std::endl;
    std::cout << "Defense: " << base_defense;
    if (armor_bonus > 0) {
        std::cout << "  (+" << armor_bonus << " from armor)";
    }
    std::cout << std::endl;
    std::cout << "Gold:    " << gold << std::endl;
    std::cout << "EXP:     " << experience << " / " << (level * 100) << std::endl;
    std::cout << "Weapon:  " << weapon_name << std::endl;
    std::cout << "Armor:   " << armor_name << std::endl;
    std::cout << "========================================" << std::endl;
}


// TODO: Override calculateDamage to include weapon bonus
// HINTS:
// - If weapon is equipped, add weapon's damage bonus
// - Return total damage
//
int Player::calculateDamage() const {
    // TODO: Calculate damage with weapon bonus
    // starting with base character damage
    int damage = Character::calculateDamage();
    //if weapon is equipped then add that bonus
    if (equipped_weapon != NULL) {
        const Weapon* w = dynamic_cast<const Weapon*>(equipped_weapon);
        if (w != NULL) {
            damage += w->getDamageBonus();
        }
    }
    return damage;
}


// TODO: Implement addItem
// HINTS:
// - Add item to inventory vector using push_back()
// - Print pickup message with item name
//
void Player::addItem(Item* item) {
    // TODO: Add item to inventory
    if (item == NULL) {
        return; //just in case
    }
    inventory.push_back(item);
    //pushes the raw pointer into inventory stack, no drop implemented so I kept this simple
    std::cout << "Picked up " << item->getName() << "." << std::endl;
}


// TODO: Implement removeItem
// HINTS:
// - Search inventory for item by name (case-insensitive comparison)
// - If found: delete the item, then erase from vector
// - If not found: print error message
// - Remember: inventory.erase(inventory.begin() + i) to remove at index i
//
void Player::removeItem(const std::string& item_name) {
    // TODO: Find and remove item from inventory
    //convert to lowercase so that it can be case-insensitve
    std::string target = item_name;
    for (std::size_t i = 0; i < target.size(); ++i) {
        target[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(target[i])));
    }
    
    for (std::size_t i = 0; i < inventory.size(); ++i) {
        std::string current = inventory[i]->getName();

        //lowercase each existing item so comparing is easier
        for (std::size_t j = 0; j < current.size(); ++j) {
            current[j] = static_cast<char>(std::tolower(static_cast<unsigned char>(current[j])));
        }
        
        if (current == target) {
            delete inventory[i];
            //frees the item and prevents memory leaks since player owns the item
            inventory.erase(inventory.begin() + static_cast<long>(i));
            return;
        }
    }
    
    //in case not found
    std::cout << "You don't have \"" << item_name << "\" in your inventory." << std::endl;
}


// TODO: Implement displayInventory
// HINTS:
// - Print header: "----- Inventory -----"
// - If inventory is empty, print "Empty"
// - Otherwise, loop through and print each item's name and type
// - Format: "- ItemName (ItemType)"
// - Print footer: "--------------------"
//
void Player::displayInventory() const {
    // TODO: Display all items in inventory

    //shows all items and includes type, just loops through inventory stack
    std::cout << "----- Inventory -----" << std::endl;
    if (inventory.empty()) {
        std::cout << "Empty" << std::endl;
    } else {
        for (std::size_t i = 0; i < inventory.size(); ++i) {
            std::cout << "- " << inventory[i]->getName()
                      << " (" << inventory[i]->getType() << ")" << std::endl;
        }
    }
    std::cout << "---------------------" << std::endl; //decorative
}


// TODO: Implement hasItem
// HINTS:
// - Search inventory for item by name (case-insensitive)
// - Return true if found, false otherwise
// - Use same case-insensitive comparison as removeItem
//
bool Player::hasItem(const std::string& item_name) const {
    // TODO: Check if item exists in inventory
    //first converts to lowercase
    std::string target = item_name;
    for (std::size_t i = 0; i < target.size(); ++i) {
        target[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(target[i])));
    }
    
    for (std::size_t i = 0; i < inventory.size(); ++i) {
        std::string current = inventory[i]->getName();
        //same thing here, lowercases for comparisons
        for (std::size_t j = 0; j < current.size(); ++j) {
            current[j] = static_cast<char>(std::tolower(static_cast<unsigned char>(current[j])));
        }
        
        if (current == target) {
            return true;
        }
    }
    return false; 
}


// TODO: Implement getItem
// HINTS:
// - Search inventory for item by name (case-insensitive)
// - Return pointer to item if found
// - Return NULL if not found
//
Item* Player::getItem(const std::string& item_name) {
    // TODO: Find and return item pointer
    //lowercase conversion
    std::string target = item_name;
    for (std::size_t i = 0; i < target.size(); ++i) {
        target[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(target[i])));
    }
    
    for (std::size_t i = 0; i < inventory.size(); ++i) {
        std::string current = inventory[i]->getName();
        //lowercase conversion for comparison
        for (std::size_t j = 0; j < current.size(); ++j) {
            current[j] = static_cast<char>(std::tolower(static_cast<unsigned char>(current[j])));
        }
        
        if (current == target) {
            return inventory[i]; //returns the pointer itself so caller doesn't delete it
        }
    }
    return NULL; 
}


// TODO: Implement equipWeapon
// HINTS:
// - Get item from inventory using getItem()
// - Check if item exists (not NULL)
// - Check if item type is "Weapon"
// - If current weapon equipped, print unequip message
// - Set equipped_weapon pointer to this item
// - Print equip message
//
void Player::equipWeapon(const std::string& weapon_name) {
    // TODO: Equip weapon from inventory
    Item* item = getItem(weapon_name); //put in pointer
    if (item == NULL) {
        std::cout << "You don't have \"" << weapon_name << "\" to equip." << std::endl;
        return; //fail-safe
    }
    
    if (item->getType() != "Weapon") {
        std::cout << item->getName() << " is not a weapon." << std::endl;
        return; //just check if it's a weapon
    }
    
    // since equipped items don't get deleted if overwritten (stay in inventory)
    // can just overwrite it
    if (equipped_weapon != NULL) {
        std::cout << "You unequip " << equipped_weapon->getName() << "." << std::endl;
    }
    
    equipped_weapon = item;
    std::cout << "You equip " << item->getName() << "." << std::endl;
}


// TODO: Implement equipArmor
// HINTS:
// - Similar to equipWeapon but for armor
// - Check if item type is "Armor"
// - Set equipped_armor pointer
//
void Player::equipArmor(const std::string& armor_name) {
    // TODO: Equip armor from inventory

    //Has the same logic as equipweapon and doesn't delete when overwritten
    Item* item = getItem(armor_name);
    if (item == NULL) {
        std::cout << "You don't have \"" << armor_name << "\" to equip." << std::endl;
        return;
    }
    
    if (item->getType() != "Armor") {
        std::cout << item->getName() << " is not armor." << std::endl;
        return;
    }
    
    if (equipped_armor != NULL) {
        std::cout << "You unequip " << equipped_armor->getName() << "." << std::endl;
    }
    
    equipped_armor = item;
    std::cout << "You equip " << item->getName() << "." << std::endl;
}


// TODO: Implement unequipWeapon
// HINTS:
// - Check if weapon is currently equipped
// - If so, print message and set equipped_weapon to NULL
// - If not, print error message
//
void Player::unequipWeapon() {
    // TODO: Unequip current weapon
    if (equipped_weapon == NULL) {
        std::cout << "You have no weapon equipped." << std::endl;
    } else {
        std::cout << "You unequip " << equipped_weapon->getName() << "." << std::endl;
        equipped_weapon = NULL; //doesn't delete anything, just sets to NULL
    }
}


// TODO: Implement unequipArmor
// HINTS:
// - Similar to unequipWeapon
// - Set equipped_armor to NULL
//
void Player::unequipArmor() {
    // TODO: Unequip current armor
    if (equipped_armor == NULL) {
        std::cout << "You have no armor equipped." << std::endl;
    } else {
        std::cout << "You unequip " << equipped_armor->getName() << "." << std::endl;
        equipped_armor = NULL; //doesn't delete anything but just sets to NULL
    }
}


// TODO: Implement useItem
// HINTS:
// - Get item from inventory using getItem()
// - Check if item exists (not NULL)
// - Check if item type is "Consumable"
// - Cast to Consumable*: Consumable* consumable = static_cast<Consumable*>(item)
// - Check if already used: consumable->isUsed()
// - Get healing amount: consumable->getHealingAmount()
// - Call heal() with that amount
// - Call consumable->use() to mark as used
// - Remove item from inventory (it's been consumed!)
//
void Player::useItem(const std::string& item_name) {
    // TODO: Use consumable item

    //fetches the item using the name
    //uses the same logic mostly as armor and weapon
    Item* item = getItem(item_name);
    if (item == NULL) {
        std::cout << "You don't have \"" << item_name << "\" to use." << std::endl;
        return;
    }
    
    if (item->getType() != "Consumable") {
        std::cout << item->getName() << " cannot be used that way." << std::endl;
        return;
    }
    
    Consumable* consumable = static_cast<Consumable*>(item);
    if (consumable->isUsed()) {
        std::cout << item->getName() << " has already been used." << std::endl;
        return;
    }
    
    //applies healing to player
    int amount = consumable->getHealingAmount();
    heal(amount);
    consumable->use(); //sets flag to used
    removeItem(item_name); //frees memory and removes from inventory
}


// TODO: Implement gainExperience
// HINTS:
// - Add experience points
// - Print message showing exp gained
// - Check if enough exp to level up: if (experience >= level * 100)
// - If so, call levelUp()
//
void Player::gainExperience(int exp) {
    // TODO: Add experience and check for level up
    
    if (exp <= 0) {
        return; //fail-safe
    }
    experience += exp;
    //show feedback when exp gained
    std::cout << "You gain " << exp << " experience points." << std::endl;
    
    if (experience >= level * 100) { //checks to see if leveled up
        levelUp();
    }
}


// TODO: Implement levelUp
// HINTS:
// - Increment level
// - Reset experience to 0
// - Increase stats:
//   * Increase max_hp by 10 (use setMaxHP())
//   * Set current_hp to max (full heal on level up)
//   * Increase attack by 2
//   * Increase defense by 1
// - Print celebratory level up message
// - Display new stats
//
void Player::levelUp() {
    // TODO: Level up the player
    level++;
    experience = 0;
    
    //increase base stats
    int new_max_hp = getMaxHP() + 10;
    setMaxHP(new_max_hp);
    setCurrentHP(new_max_hp); //full heal when leveled up
    setAttack(getAttack() + 2); //attack + 2
    setDefense(getDefense() + 1); //defense + 1
    
    std::cout << "***** LEVEL UP! *****" << std::endl;
    std::cout << "You reached level " << level << "!" << std::endl;
    displayStats(); //shows stats after leveling up
}
