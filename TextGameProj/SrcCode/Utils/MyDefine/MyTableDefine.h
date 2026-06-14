#pragma once

#include <unordered_map>
#include <iostream>
#include "./MyEnumDefine.h"
#include "./MyStrDefine.h"

// Town별 Dungeon 관계 테이블. 각 적힌 enum과 대응된다.
const std::unordered_map<ETownType, std::vector<EDungeonType>> kTownDungeonTable =
{
	{
		ETownType::Elvenguard,
		{
			EDungeonType::Mirkwood,
			EDungeonType::Thunderland,
			EDungeonType::PoisonThunderland,
			EDungeonType::MirkwoodFrost,
			EDungeonType::Grakqarak,
			EDungeonType::BlazingGrakqarak,
		}
	},
};

const std::unordered_map<std::string, EUserClass> kUserClassNameTable =
{
	{std::string(kUserClassNameEng[0]), EUserClass::None},
	{std::string(kUserClassNameEng[1]), EUserClass::Slayer},
	{std::string(kUserClassNameEng[2]), EUserClass::Gunner},
	{std::string(kUserClassNameEng[3]), EUserClass::Mage},
};

const std::unordered_map<EUserClass, std::string> kUserClassNameKrTable =
{
	//{EUserClass::None, std::string(kUserClassNameKr[0])},
	{EUserClass::Slayer, std::string(kUserClassNameKr[0])},
	{EUserClass::Gunner, std::string(kUserClassNameKr[1])},
	{EUserClass::Mage, std::string(kUserClassNameKr[2])},
};

const std::unordered_map<EUserClass, std::string> kUserClassNameEngTable =
{
	{EUserClass::None, std::string(kUserClassNameEng[0])},
	{EUserClass::Slayer, std::string(kUserClassNameEng[1])},
	{EUserClass::Gunner, std::string(kUserClassNameEng[2])},
	{EUserClass::Mage, std::string(kUserClassNameEng[3])},
};

const std::unordered_map<std::string, EUserSkillType> kSkillTypeNameTable =
{
	{std::string(kSkillTypeName[0]), EUserSkillType::Damage},
	{std::string(kSkillTypeName[1]), EUserSkillType::Buff},
};

const std::unordered_map<std::string, EUserSkillTargetType> kSkillDamageTargetTypeNameTable =
{
	{std::string(kSkillDamageTargetTypeName[0]), EUserSkillTargetType::Single},
	{std::string(kSkillDamageTargetTypeName[1]), EUserSkillTargetType::Multi},
};

const std::unordered_map<std::string, ECommonElement>	kElementNameTable =
{
	{std::string(kElementName[0]), ECommonElement::None},
	{std::string(kElementName[1]), ECommonElement::Fire},
	{std::string(kElementName[2]), ECommonElement::Water},
	{std::string(kElementName[3]), ECommonElement::Light},
	{std::string(kElementName[4]), ECommonElement::Shadow},

};

const std::unordered_map<std::string, ECommonDamageEffect>	kDamageEffctNameTable =
{
	{std::string(kDamageEffectName[0]), ECommonDamageEffect::None},
	{std::string(kDamageEffectName[1]), ECommonDamageEffect::Bleeding},
	{std::string(kDamageEffectName[2]), ECommonDamageEffect::Burn},
	{std::string(kDamageEffectName[3]), ECommonDamageEffect::Shock},
	{std::string(kDamageEffectName[4]), ECommonDamageEffect::Poison},
};

const std::unordered_map<std::string, EItemEquipType> kItemEquipTypeNameTable =
{
	{std::string(kItemEquipTypeName[0]), EItemEquipType::Weapon},
	{std::string(kItemEquipTypeName[1]), EItemEquipType::Armor},
};

const std::unordered_map<std::string, EItmeEquipArmorType> kItemAromorTypeNameTable =
{
	{std::string(kItemAromorTypeName[0]), EItmeEquipArmorType::Cloth},
	{std::string(kItemAromorTypeName[1]), EItmeEquipArmorType::Leather},
	{std::string(kItemAromorTypeName[2]), EItmeEquipArmorType::Light},
	{std::string(kItemAromorTypeName[3]), EItmeEquipArmorType::Heavy},
	{std::string(kItemAromorTypeName[4]), EItmeEquipArmorType::Plate},
};

// enemy string별 type 관계 테이블. 적힌 enum과 대응된다.
const std::unordered_map<std::string, EEnemyType> kEnemyNameTypeTable =
{
	{std::string(kEnemyTypeName[0]), EEnemyType::Goblin},
	{std::string(kEnemyTypeName[1]), EEnemyType::Lugaru},
	{std::string(kEnemyTypeName[2]), EEnemyType::Tau},
	{std::string(kEnemyTypeName[3]), EEnemyType::Human},
};

