#include "ItemTypeConsumInventory.h"

void ItemTypeConsumInventory::UsetItem(Character* InPlayer)
{
	std::string	InputStr;
	//int			InputNum = -1;

	while (true)
	{
		this->PrintItemList();
		std::pair<const AItem*, int> TargetItem = this->SelectItem();
		if (TargetItem.first)
		{
			//const AItem* TargetItem = this->GetItemPtr_(InputNum - 1);

			if (TargetItem.first->GetItemType() == EItemType::Consum)
			{
				const ItemConsum* TargetItemConsum = static_cast<const ItemConsum*>(TargetItem.first);

				PrintScreenClear(UIOffset::GameScreen);
				PrintScreenClear(UIOffset::GamePrompt);
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
				printf("아이템을 사용하시겠습니까?");
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
				printf("사용하시려면 [Y]키를 입력해주세요.");
				MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
				printf("[아이템 정보]");
				MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 3);
				printf("이름: %s", TargetItemConsum->GetItemName().c_str());
				MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 4);
				printf("효과: %s", TargetItemConsum->GetItemDescription().c_str());
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
				std::string	TmpStr;
				std::getline(std::cin, TmpStr);
				if (IsYes(TmpStr))
				{
					TargetItemConsum->Use(InPlayer);
					PrintScreenClear(UIOffset::GamePrompt);
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
					printf("%s를 사용했습니다!", TargetItemConsum->GetItemName().c_str());
					this->GetItem(TargetItem.first);
				}
				InPlayer->PrintStatMini();
			}
			else
				MyErrLog("Error: ItemTypeConsumInventory::SelectItem 알 수 없는 아이템이 등록되었습니다.[" + TargetItem.first->GetItemName() + "]\n");
		}
		else
			break ;
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::string	TmpStr;
		std::getline(std::cin, TmpStr);
	}
}
