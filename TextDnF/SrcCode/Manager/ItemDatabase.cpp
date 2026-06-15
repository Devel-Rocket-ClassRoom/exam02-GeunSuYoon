#include "ItemDatabase.h"

// 아이템 목록 전체 생성
ItemDatabase::ItemDatabase(void)
{
	for (const auto& Entry : std::filesystem::recursive_directory_iterator(kItemPath))
	{
		if (Entry.path().extension() != ".json")
		{
			continue;
		}
		nlohmann::json	ItemData = ReadJsonFile(Entry.path());
		if (ItemData == NULL)
		{
			continue;
		}
		AItem* NewItem = this->Create(ItemData);

		if (NewItem == nullptr)
		{
			MyErrLog("Error: Enginne LoadItem_이 알 수 없는 Json파일을 읽었습니다.\n");
			continue;
		}
		this->ItemTable_[NewItem->GetItemName()] = NewItem;
	}
}

ItemDatabase::~ItemDatabase(void)
{
	for (auto Iter = this->ItemTable_.begin();
		Iter != this->ItemTable_.end(); Iter++)
	{
		if (Iter->second)
			delete Iter->second;
		Iter->second = nullptr;
	}
}

// 아이템 타입 따라서 실제 타입 만들기
AItem* ItemDatabase::Create(const nlohmann::json& JsonData)
{
	std::string ItemType = JsonData["itemType"];

	if (ItemType == "consum")
	{
		return new ItemConsum(JsonData);
	}
	else if (ItemType == "equip")
	{
		return new ItemEquip(JsonData);
	}
	else if (ItemType == "other")
	{
		return new ItemOther(JsonData);
	}
	MyErrLog("Error: ItemDatabase::Create 알 수 없는 타입의 아이템이 들어왔습니다:[" + ItemType + "]\n");
	return (nullptr);
}

ItemDatabase& ItemDatabase::GetInstance()
{
	static ItemDatabase Instance;

	return (Instance);
}

// 아이템 반환
const AItem* ItemDatabase::GetItem(const std::string& InName) const
{
	auto Iter = this->ItemTable_.find(InName);

	if (Iter == this->ItemTable_.end())
	{
		MyErrLog(
			"Error: ItemDatabase::GetItem 알 수 없는 아이템 이름 [" +
			InName + "]");

		return (nullptr);
	}
	return (Iter->second);
}

// 적 아이템 드롭 테이블 기반으로 아이템 반환
std::vector<const AItem*> ItemDatabase::GenItemList(const TItemDropTable& InItemDropTable) const
{
	std::vector<const AItem*>	RetTable;

	for (int TableCount = 0; TableCount < InItemDropTable.size(); TableCount++)
	{
		if (GetProbability() < InItemDropTable[TableCount].second)
			RetTable.push_back(InItemDropTable[TableCount].first);
	}
	return (RetTable);
}
