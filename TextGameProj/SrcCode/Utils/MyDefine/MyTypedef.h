#pragma once

#include <iostream>
#include <unordered_map>
#include <vector>
//#include "../../Item/AItem.h"
//#include "../../Enemy/AEnemy.h"

class AItem;
class AEnemy;

typedef std::unordered_map<std::string, AItem*>			TItemTable;
typedef std::vector<std::pair<const AItem*, float>>		TItemDropTable;
typedef std::unordered_map<EEnemyTypeClass, AEnemy*>	TEnemyTable;
typedef std::vector<std::pair<AEnemy*, float>>			TEnemyWeightVec;
