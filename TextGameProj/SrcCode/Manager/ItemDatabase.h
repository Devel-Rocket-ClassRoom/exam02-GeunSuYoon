#pragma once

#include "../Item/AItem.h"
#include "../Item/ItemConsum.h"
#include "../Item/ItemEquip.h"
#include "../Item/ItemOther.h"
#include "../Utils/MyDefine/MyTypedef.h"

class ItemDatabase
{
public:
	static ItemDatabase& GetInstance();

	ItemDatabase(const ItemDatabase&) = delete;
	ItemDatabase& operator=(const ItemDatabase&) = delete;

	const AItem* GetItem(const std::string& InName) const;

	std::vector<const AItem*> GenItemList(
		const TItemDropTable& InItemDropTable) const;

private:
	ItemDatabase();
	~ItemDatabase();

	static AItem* Create(const nlohmann::json& JsonData);

private:
	TItemTable ItemTable_;

	static constexpr const char*	JsonType_ = "type";
};
