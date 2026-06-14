#include "./ItemTypeInventory.h"

const AItem* ItemTypeInventory::GetItem(int InItemIdx)
{
	if (InItemIdx >= 0 && InItemIdx < this->Items_.size())
	{
		//auto Iter = this->Items_[InItemIdx];
		const AItem*	Target = this->Items_[InItemIdx].first;

		this->Items_[InItemIdx].second--;
		if (this->Items_[InItemIdx].second == 0)
		{
			this->Items_.erase(Items_.begin() + InItemIdx);
		}
		return (Target);
	}
	MyErrLog("Error: ItemTypeInventory GetItem에 알 수 없는 값이 입력됐습니다.\n");
	return (nullptr);
}

const AItem* ItemTypeInventory::GetItem(const AItem* InputItem)
{
	for (size_t ItemCount = 0; ItemCount < this->Items_.size(); ItemCount++)
	{
		if (this->Items_[ItemCount].first == InputItem)
		{
			this->Items_[ItemCount].second--;
			if (this->Items_[ItemCount].second == 0)
			{
				this->Items_.erase(Items_.begin() + ItemCount);
				return (InputItem);
			}
			break ;
		}
	}
	MyErrLog("Error: ItemTypeInventory::GetItem 존재하지 않는 아이템이 입력됐습니다[" + InputItem ->GetItemName() + "]\n");
	return (nullptr);
}

bool	ItemTypeInventory::AddItem(const AItem* InItem)
{
	for (TItemVector::iterator Iter = this->Items_.begin();
		Iter != this->Items_.end(); Iter++)
	{
		if (InItem->GetItemId() == Iter->first->GetItemId())
		{
			Iter->second++;
			return (true);
		}
	}
	if (this->Items_.size() == kMaxItemStore_)
	{
		return (false);
	}
	this->Items_.push_back(std::make_pair(InItem, 1));
	return (true);
}

void ItemTypeInventory::UsetItem(Character* InPlayer)
{
	////std::string	InputStr;
	////int			InputNum = -1;
	//std::string	InputStr;
	//int			InputNum = -1;

	//while (InputNum)
	//{
	//	//this->Inventory_.PrintInventory();
	//	PrintScreenClear(UIOffset::GamePrompt);
	//	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	//	printf("사용할 아이템을 선택해주세요.");
	//	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
	//	printf("0번을 선택하면 창이 닫힙니다.");
	//	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	//	do
	//	{
	//		std::getline(std::cin, InputStr);
	//		InputNum = atoi(InputStr.c_str());
	//		ClearOneLine(UIOffset::GamePrompt, 0);
	//	} while (InputNum < 0 && InputNum > this->Items_.size());
	//	if (InputNum)
	//	{	
	//		PrintScreenClear(UIOffset::GamePrompt);
	//		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	//		printf("아이템을 사용하시겠습니까?");
	//		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
	//		printf("그냥 엔터를 누르면 다시 선택합니다.");
	//		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 5);
	//		printf("[아이템 정보]");
	//		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 6);
	//		// 타입별로 부모 자식 클래스 생성해서 하는게 나을거 같다...
	//		// 장비는 기존 장비와 대비해서 스텟 보여주기
	//		// 소모품은 아이템 설명 보여주기
	//		// 기타는 아무것도 하지 않고 가격만 보여주기
	//		//printf("%s", this->Items_[InputNum].first->GetItemName());
	//		//MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 7);
	//		//printf("%s", this->Items_[InputNum].first->GetDescription());
	//		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	//		std::string	TmpStr;
	//		std::getline(std::cin, TmpStr);
	//		if (TmpStr.size())
	//		{
	//			// 아이템 사용
	//		}
	//	}
	//}
}

void	ItemTypeInventory::SaleItem(Character* InPlayer, EShopType InShopType)
{
	std::string	InputStr;
	int			InputNum = -1;

	while (true)
	{
		this->PrintItemList();
		const AItem*	TargetItem = this->SelectItem();

		if (TargetItem == nullptr)
			return ;
		int	SalePrice = TargetItem->GetItemSalePrice();
		if (InShopType == EShopType::Dungeon)
		{
			SalePrice = static_cast<int>(static_cast<float>(SalePrice) * 0.8f);
			SalePrice = SalePrice == 0 ? 1 : SalePrice;
			PrintScreenClear(UIOffset::GamePrompt);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("%s의 가격은 던전 패널티가 적용되어 %d Gold입니다.", TargetItem->GetItemName().c_str(), SalePrice);

		}
		else
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("%s의 가격은 %d Gold입니다.", TargetItem->GetItemName().c_str(), SalePrice);
		}
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("판매하시려면 [Y]키를 입력해주세요.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
		if (IsYes(InputStr))
		{
			PrintScreenClear(UIOffset::GamePrompt);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("%d Gold를 획득했습니다.", SalePrice);
			InPlayer->TakeGold(SalePrice);
		}
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::string	TmpStr;
		std::getline(std::cin, TmpStr);
	}
}

const AItem* ItemTypeInventory::SelectItem(void)
{
	std::string	InputStr;
	int			InputNum = -1;

	PrintScreenClear(UIOffset::GamePrompt);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	printf("아이템을 선택해주세요.");
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
	printf("0번을 선택하면 창이 닫힙니다.");
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	do
	{
		std::getline(std::cin, InputStr);
		InputNum = atoi(InputStr.c_str());
		ClearOneLine(UIOffset::GamePrompt, 0);
	} while (InputNum < 0 && InputNum > static_cast<int>(this->Items_.size()));
	if (InputNum)
	{
		const AItem* TargetItem = Items_[InputNum - 1].first;

		if (TargetItem != nullptr)
		{
			return (TargetItem);
		}
		else
		{
			MyErrLog("Error: ItemTypeInventory::SelectItem 알 수 없는 Index가 통과했습니다.\n");
			return (nullptr);
		}
	}
	return (nullptr);
}

void ItemTypeInventory::PrintItemList(void) const
{
	PrintScreenClear(UIOffset::GameScreen);
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y);
	printf("%s 목록", this->Name.c_str());

	PrintScreenClear(UIOffset::GameScreen);
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y);
		//for (auto Iter = this->Items_.begin(); Iter != this->Items_.end(); Iter++)
	if (this->Items_.size())
	{
		for (size_t TypeCount = 0; TypeCount < this->Items_.size(); TypeCount++)
		{
			MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + TypeCount);
			printf("%zu. %s: %d개", 
				TypeCount + 1,
				this->Items_[TypeCount].first->GetItemName().c_str(),
				this->Items_[TypeCount].second);
		}
	}
	else
	{
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y);
		printf("없음.");
	}
}
