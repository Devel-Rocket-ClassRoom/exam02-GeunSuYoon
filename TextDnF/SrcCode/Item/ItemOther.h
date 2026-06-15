#pragma once

#include "./AItem.h"

//class AItem {};

class ItemOther: public AItem
{
public:
	ItemOther()
		: AItem()
	{}
	ItemOther(const ItemOther& InOther) = delete;
	~ItemOther() override = default;
	ItemOther& operator=(const ItemOther& InOther) = delete;

	ItemOther(nlohmann::json InData)
		: AItem(InData, EItemType::Other)
	{}

	//virtual void	Use(Character* InCharacter) const override {};

};
