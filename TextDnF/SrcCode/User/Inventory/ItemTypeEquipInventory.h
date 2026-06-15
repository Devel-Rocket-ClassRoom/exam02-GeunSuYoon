#pragma once

#include "./AItemTypeInventory.h"
#include "../../Item/ItemEquip.h"

static const char* kEquipInvenName = "장비";

class ItemTypeEquipInventory : public AItemTypeInventory
{
public:
	ItemTypeEquipInventory() : AItemTypeInventory(EItemType::Equip, kEquipInvenName) {}
	ItemTypeEquipInventory(const ItemTypeEquipInventory& other) = delete;
	ItemTypeEquipInventory& operator=(const ItemTypeEquipInventory& other) = delete;
	virtual ~ItemTypeEquipInventory() override = default;

	virtual void	UsetItem(Character* InPlayer) override;

};

