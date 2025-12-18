#include "Item.h"

// ============================================================================
// Base Item class implementation
// ============================================================================

// TODO: Implement Item constructor
// HINTS:
// - Use initializer list to initialize all member variables
// - Parameters map directly to member variables
//
Item::Item(const std::string& name, const std::string& description,
           const std::string& type, int value)
    : name(name), description(description), type(type), value(value) {
} //initialize basic item stats


// TODO: Implement Item destructor
// HINTS:
// - Can add debug output if helpful
//
Item::~Item() {
}// no dynamic memory used so not necessary


// TODO: Implement displayInfo (base version)
// HINTS:
// - Print item name, description, and value
// - Format: 
//   [ITEM] ItemName
//     Description text
//     Value: X
//
void Item::displayInfo() const {
    // TODO: Display item information
    std::cout << "[ITEM] " << name << std::endl;
    std::cout << "  " << description << std::endl;
    std::cout << "  Value: " << value << std::endl;
} //Displays info in the formate shown


// TODO: Implement displayBrief
// HINTS:
// - One line format: "Name (Type)"
// - Example: "Iron Sword (Weapon)"
//
void Item::displayBrief() const {
    // TODO: Display brief item info
    std::cout << name << " (" << type << ")";
} //simple stats for inventory


// ============================================================================
// Weapon class implementation
// ============================================================================

// TODO: Implement Weapon constructor
// HINTS:
// - MUST call base Item constructor using initializer list
// - Type should be "Weapon"
// - Value is the damage bonus
// - Also initialize damage_bonus member
// - Format: Weapon::Weapon(...) : Item(name, desc, "Weapon", damage), damage_bonus(damage) { }
//
Weapon::Weapon(const std::string& name, const std::string& description, int damage)
    : Item(name, description, "Weapon", damage), damage_bonus(damage) {
} //initialize everything
  //damage_bonus member initialized for weapon logic


// TODO: Override displayInfo for Weapon
// HINTS:
// - Print weapon-specific format
// - Use getName(), getDescription(), getDamageBonus()
// - Format:
//   [WEAPON] WeaponName
//     Description
//     Damage Bonus: +X
//
void Weapon::displayInfo() const {
    // TODO: Display weapon-specific information
    std::cout << "[WEAPON] " << getName() << std::endl;
    std::cout << "  " << getDescription() << std::endl;
    std::cout << "  Damage Bonus: +" << getDamageBonus() << std::endl;
} //displayed in the format from above


// ============================================================================
// Armor class implementation
// ============================================================================

// TODO: Implement Armor constructor
// HINTS:
// - MUST call base Item constructor using initializer list
// - Type should be "Armor"
// - Value is the defense bonus
// - Also initialize defense_bonus member
//
Armor::Armor(const std::string& name, const std::string& description, int defense)
    : Item(name, description, "Armor", defense), defense_bonus(defense) {
} //initailize everything + defense bonus for just armor logic


// TODO: Override displayInfo for Armor
// HINTS:
// - Print armor-specific format
// - Format:
//   [ARMOR] ArmorName
//     Description
//     Defense Bonus: +X
//
void Armor::displayInfo() const {
    // TODO: Display armor-specific information
    std::cout << "[ARMOR] " << getName() << std::endl;
    std::cout << "  " << getDescription() << std::endl;
    std::cout << "  Defense Bonus: +" << getDefenseBonus() << std::endl;
} //as per the format above


// ============================================================================
// Consumable class implementation
// ============================================================================

// TODO: Implement Consumable constructor
// HINTS:
// - MUST call base Item constructor using initializer list
// - Type should be "Consumable"
// - Value is the healing amount
// - Initialize healing_amount and set used to false
//
Consumable::Consumable(const std::string& name, const std::string& description, 
                       int healing)
    : Item(name, description, "Consumable", healing), 
      healing_amount(healing), used(false) {
} //initialize everything and not usig any bonus healing logic


// TODO: Override displayInfo for Consumable
// HINTS:
// - Print consumable-specific format
// - Format:
//   [CONSUMABLE] ConsumableName
//     Description
//     Restores: X HP
//
void Consumable::displayInfo() const {
    // TODO: Display consumable-specific information
    std::cout << "[CONSUMABLE] " << getName() << std::endl;
    std::cout << "  " << getDescription() << std::endl;
    std::cout << "  Restores: " << healing_amount << " HP" << std::endl;
} //formatted as shown above


// TODO: Implement use() function
// HINTS:
// - Check if already used
// - If not used: print message and set used to true
// - If already used: print error message
// - Format: "Used ItemName! Restored X HP."
//
void Consumable::use() {
    // TODO: Implement use logic
    if (used) { //check for the flag
        std::cout << getName() << " has already been used." << std::endl;
    } else { //if flag isn't set then display that its used and set flag
        std::cout << "Used " << getName() << "! Restored "
                  << healing_amount << " HP." << std::endl;
        used = true;
    }
}
