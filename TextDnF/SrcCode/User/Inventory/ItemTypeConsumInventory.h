#pragma once

#include "./AItemTypeInventory.h"
#include "../../Item/ItemConsum.h"

//class AItemTypeInventory;

static const char* kConsumInvenName = "소모품";

class ItemTypeConsumInventory : public AItemTypeInventory
{
public:
	ItemTypeConsumInventory() : AItemTypeInventory(EItemType::Consum, kConsumInvenName) {}
	ItemTypeConsumInventory(const ItemTypeConsumInventory& other) = delete;
	ItemTypeConsumInventory& operator=(const ItemTypeConsumInventory& other) = delete;
	virtual ~ItemTypeConsumInventory() override = default;

	virtual void	UsetItem(Character* InPlayer) override;

};
