#pragma once

#include "./ItemTypeInventory.h"
#include "../../Item/ItemConsum.h"

//class ItemTypeInventory;

static const char* kConsumInvenName = "소모품";

class ItemTypeConsumInventory : public ItemTypeInventory
{
public:
	ItemTypeConsumInventory() : ItemTypeInventory(EItemType::Consum, kConsumInvenName) {}
	ItemTypeConsumInventory(const ItemTypeConsumInventory& other) = delete;
	ItemTypeConsumInventory& operator=(const ItemTypeConsumInventory& other) = delete;
	virtual ~ItemTypeConsumInventory() override = default;

	virtual void	UsetItem(Character* InPlayer) override;

};
