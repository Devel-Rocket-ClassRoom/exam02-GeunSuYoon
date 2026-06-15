#pragma once

#include "./AItem.h"
#include "../User/Character/Character.h"
//#include "../../Utils/json.hpp"

//class AItem;

class ItemConsum: public AItem
{
public:
	ItemConsum(void);
	ItemConsum(const ItemConsum& other);
	ItemConsum &operator=(const ItemConsum& other);
	virtual ~ItemConsum() override = default;

	ItemConsum(nlohmann::json ItemConsumData);

	// Normal Func
	//AItem*	clone(void) const override;
	void	Use(Character* InCharacter) const;

	const std::string&	GetItemDescription(void) const { return (this->ItemDescription_); }
	const std::string&	GetItemUseMessage(void) const { return (this->ItemUseMessage_); }

private:
	std::string	ItemDescription_;			// 아이템 설명
	std::string	ItemUseMessage_;			// 아이템 사용시 출력 문장
	float		ItemHealthRestore_ = kInitFloatVal;			// 아이템 체력 회복량
	float		ItemManaRestore_ = kInitFloatVal;			// 아이템 마나 회복량
	int			ItemDamageEffectRestore_ = static_cast<int>(ECommonDamageEffect::None);	// 아이템 상태이상 회복

	static constexpr const char*	JsonDescription_ = "description";;
	static constexpr const char*	JsonUseMessage_ = "useMessage";;
	static constexpr const char*	JsonHealthRestore_ = "healthRestore";;
	static constexpr const char*	JsonManaRestore_ = "manaRestore";;
	static constexpr const char*	JsonDamageEffectRestore_ = "damageEffectRestore";;
};
