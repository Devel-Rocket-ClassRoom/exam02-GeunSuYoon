#pragma once

#include "./AItemTypeInventory.h"

static const char*	kOtherInvenName = "기타";

class ItemTypeOtherInventory : public AItemTypeInventory
{
public:
	ItemTypeOtherInventory() : AItemTypeInventory(EItemType::Other, kOtherInvenName) {}
	ItemTypeOtherInventory(const ItemTypeOtherInventory& other) = delete;
	ItemTypeOtherInventory& operator=(const ItemTypeOtherInventory& other) = delete;
	virtual ~ItemTypeOtherInventory() override = default;

	virtual void	UsetItem(Character* InPlayer) override;

};
