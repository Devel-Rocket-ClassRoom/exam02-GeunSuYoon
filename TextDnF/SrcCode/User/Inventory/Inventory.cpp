#include "./Inventory.h"
#include "./ItemTypeConsumInventory.h"
#include "./ItemTypeEquipInventory.h"
#include "./ItemTypeOtherInventory.h"

// Inventory 생성자
// 아이템 타입별 인벤토리를 생성한다.
Inventory::Inventory()
{
	this->AItemTypeInventory_[EItemType::Equip] = new ItemTypeEquipInventory();
	this->AItemTypeInventory_[EItemType::Consum] = new ItemTypeConsumInventory();
	this->AItemTypeInventory_[EItemType::Other] = new ItemTypeOtherInventory();
}

// Inventory 소멸자
// 생성한 타입별 인벤토리를 해제한다.
Inventory::~Inventory(void)
{
	delete this->AItemTypeInventory_[EItemType::Equip];
	delete this->AItemTypeInventory_[EItemType::Consum];
	delete this->AItemTypeInventory_[EItemType::Other];

	this->AItemTypeInventory_[EItemType::Equip] = nullptr;
	this->AItemTypeInventory_[EItemType::Consum] = nullptr;
	this->AItemTypeInventory_[EItemType::Other] = nullptr;
}

// 아이템을 타입에 맞는 인벤토리에 추가한다.
bool	Inventory::AddItem(const AItem* InItem)
{
	switch (InItem->GetItemType())
	{
	case (EItemType::Equip):
	{
		return (AItemTypeInventory_[EItemType::Equip]->AddItem(InItem));
	}
	case (EItemType::Consum):
	{
		return (AItemTypeInventory_[EItemType::Consum]->AddItem(InItem));
	}
	case (EItemType::Other):
	{
		return (AItemTypeInventory_[EItemType::Other]->AddItem(InItem));
	}
	default:
	{
		MyErrLog("Error: Inventory AddItem에 알 수 없는 타입의 아이템 [" + InItem->GetItemName() + "]가 들어왔습니다");
		return (false);
	}
	}
}

// 타입과 인덱스를 이용해 아이템을 가져온다.
const AItem* Inventory::GetItem(EItemType InItemType, size_t InItemIdx)
{
	switch (InItemType)
	{
	case (EItemType::Equip):
	{
		return (AItemTypeInventory_[EItemType::Equip]->GetItem(static_cast<int>(InItemIdx)));
	}
	case (EItemType::Consum):
	{
		return (AItemTypeInventory_[EItemType::Consum]->GetItem(static_cast<int>(InItemIdx)));
	}
	case (EItemType::Other):
	{
		return (AItemTypeInventory_[EItemType::Other]->GetItem(static_cast<int>(InItemIdx)));
	}
	default:
	{
		MyErrLog("Error: Inventory AddItem에 알 수 없는 아이템 타입이 들어왔습니다");
		return (nullptr);
	}
	}
}

// 인벤토리 타입 목록을 출력한다.
void	Inventory::PrintInventory(void) const
{
	PrintScreenClear(UIOffset::GameScreen);
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
	printf("[인벤토리]");

	for (size_t TypeCount = 0; TypeCount < kTypeSize; TypeCount++)
	{
		auto Iter = this->AItemTypeInventory_.find(kTypes[TypeCount]);

		if (Iter != this->AItemTypeInventory_.end())
		{
			MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 3 + 2 * static_cast<int>(TypeCount));
			printf("%zu. %s", TypeCount + 1, Iter->second->GetInventoryName().c_str());
		}
	}
}

// 사용할 인벤토리 타입을 선택하고
// 선택된 타입의 아이템 사용 메뉴를 연다.
void	Inventory::SelectUseInventory(Character* InPlayer)
{
	std::string	InputStr;
	int			InputNum = -1;

	while (InputNum)
	{
		this->PrintInventory();

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("인벤토리 타입을 선택해주세요.");

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("소지금 %d Gold", InPlayer->GetGold());

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
		printf("엔터를 누르면 창이 닫힙니다.");

		do
		{
			ClearOneLine(UIOffset::GamePrompt, 0);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);

			std::getline(std::cin, InputStr);
			InputNum = atoi(InputStr.c_str());
		} while ((InputNum < 0 || InputNum > this->kTypeSize) && InputStr.size());

		if (InputNum > 0 && InputNum <= this->kTypeSize)
		{
			size_t typeIndex = static_cast<size_t>(InputNum - 1);

			if (typeIndex < static_cast<size_t>(this->kTypeSize))
			{
				// 선택한 타입의 아이템 사용 메뉴 진입
				this->AItemTypeInventory_[kTypes[typeIndex]]->UsetItem(InPlayer);
			}
		}
	}
}

// 판매할 인벤토리 타입을 선택하고
// 선택된 타입의 아이템 판매 메뉴를 연다.
void Inventory::SelectSaleInventory(Character* InPlayer, EShopType InShopType)
{
	std::string	InputStr;
	int			InputNum = -1;

	while (InputNum)
	{
		this->PrintInventory();

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("인벤토리 타입을 선택해주세요.");

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("소지금 %d Gold", InPlayer->GetGold());

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
		printf("엔터를 누르면 창이 닫힙니다.");

		do
		{
			ClearOneLine(UIOffset::GamePrompt, 0);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);

			std::getline(std::cin, InputStr);
			InputNum = atoi(InputStr.c_str());
		} while ((InputNum < 0 || InputNum > this->kTypeSize) && InputStr.size());

		if (InputNum > 0 && InputNum <= this->kTypeSize)
		{
			size_t typeIndex = static_cast<size_t>(InputNum - 1);

			if (typeIndex < static_cast<size_t>(this->kTypeSize))
			{
				// 선택한 타입의 아이템 판매 메뉴 진입
				this->AItemTypeInventory_[kTypes[typeIndex]]->SaleItem(InPlayer, InShopType);
			}
		}
	}
}