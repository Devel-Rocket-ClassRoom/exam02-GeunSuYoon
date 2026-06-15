#include "ItemTypeOtherInventory.h"

void ItemTypeOtherInventory::UsetItem(Character* InPlayer)
{
	std::string	InputStr;
	int			InputNum = -1;

	while (true)
	{
		this->PrintItemList();
		std::pair<const AItem*, int> TargetItem = this->SelectItem();
		if (TargetItem.first)
		{
			if (TargetItem.first->GetItemType() == EItemType::Other)
			{
				PrintScreenClear(UIOffset::GameScreen);
				MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
				printf("[아이템 정보]");
				MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 3);
				printf("이름: %s", TargetItem.first->GetItemName().c_str());
				MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 5);
				printf("판매 가격: %d", TargetItem.first->GetItemSalePrice());
				MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y);
			}
			else
				MyErrLog("Error: ItemTypeOtherInventory::SelectItem 알 수 없는 아이템이 등록되었습니다.[" + TargetItem.first->GetItemName() + "]\n");
		}
		else
		{
			break ;
		}
		std::string	TmpStr;
		std::getline(std::cin, TmpStr);
	}
}
