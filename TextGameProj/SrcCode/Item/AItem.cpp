#include "./AItem.h"

//const std::string	AItem::JsonId_ = "id";
//const std::string	AItem::JsonItemName_ = "name";
//const std::string	AItem::JsonPurchasePrice_ = "purchasePrice";
//const std::string	AItem::JsonSalePrice_ = "salePrice";

AItem::AItem()
	:ItemId_(kInitIntVal),
	ItemType_(EItemType::None),
	ItemPurchasePrice_(kInitIntVal),
	ItemSalePrice_(kInitIntVal)
{
}

AItem::AItem(const AItem& other)
	:ItemId_(other.ItemId_),
	ItemName_(other.ItemName_),
	ItemType_(other.ItemType_),
	ItemPurchasePrice_(other.ItemPurchasePrice_),
	ItemSalePrice_(other.ItemSalePrice_)
{
}

AItem::~AItem() = default;

//AItem::AItem(nlohmann::json ItemData)
//{
//	this->ItemId_ = ItemData[this->JsonId_];
//	//this->ItemType_ = ItemType;
//	this->ItemName_ = ItemData[this->JsonItemName_];
//	this->ItemPurchasePrice_ = ItemData[this->JsonPurchasePrice_];
//	this->ItemSalePrice_ = ItemData[this->JsonSalePrice_];
//}

AItem::AItem(nlohmann::json ItemData, EItemType ItemType)
	:ItemType_(ItemType)
{
	//std::ifstream	ItemFile(ItemPath);
	//nlohmann::json	ItemData;

	this->ItemId_ = ItemData[this->JsonId_];
	this->ItemType_ = ItemType;
	this->ItemName_ = ItemData[this->JsonItemName_];
	this->ItemPurchasePrice_ = ItemData[this->JsonPurchasePrice_];
	this->ItemSalePrice_ = ItemData[this->JsonSalePrice_];
}

AItem& AItem::operator=(const AItem& other)
{
	if (this != &other)
	{
		this->ItemId_ = other.ItemId_;
		this->ItemName_ = other.ItemName_;
		this->ItemType_ = other.ItemType_;
		this->ItemPurchasePrice_ = other.ItemPurchasePrice_;
		this->ItemSalePrice_ = other.ItemSalePrice_;
	}
	return (*this);
}

void	AItem::SetItemId(int ItemId)
{
	this->ItemId_ = ItemId;
}

void	AItem::SetItemName(const std::string& ItemName)
{
	this->ItemName_ = ItemName;
}

void	AItem::SetItemType(EItemType ItemType)
{
	this->ItemType_ = ItemType;
}

void	AItem::SetItemPurchasePrice(int ItemPurchaseCost)
{
	this->ItemPurchasePrice_ = ItemPurchaseCost;
}

void	AItem::SetItemSalePrice(int ItemSaleCost)
{
	this->ItemSalePrice_ = ItemSaleCost;
}

int	AItem::GetItemId(void) const
{
	return (this->ItemId_);
}

const std::string& AItem::GetItemName(void) const
{
	return (this->ItemName_);
}

EItemType	AItem::GetItemType(void) const
{
	return (this->ItemType_);
}

int	AItem::GetItemPurchasePrice(void) const
{
	return (this->ItemPurchasePrice_);
}

int	AItem::GetItemSalePrice(void) const
{
	return (this->ItemSalePrice_);
}
