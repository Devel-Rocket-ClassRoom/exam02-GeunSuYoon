#pragma once

#include "./AItem.h"
#include "../User/Character/Character.h"

class ItemEquip: public AItem
{
public:
	ItemEquip(void) : AItem() {}
	ItemEquip(const ItemEquip& InOther) 
		: AItem(InOther),
		ItemLevel_(InOther.ItemLevel_),
		ItemHP_(InOther.ItemHP_),
		ItemMP_(InOther.ItemMP_),
		ItemHPRecover_(InOther.ItemHPRecover_),
		ItemMPRecover_(InOther.ItemMPRecover_),
		ItemDefense_(InOther.ItemDefense_),
		ItemAttackDamage_(InOther.ItemAttackDamage_),
		ItemCriticalDamage_(InOther.ItemCriticalDamage_),
		ItemCriticalRate_(InOther.ItemCriticalRate_),
		ItemEvasion_(InOther.ItemEvasion_),
		ItemSpeed_(InOther.ItemSpeed_),
		ItemSkillDamage_(InOther.ItemSkillDamage_),
		EquipType(InOther.EquipType),
		EquipArmorType(InOther.EquipArmorType),
		EquipClass(InOther.EquipClass)
	{}
	ItemEquip& operator=(const ItemEquip& InOther);
	virtual ~ItemEquip(void) override = default;

	ItemEquip(nlohmann::json ItemEquipData);

	//virtual void	Use(Character* InCharacter) const override {};
	void	Equip(Character* InCharacter) const;
	void	UnEquip(Character* InCharacter) const;

	int		GetItemLevel(void) const { return (this->ItemLevel_);	}
	float	GetItemHP(void) const { return (this->ItemHP_);	}
	float	GetItemMP(void) const { return (this->ItemMP_); }
	float	GetItemHPRecover(void) const { return (this->ItemHPRecover_); }
	float	GetItemMPRecover(void) const { return (this->ItemMPRecover_); }
	float	GetItemDefense(void) const { return (this->ItemDefense_); }
	float	GetItemAttackDamage(void) const { return (this->ItemAttackDamage_); }
	float	GetItemCriticalDamage(void) const { return (this->ItemCriticalDamage_); }
	float	GetItemCriticalRate(void) const { return (this->ItemCriticalRate_); }
	float	GetItemEvasion(void) const { return (this->ItemEvasion_); }
	int		GetItemSpeed(void) const { return (this->ItemSpeed_); }
	float	GetItemSkillDamage(void) const { return (this->ItemSkillDamage_); }
	EItemEquipType	GetEquipType(void) const { return (this->EquipType); }
	EUserClass	GetEquipClass(void) const { return (this->EquipClass); }

private:
	int		ItemLevel_ = kInitIntVal;
	float	ItemHP_ = kInitFloatVal;
	float	ItemMP_ = kInitFloatVal;
	float	ItemHPRecover_ = kInitFloatVal;
	float	ItemMPRecover_ = kInitFloatVal;
	float	ItemDefense_ = kInitFloatVal;
	float	ItemAttackDamage_ = kInitFloatVal;
	float	ItemCriticalDamage_ = kInitFloatVal;
	float	ItemCriticalRate_ = kInitFloatVal;
	float	ItemEvasion_ = kInitFloatVal;
	int		ItemSpeed_ = kInitIntVal;
	float	ItemSkillDamage_ = kInitFloatVal;

	EItemEquipType		EquipType = EItemEquipType::None;
	EItmeEquipArmorType	EquipArmorType = EItmeEquipArmorType::None;
	EUserClass			EquipClass = EUserClass::None;

	//static constexpr const char*
	static constexpr const char*	JsonItemLevel_ = "itemLevel";
	static constexpr const char*	JsonItemHP_ = "itemHP";
	static constexpr const char*	JsonItemMP_ = "itemMP";
	static constexpr const char*	JsonItemHPRecover_ = "itemHPRecover";
	static constexpr const char*	JsonItemMPRecover_ = "itemMPRecover";
	static constexpr const char*	JsonItemDefense_ = "itemDefense";
	static constexpr const char*	JsonItemAttackDamage_ = "itemAttackDamage";
	static constexpr const char*	JsonItemCriticalDamage_ = "itemCriticalDamage";
	static constexpr const char*	JsonItemCriticalRate_ = "itemCriticalRate";
	static constexpr const char*	JsonItemEvasion_ = "itemEvasion";
	static constexpr const char*	JsonItemSkillDamage_ = "itemSpeed";
	static constexpr const char*	JsonItemSpeed_ = "itemSkillDamage";
	static constexpr const char*	JsonEquipType_ = "equipType";
	static constexpr const char*	JsonEquipArmorType_ = "equipArmorType";
	static constexpr const char*	JsonEquipClass_ = "equipClass";
};
