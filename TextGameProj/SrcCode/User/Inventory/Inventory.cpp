#include "./Inventory.h"
#include "./ItemTypeConsumInventory.h"
#include "./ItemTypeEquipInventory.h"
#include "./ItemTypeOtherInventory.h"

Inventory::Inventory()
{
	this->ItemTypeInventory_[EItemType::Equip] = new ItemTypeEquipInventory();
	this->ItemTypeInventory_[EItemType::Consum] = new ItemTypeConsumInventory();
	this->ItemTypeInventory_[EItemType::Other] = new ItemTypeOtherInventory();
}

Inventory::~Inventory(void)
{
	delete this->ItemTypeInventory_[EItemType::Equip];
	delete this->ItemTypeInventory_[EItemType::Consum];
	delete this->ItemTypeInventory_[EItemType::Other];

	this->ItemTypeInventory_[EItemType::Equip] = nullptr;
	this->ItemTypeInventory_[EItemType::Consum] = nullptr;
	this->ItemTypeInventory_[EItemType::Other] = nullptr;
}

bool	Inventory::AddItem(const AItem* InItem)
{
	switch (InItem->GetItemType())
	{
	case (EItemType::Equip):
	{
		return (ItemTypeInventory_[EItemType::Equip]->AddItem(InItem));
	}
	case (EItemType::Consum):
	{
		return (ItemTypeInventory_[EItemType::Consum]->AddItem(InItem));
	}
	case (EItemType::Other):
	{
		return (ItemTypeInventory_[EItemType::Other]->AddItem(InItem));
	}
	default:
	{
		MyErrLog("Error: Inventory AddItem에 알 수 없는 타입의 아이템 [" + InItem->GetItemName() + "]가 들어왔습니다");
		return (false) ;
	}
	}
}

const AItem*	Inventory::GetItem(EItemType InItemType, size_t InItemIdx)
{
	switch (InItemType)
	{
	case (EItemType::Equip):
	{
		return (ItemTypeInventory_[EItemType::Equip]->GetItem(InItemIdx));
	}
	case (EItemType::Consum):
	{
		return (ItemTypeInventory_[EItemType::Consum]->GetItem(InItemIdx));
	}
	case (EItemType::Other):
	{
		return (ItemTypeInventory_[EItemType::Other]->GetItem(InItemIdx));
	}
	default:
	{
		MyErrLog("Error: Inventory AddItem에 알 수 없는 아이템 타입이 들어왔습니다");
		return (nullptr);
	}
	}
}

void	Inventory::PrintInventory(void) const
{
	PrintScreenClear(UIOffset::GameScreen);
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
	printf("[인벤토리]");

	for (size_t TypeCount = 0; TypeCount < kTypeSize; TypeCount++)
	{
		auto Iter =	this->ItemTypeInventory_.find(kTypes[TypeCount]);

		if (Iter != this->ItemTypeInventory_.end())
		{
			MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 3 + 2 * TypeCount);
			printf("%zu. %s", TypeCount + 1, Iter->second->GetInventoryName().c_str());
		}
	}
}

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
				//this->ItemTypeInventory_[kTypes[typeIndex]]->PrintItemList();
				this->ItemTypeInventory_[kTypes[typeIndex]]->UsetItem(InPlayer);
			}
		}
	}
}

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
				//this->ItemTypeInventory_[kTypes[typeIndex]]->PrintItemList();
				this->ItemTypeInventory_[kTypes[typeIndex]]->SaleItem(InPlayer, InShopType);
			}
		}
	}
}
