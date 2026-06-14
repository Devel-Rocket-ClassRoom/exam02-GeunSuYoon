#include "./ItemConsum.h"

//const std::string	ItemConsum::JsonDescription_ = "description";
//const std::string	ItemConsum::JsonUseMessage_ = "useMessage";
//const std::string	ItemConsum::JsonHealthRestore_ = "healthRestore";
//const std::string	ItemConsum::JsonManaRestore_ = "manaRestore";
//const std::string	ItemConsum::JsonDamageEffectRestore_ = "damageEffectRestore";

ItemConsum::ItemConsum()
	: AItem(),
	ItemHealthRestore_(kInitIntVal),
	ItemManaRestore_(kInitIntVal),
	ItemDamageEffectRestore_(kInitIntVal)
{
	this->SetItemType(EItemType::Consum);
}

ItemConsum::ItemConsum(const ItemConsum& other)
	: AItem(other),
	ItemHealthRestore_(kInitIntVal),
	ItemManaRestore_(kInitIntVal),
	ItemDamageEffectRestore_(kInitIntVal)
{
	this->SetItemType(EItemType::Consum);
}

ItemConsum& ItemConsum::operator=(const ItemConsum& other)
{
	if (this != &other)
	{
		AItem::operator=(other);
		//this->SetItemId(other.GetItemId());
		//this->SetItemType(other.GetItemType());
		//this->SetItemPurchasePrice(other.GetItemPurchasePrice());
		//this->SetItemSalePrice(other.GetItemSalePrice());
		this->ItemDescription_ = other.ItemDescription_;
		this->ItemUseMessage_ = other.ItemUseMessage_;
		this->ItemHealthRestore_ = other.ItemHealthRestore_;
		this->ItemManaRestore_ = other.ItemManaRestore_;
		this->ItemDamageEffectRestore_ = other.ItemDamageEffectRestore_;
	}
	return (*this);
}

ItemConsum::ItemConsum(nlohmann::json ItemConsumData)
	: AItem(ItemConsumData, EItemType::Consum)
{
	this->ItemDescription_ = ItemConsumData[this->JsonDescription_];
	this->ItemUseMessage_ = ItemConsumData[this->JsonUseMessage_];
	this->ItemHealthRestore_ = ItemConsumData[this->JsonHealthRestore_];
	this->ItemManaRestore_ = ItemConsumData[this->JsonManaRestore_];
	this->ItemDamageEffectRestore_ = ItemConsumData[this->JsonDamageEffectRestore_];
}

//AItem* ItemConsum::clone(void) const
//{
//	AItem* NewItemConsum = new ItemConsum(*this);
//
//	return (NewItemConsum);
//}

void ItemConsum::Use(Character* InCharacter) const
{
	InCharacter->RecorverHP(this->ItemHealthRestore_);
	InCharacter->RecorverMP(this->ItemManaRestore_);
	InCharacter->RestoreDamageEffectState(static_cast<ECommonDamageEffect>(this->ItemDamageEffectRestore_));
}
