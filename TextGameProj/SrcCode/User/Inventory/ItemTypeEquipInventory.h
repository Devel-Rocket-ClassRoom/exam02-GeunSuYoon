#pragma once

#include "./ItemTypeInventory.h"
#include "../../Item/ItemEquip.h"

static const char* kEquipInvenName = "장비";

class ItemTypeEquipInventory : public ItemTypeInventory
{
public:
	ItemTypeEquipInventory() : ItemTypeInventory(EItemType::Equip, kEquipInvenName) {}
	ItemTypeEquipInventory(const ItemTypeEquipInventory& other) = delete;
	ItemTypeEquipInventory& operator=(const ItemTypeEquipInventory& other) = delete;
	virtual ~ItemTypeEquipInventory() override = default;

	virtual void	UsetItem(Character* InPlayer) override;

};

