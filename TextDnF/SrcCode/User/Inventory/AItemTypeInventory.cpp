#include "./AItemTypeInventory.h"

// 가상 소멸자
AItemTypeInventory::~AItemTypeInventory()
{
}

// 인덱스로 아이템을 가져온다.
// 가져올 경우 해당 아이템 수량을 1 감소시키며,
// 수량이 0이 되면 인벤토리에서 제거한다.
const AItem* AItemTypeInventory::GetItem(int InItemIdx)
{
	if (InItemIdx >= 0 && InItemIdx < this->Items_.size())
	{
		const AItem* Target = this->Items_[InItemIdx].first;

		this->Items_[InItemIdx].second--;

		if (this->Items_[InItemIdx].second == 0)
		{
			this->Items_.erase(Items_.begin() + InItemIdx);
		}
		return (Target);
	}

	MyErrLog("Error: AItemTypeInventory GetItem에 알 수 없는 값이 입력됐습니다.\n");
	return (nullptr);
}

// 아이템 포인터를 이용해 아이템을 가져온다.
// 수량을 1 감소시키고 수량이 0이면 제거한다.
const AItem* AItemTypeInventory::GetItem(const AItem* InputItem)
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
			break;
		}
	}

	MyErrLog("Error: AItemTypeInventory::GetItem 존재하지 않는 아이템이 입력됐습니다[" + InputItem->GetItemName() + "]\n");
	return (nullptr);
}

// 아이템을 인벤토리에 추가한다.
// 동일한 아이템이 존재하면 수량만 증가시킨다.
bool	AItemTypeInventory::AddItem(const AItem* InItem)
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

	// 인벤토리 최대 용량 검사
	if (this->Items_.size() == kMaxItemStore_)
	{
		return (false);
	}

	this->Items_.push_back(std::make_pair(InItem, 1));
	return (true);
}

// 아이템 판매 메뉴
void	AItemTypeInventory::SaleItem(Character* InPlayer, EShopType InShopType)
{
	std::string	InputStr;

	while (true)
	{
		this->PrintItemList();

		std::pair<const AItem*, int> TargetItem = this->SelectItem();

		if (TargetItem.first == nullptr)
			return;

		int	SalePrice = TargetItem.first->GetItemSalePrice();

		// 던전 상점에서는 판매 가격 패널티 적용
		if (InShopType == EShopType::Dungeon)
		{
			SalePrice = static_cast<int>(static_cast<float>(SalePrice) * 0.8f);
			SalePrice = SalePrice == 0 ? 1 : SalePrice;

			PrintScreenClear(UIOffset::GamePrompt);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("%s의 가격은 던전 패널티가 적용되어 %d Gold입니다.",
				TargetItem.first->GetItemName().c_str(),
				SalePrice);
		}
		else
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("%s의 가격은 %d Gold입니다.",
				TargetItem.first->GetItemName().c_str(),
				SalePrice);
		}

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("판매하시려면 [Y]키를 입력해주세요.");

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);

		if (IsYes(InputStr))
		{

			PrintScreenClear(UIOffset::GamePrompt);

			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("판매 수량을 입력해주세요.");
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
			int			InputNum = atoi(InputStr.c_str());

			InputNum = InputNum < TargetItem.second ? InputNum : TargetItem.second;
			InputNum = InputNum >= 0 ? InputNum : 0;
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
			printf("%d개를 판매하시겠습니까? %d Gold를 얻습니다", InputNum, SalePrice * InputNum);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
			printf("맞다면 [Y]를 입력해주세요.");
			ClearOneLine(UIOffset::GamePrompt, 0);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
			PrintScreenClear(UIOffset::GamePrompt);
			if (IsYes(InputStr))
			{
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
				printf("%d Gold를 획득했습니다.", SalePrice * InputNum);
				InPlayer->TakeGold(SalePrice * InputNum);
				TargetItem.second -= InputNum;
				if (TargetItem.second == 0)
				{
					for (auto Iter = this->Items_.begin(); Iter != this->Items_.end(); Iter++)
					{
						if (Iter->first == TargetItem.first)
						{
							this->Items_.erase(Iter);
							break ;
						}
					}
				}
			}
			else
			{
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
				printf("취소했습니다.");
			}
		}

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);

		std::string	TmpStr;
		std::getline(std::cin, TmpStr);
	}
}

// 인벤토리에서 아이템 하나를 선택한다.
std::pair<const AItem*, int> AItemTypeInventory::SelectItem(void)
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
	} while (InputNum < 0 || InputNum > static_cast<int>(this->Items_.size()));

	if (InputNum)
	{
		std::pair<const AItem*, int> TargetItem = Items_[InputNum - 1];

		if (TargetItem.first != nullptr)
		{
			return (TargetItem);
		}
		else
		{
			MyErrLog("Error: AItemTypeInventory::SelectItem 알 수 없는 Index가 통과했습니다.\n");
			return (std::make_pair(nullptr, -1));
		}
	}

	return (std::make_pair(nullptr, -1));
}

// 현재 인벤토리의 아이템 목록을 출력한다.
void AItemTypeInventory::PrintItemList(void) const
{
	PrintScreenClear(UIOffset::GameScreen);

	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y);
	printf("%s 목록", this->Name.c_str());

	PrintScreenClear(UIOffset::GameScreen);

	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y);

	if (this->Items_.size())
	{
		for (size_t TypeCount = 0; TypeCount < this->Items_.size(); TypeCount++)
		{
			MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + static_cast<int>(TypeCount));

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