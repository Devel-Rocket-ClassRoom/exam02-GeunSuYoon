#include "ItemEquip.h"

ItemEquip& ItemEquip::operator=(const ItemEquip& InOther)
{
	if (this != &InOther)
	{
		AItem::operator=(InOther);
		ItemHP_ = InOther.ItemHP_;
		ItemMP_ = InOther.ItemMP_;
		ItemHPRecover_ = InOther.ItemHPRecover_;
		ItemMPRecover_ = InOther.ItemMPRecover_;
		ItemDefense_ = InOther.ItemDefense_;
		ItemAttackDamage_ = InOther.ItemAttackDamage_;
		ItemCriticalDamage_ = InOther.ItemCriticalDamage_;
		ItemCriticalRate_ = InOther.ItemCriticalRate_;
		ItemEvasion_ = InOther.ItemEvasion_;
		ItemSpeed_ = InOther.ItemSpeed_;
		ItemSkillDamage_ = InOther.ItemSkillDamage_;
		EquipType = InOther.EquipType;
		EquipArmorType = InOther.EquipArmorType;
		EquipClass = InOther.EquipClass;
	}
	return (*this);
}

ItemEquip::ItemEquip(nlohmann::json ItemEquipData)
	: AItem(ItemEquipData, EItemType::Equip)
{
	this->ItemLevel_ = ItemEquipData[JsonItemLevel_];
	this->ItemHP_ = ItemEquipData[JsonItemHP_];
	this->ItemMP_ = ItemEquipData[JsonItemMP_];
	this->ItemHPRecover_ = ItemEquipData[JsonItemHPRecover_];
	this->ItemMPRecover_ = ItemEquipData[JsonItemMPRecover_];
	this->ItemDefense_ = ItemEquipData[JsonItemDefense_];
	this->ItemAttackDamage_ = ItemEquipData[JsonItemAttackDamage_];
	this->ItemCriticalDamage_ = ItemEquipData[JsonItemCriticalDamage_];
	this->ItemCriticalRate_ = ItemEquipData[JsonItemCriticalRate_];
	this->ItemEvasion_ = ItemEquipData[JsonItemEvasion_];
	this->ItemSpeed_ = ItemEquipData[JsonItemSkillDamage_];
	this->ItemSkillDamage_ = ItemEquipData[JsonItemSpeed_];
	auto EquipTypeIter = kItemEquipTypeNameTable.find(ItemEquipData[JsonEquipType_]);
	if (EquipTypeIter == kItemEquipTypeNameTable.end())
		MyErrLog("Error: 알 수 없는 장비 타입이 들어왔습니다[" + std::string(ItemEquipData[JsonEquipType_]) + "]\n");
	else
		this->EquipType = EquipTypeIter->second;
	auto EquipArmorTypeIter = kItemAromorTypeNameTable.find(ItemEquipData[JsonEquipArmorType_]);
	if (EquipArmorTypeIter == kItemAromorTypeNameTable.end())
		MyErrLog("Error: 알 수 없는 방어구 타입이 들어왔습니다[" + std::string(ItemEquipData[JsonEquipArmorType_]) + "]\n");
	else
		this->EquipArmorType = EquipArmorTypeIter->second;
	auto EquipClassIter = kUserClassNameTable.find(ItemEquipData[JsonEquipClass_]);
	if (EquipClassIter == kUserClassNameTable.end())
		MyErrLog("Error: 알 수 없는 캐릭터 클래스가 들어왔습니다[" + std::string(ItemEquipData[JsonEquipClass_]) + "]\n");
	else
		this->EquipClass = EquipClassIter->second;
}

void	ItemEquip::Equip(Character* InCharacter) const
{
	// 캐릭터가 해당 부위 아이템 장착중이면 unequip 함수 불러야함.
	if (InCharacter->IsEquip(this))
	{
		InCharacter->SetItemMaxHeathPoint(this->ItemHP_);
		InCharacter->SetItemMaxManaPoint(this->ItemMP_);
		InCharacter->SetItemHPRecorvery(this->ItemHPRecover_);
		InCharacter->SetItemMPRecorvery(this->ItemMPRecover_);
		InCharacter->SetItemDefense(this->ItemDefense_);
		InCharacter->SetItemAttackDamage(this->ItemAttackDamage_);
		InCharacter->SetItemCriticalRate(this->ItemCriticalDamage_);
		InCharacter->SetItemCriticalDamage(this->ItemCriticalRate_);
		InCharacter->SetItemEvasionRate(this->ItemEvasion_);
		InCharacter->SetItemSkillDamage(this->ItemSkillDamage_);
		InCharacter->SetItemSpeed(this->ItemSpeed_);
	}
}

void	ItemEquip::UnEquip(Character* InCharacter) const
{
	if (InCharacter->IsUnEquip(this))
	{
		InCharacter->SetItemMaxHeathPoint(0.0f);
		InCharacter->SetItemMaxManaPoint(0.0f);
		InCharacter->SetItemHPRecorvery(0.0f);
		InCharacter->SetItemMPRecorvery(0.0f);
		InCharacter->SetItemDefense(0.0f);
		InCharacter->SetItemAttackDamage(0.0f);
		InCharacter->SetItemCriticalRate(0.0f);
		InCharacter->SetItemCriticalDamage(0.0f);
		InCharacter->SetItemEvasionRate(0.0f);
		InCharacter->SetItemSkillDamage(0.0f);
		InCharacter->SetItemSpeed(0);
	}
}
