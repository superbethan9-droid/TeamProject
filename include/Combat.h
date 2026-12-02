
#ifndef COMBAT_H
#define COMBAT_H

#include <cstdlib>
#include <iostream>
#include "Monster.h"

struct Player
{
  int health = 50;
  int maxHealth = 50;
  int baseDamage = 5;
  
  bool isAlive() const
  {
    return health > 0;
  }
};

// Random damage from 1 to maxDmg
inline int rollDamage(int maxDmg)
{
  return 1 + std::rand() % maxDmg;
}

// One round: player attacks, then monster attacks if alive.
inline void combatRound(Player& player,
                        Monster& monster,
                        int weaponBonus)
{
  int dealt = rollDamage(player.baseDamage + weaponBonus);
  
  monster.health -= dealt;
  
  std::cout << "You hit the " << monster.name
	    << " for " << dealt << " damage.\n";
  
  if (!monster.isAlive())
    {
      monster.health = 0;
      
      std::cout << "The " << monster.name
		<< " is defeated!\n";
      
      return;
    }
  
  int taken = rollDamage(monster.attack);
  
  player.health -= taken;
  
  if (player.health < 0)
    {
      player.health = 0;
    }
  
  std::cout << "The " << monster.name
	    << " hits you for " << taken
	    << " damage. (HP: "
	    << player.health
	    << "/" << player.maxHealth << ")\n";
}

#endif