// enemy string별 type 관계 테이블. 적힌 enum과 대응된다.
const std::unordered_map<std::string, EEnemyTypeClass> kEnemyNameTypeClassTable =
{
	// 고블린
	{std::string(kEnemyTypeClassName[0]), EEnemyTypeClass::Goblin},
	{std::string(kEnemyTypeClassName[1]), EEnemyTypeClass::GoblinThrower},
	{std::string(kEnemyTypeClassName[2]), EEnemyTypeClass::Hilgave},
	{std::string(kEnemyTypeClassName[3]), EEnemyTypeClass::Silgave},
	{std::string(kEnemyTypeClassName[4]), EEnemyTypeClass::FlagHilgave},
	{std::string(kEnemyTypeClassName[5]), EEnemyTypeClass::FlagSilgave},
	{std::string(kEnemyTypeClassName[6]), EEnemyTypeClass::GoblinTaskmaster},
	{std::string(kEnemyTypeClassName[7]), EEnemyTypeClass::GoblinThrowerTaskmaster},
	{std::string(kEnemyTypeClassName[8]), EEnemyTypeClass::LightningKinoll},
	// 루가루
	{std::string(kEnemyTypeClassName[9]), EEnemyTypeClass::Lugaru},
	{std::string(kEnemyTypeClassName[10]), EEnemyTypeClass::Kurogaru},
	{std::string(kEnemyTypeClassName[11]), EEnemyTypeClass::Sirogaru},
	{std::string(kEnemyTypeClassName[12]), EEnemyTypeClass::GardenerLal},
	{std::string(kEnemyTypeClassName[13]), EEnemyTypeClass::Penril},
	// 타우
	{std::string(kEnemyTypeClassName[14]), EEnemyTypeClass::TauArmy},
	{std::string(kEnemyTypeClassName[15]), EEnemyTypeClass::TauBeast},
	{std::string(kEnemyTypeClassName[16]), EEnemyTypeClass::TauGuard},
	{std::string(kEnemyTypeClassName[17]), EEnemyTypeClass::TauAssaulter},
	{std::string(kEnemyTypeClassName[18]), EEnemyTypeClass::TauCaptain},
	{std::string(kEnemyTypeClassName[19]), EEnemyTypeClass::TauKingShauta},
	// 인간
	{std::string(kEnemyTypeClassName[20]), EEnemyTypeClass::IceLockingKeraha},
	{std::string(kEnemyTypeClassName[21]), EEnemyTypeClass::FlamingBinoche},
};

//// enemy type별 class 관계 테이블. 각 적힌 enum과 대응된다.
//const std::unordered_map<EEnemyType, std::vector<EEnemyTypeClass>> kEnemyTypeTable =
//{
//	{
//		EEnemyType::Goblin,
//		{
//			EEnemyTypeClass::Goblin,
//			EEnemyTypeClass::GoblinThrower,
//			EEnemyTypeClass::Hilgave,
//			EEnemyTypeClass::Silgave,
//			EEnemyTypeClass::FlagHilgave,
//			EEnemyTypeClass::FlagSilgave,
//			EEnemyTypeClass::GoblinTaskmaster,
//			EEnemyTypeClass::GoblinThrowerTaskmaster,
//			EEnemyTypeClass::LightningKinoll,
//		}
//	},
//	{
//		EEnemyType::Lugaru,
//		{
//			EEnemyTypeClass::Lugaru,
//			EEnemyTypeClass::Kurogaru,
//			EEnemyTypeClass::Sirogaru,
//			EEnemyTypeClass::GardenerLal,
//			EEnemyTypeClass::Penril,
//		}
//	},
//	{
//		EEnemyType::Tau,
//		{
//			EEnemyTypeClass::TauArmy,
//			EEnemyTypeClass::TauBeast,
//			EEnemyTypeClass::TauGuard,
//			EEnemyTypeClass::TauAssaulter,
//			EEnemyTypeClass::TauCaptain,
//			EEnemyTypeClass::TauKingShauta,
//		}
//	},
//};

//// Town별 Dungeon 관계 테이블. 각 적힌 enum과 대응된다.
//const std::unordered_map<EDungeonType, std::vector<std::pair<EEnemyTypeClass, float>>> kDungeonEnemyProb =
//{
//	{
//		EDungeonType::Mirkwood,
//		{
//			{EEnemyTypeClass::Goblin, 0.5f},
//			{EEnemyTypeClass::Lugaru, 0.3f},
//			{EEnemyTypeClass::TauArmy, 0.2f},
//		},
//	},
//	{
//		EDungeonType::Thunderland,
//		{
//			{EEnemyTypeClass::Goblin, 0.5f},
//			{EEnemyTypeClass::Lugaru, 0.3f},
//			{EEnemyTypeClass::TauArmy, 0.2f},
//		},
//	},
//	{
//		EDungeonType::PoisonThunderland,
//		{
//			{EEnemyTypeClass::Goblin, 0.3f},
//			{EEnemyTypeClass::Lugaru, 0.5f},
//			{EEnemyTypeClass::TauArmy, 0.2f},
//		},
//	},
//	{
//		EDungeonType::MirkwoodFrost,
//		{
//			{EEnemyTypeClass::Goblin, 0.4f},
//			{EEnemyTypeClass::Lugaru, 0.3f},
//			{EEnemyTypeClass::TauArmy, 0.3f},
//		},
//	},
//	{
//		EDungeonType::Grakqarak,
//		{
//			{EEnemyTypeClass::Goblin, 0.3f},
//			{EEnemyTypeClass::Lugaru, 0.2f},
//			{EEnemyTypeClass::TauArmy, 0.5f},
//		},
//	},
//	{
//		EDungeonType::BlazingGrakqarak,
//		{
//			{EEnemyTypeClass::Goblin, 0.2f},
//			{EEnemyTypeClass::Lugaru, 0.3f},
//			{EEnemyTypeClass::TauArmy, 0.5f},
//		},
//	}
//};
