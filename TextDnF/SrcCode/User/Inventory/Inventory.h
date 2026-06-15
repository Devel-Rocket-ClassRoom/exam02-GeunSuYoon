#pragma once

#include "../../Utils/MyInclude.h"
#include "./AItemTypeInventory.h"
#include "../Character/Character.h"

class AItemTypeInventory;

class Inventory
{
public:
	Inventory(void);
	Inventory(const Inventory& other) = delete;
	Inventory& operator=(const Inventory& other) = delete;
	~Inventory(void);

	bool			AddItem(const AItem* InItem);
	const AItem*	GetItem(EItemType InItemType, size_t InItemIdx);

	// 인벤토리 직접 상호작용 함수들.
	void	SelectUseInventory(Character* InPlayer);
	void	SelectSaleInventory(Character* InPlayer, EShopType InShopType);
	void	PrintInventory(void) const;

	int	GetInventorySize(void) const { return (this->kTypeSize); }

private:
	static constexpr int	kTypeSize = 3;
	inline static constexpr EItemType kTypes[kTypeSize] =
	{
		EItemType::Equip,
		EItemType::Consum,
		EItemType::Other
	};

	std::map<EItemType, AItemTypeInventory*>	AItemTypeInventory_;
};

