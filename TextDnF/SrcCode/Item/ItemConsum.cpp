#include "./ItemConsum.h"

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

void ItemConsum::Use(Character* InCharacter) const
{
	InCharacter->RecorverHP(this->ItemHealthRestore_);
	InCharacter->RecorverMP(this->ItemManaRestore_);
	InCharacter->RestoreDamageEffectState(static_cast<ECommonDamageEffect>(this->ItemDamageEffectRestore_));
}
