#pragma once

#include "../Utils/MyInclude.h"

class Character;

class AItem
{
public:
	AItem();
	AItem(const AItem &other);
	virtual AItem	&operator=(const AItem &other);
	virtual ~AItem() = 0;
	AItem(nlohmann::json ItemData, EItemType ItemType);

	// Getter
	int					GetItemId(void) const;
	const std::string	&GetItemName(void) const;
	EItemType			GetItemType(void) const;
	int					GetItemPurchasePrice(void) const;
	int					GetItemSalePrice(void) const;

protected:
	// Setter
	void	SetItemId(int ItemId);
	void	SetItemName(const std::string &ItemName);
	void	SetItemType(EItemType ItemType);
	void	SetItemPurchasePrice(int ItemPurchaseCost);
	void	SetItemSalePrice(int ItemSaleCost);

private:
	int			ItemId_;			// 아이템 고유번호
	std::string	ItemName_;			// 아이템 이름
	EItemType	ItemType_;			// 아이템 타입
	int			ItemPurchasePrice_;	// 아이템 구매 비용
	int			ItemSalePrice_;		// 아이템 판매 비용

	static constexpr const char*	JsonId_ = "id";;
	static constexpr const char*	JsonItemName_ = "name";;
	static constexpr const char*	JsonPurchasePrice_ = "purchasePrice";;
	static constexpr const char*	JsonSalePrice_ = "salePrice";;
};
