#pragma once

#include <algorithm>
#include "../../Utils/MyInclude.h"
#include "../../Item/AItem.h"
#include "../../User/Character/Character.h"
#include "../../Shop/Shop.h"

class AItem;
class Shop;

typedef std::vector<std::pair< const AItem*, int >>	TItemVector;

class AItemTypeInventory
{
public:
	AItemTypeInventory() = default;
	AItemTypeInventory(const AItemTypeInventory &other) = delete;
	AItemTypeInventory	&operator=(const AItemTypeInventory &other) = delete;
	virtual ~AItemTypeInventory() = 0;
	AItemTypeInventory(EItemType ItemType, const std::string& InName): InventoryType_(ItemType), Name(InName) { }

	// Getter
	const std::string&	GetInventoryName(void) const { return (this->Name); }
	EItemType			GetInventoryType(void) const { return (this->InventoryType_); }
	int					GetItemSize(void) const { return (static_cast<int>(this->Items_.size())); }
	const AItem*		GetItem(int InItemIdx);
	const AItem*		GetItem(const AItem* InputItem);

	bool	AddItem(const AItem* InItem);

	// 인벤토리 상호작용 리스트.
	virtual void	UsetItem(Character* InPlayer) = 0;
	virtual void	SaleItem(Character* InPlayer, EShopType InShopType);
	std::pair<const AItem*, int>	SelectItem(void);
	void			PrintItemList(void) const;

protected:
	const AItem* GetItemPtr_(int InItemIdx) const { return (InItemIdx < Items_.size() ? Items_[InItemIdx].first : nullptr); }

	static constexpr int	kMaxItemStore_ = 20;
private:

	std::string	Name;
	EItemType	InventoryType_ = EItemType::None;
	TItemVector	Items_;
};
