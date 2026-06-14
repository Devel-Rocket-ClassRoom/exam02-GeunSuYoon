#include "Shop.h"

void	Shop::EnterShop(Character* InPlayer, ETownType InTownType, EShopType InShopType)
{
	std::pair<TShopItemList, TShopItemList>	ShopList = Shop::GenShop_(InTownType, InShopType);
	int	SelectNum = -1;

	do
	{
		Shop::PrintPerchaseSail_();
		SelectNum = Shop::SelectPurchaseSale_(InPlayer);
		if (SelectNum == 1)
		{
			Shop::EnterPurchase_(InPlayer, ShopList);
		}
		else if (SelectNum == 2)
		{
			Shop::EnterSale_(InPlayer, InShopType);
		}
	} while (SelectNum);
}

void	Shop::EnterSale_(Character* InPlayer, EShopType InShopType)
{
	PrintScreenClear(UIOffset::EventVisual);
	InPlayer->SaleInventory(InShopType);
}

void Shop::EnterPurchase_(Character* InPlayer, std::pair<TShopItemList, TShopItemList>& InShopIist)
{
	int	SelectNum = -1;

	do
	{
		Shop::PrintCategory_();
		SelectNum = Shop::SelectPurchaseItemType_(InPlayer);
		if (SelectNum == 1)
		{
			Shop::EnterPurchaseConsum_(InPlayer, InShopIist.first);
		}
		else if (SelectNum == 2)
		{
			Shop::EnterPurchaseEquip_(InPlayer, InShopIist.second);
		}
	} while (SelectNum);
}

void Shop::EnterPurchaseConsum_(Character* InPlayer, TShopItemList& InShopList)
{
	std::string	InputStr;
	int			SelectNum = -1;

	do
	{
		Shop::PrintConsumItem_(InShopList);
		SelectNum = Shop::SelectPurchaseItem_(InPlayer, InShopList);
		if (SelectNum > 0 && SelectNum <= InShopList.size())
		{
			std::pair<const AItem*, int>	TargetItem = InShopList[SelectNum - 1];

			PrintScreenClear(UIOffset::GamePrompt);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("%s의 가격은 %d Gold입니다.", TargetItem.first->GetItemName().c_str(), TargetItem.second);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
			printf("구매하시려면 [Y]를 눌러주세요.");
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
			if (IsYes(InputStr))
			{
				if (InPlayer->GetGold() < TargetItem.second)
				{
					PrintScreenClear(UIOffset::GamePrompt);
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
					printf("소지금이 부족합니다.");
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
					std::getline(std::cin, InputStr);
					continue ;
				}
				else if (!InPlayer->AddItem(TargetItem.first))
				{
					PrintScreenClear(UIOffset::GamePrompt);
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
					printf("인벤토리 칸이 부족합니다.");
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
					std::getline(std::cin, InputStr);
					continue;
				}
				InPlayer->UseGold(TargetItem.second);
				PrintScreenClear(UIOffset::GamePrompt);
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
				printf("%s를 구매했습니다.", TargetItem.first->GetItemName().c_str());
				//MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
				std::getline(std::cin, InputStr);
			}
		}
	} while (SelectNum);
}

void Shop::EnterPurchaseEquip_(Character* InPlayer, TShopItemList& InShopList)
{
	std::string	InputStr;
	int			SelectNum = -1;

	do
	{
		Shop::PrintEquipItem_(InShopList);
		SelectNum = Shop::SelectPurchaseItem_(InPlayer, InShopList);
		if (SelectNum > 0 && SelectNum <= InShopList.size())
		{
			std::pair<const AItem*, int>	TargetItem = InShopList[SelectNum - 1];

			PrintScreenClear(UIOffset::GamePrompt);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("%s의 가격은 %d Gold입니다.", TargetItem.first->GetItemName().c_str(), TargetItem.second);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
			printf("구매하시려면 [Y]를 눌러주세요.");
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
			if (IsYes(InputStr))
			{
				if (InPlayer->GetGold() < TargetItem.second)
				{
					PrintScreenClear(UIOffset::GamePrompt);
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
					printf("소지금이 부족합니다.");
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
					std::getline(std::cin, InputStr);
					continue;
				}
				else if (!InPlayer->AddItem(TargetItem.first))
				{
					PrintScreenClear(UIOffset::GamePrompt);
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
					printf("인벤토리 칸이 부족합니다.");
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
					std::getline(std::cin, InputStr);
					continue;
				}
				InPlayer->UseGold(TargetItem.second);
				PrintScreenClear(UIOffset::GamePrompt);
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
				printf("%s를 구매했습니다.", TargetItem.first->GetItemName().c_str());
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
				std::getline(std::cin, InputStr);
			}
		}
	} while (SelectNum);
}

void Shop::PrintCategory_(void)
{
	PrintScreenClear(UIOffset::EventVisual);
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y);
	printf("[상점]");
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 2);
	printf("어떤 종류를 구매하실건지 선택해주세요.");
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 4);
	printf("1. 소모품");
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 6);
	printf("2. 장비");
}

void Shop::PrintPerchaseSail_(void)
{
	PrintScreenClear(UIOffset::EventVisual);
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 1);
	printf("구매 판매를 선택해주세요.");
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 3);
	printf("1. 구매");
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 5);
	printf("2. 판매");
}

void Shop::PrintConsumItem_(TShopItemList& InShopList)
{
	PrintScreenClear(UIOffset::EventVisual);
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y);
	printf("[소모품]");

	for (size_t ListCount = 0; ListCount < InShopList.size(); ListCount++)
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + ListCount + 1);
		printf("%zu. %s: %d Gold", ListCount + 1, InShopList[ListCount].first->GetItemName().c_str(), InShopList[ListCount].second);
	}
}

void Shop::PrintEquipItem_(TShopItemList& InShopList)
{
	PrintScreenClear(UIOffset::EventVisual);
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y);
	printf("[장비]");

	for (size_t ListCount = 0; ListCount < InShopList.size(); ListCount++)
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + ListCount + 1);
		printf("%zu. %s: %d Gold", ListCount + 1, InShopList[ListCount].first->GetItemName().c_str(), InShopList[ListCount].second);
	}
}

std::pair<TShopItemList, TShopItemList> Shop::GenShop_(ETownType InTownType, EShopType InShopType)
{
	//ItemDatabase	InItemDB = ItemDatabase::GetInstance();
	ShopListType	ShopList = kShopListMapper.at(InTownType);
	size_t			ShopListCount = 0;
	TShopItemList	ItemConsumList;
	TShopItemList	ItemEquipList;

	while (ShopList[ShopListCount])
	{
		const AItem* TargetItem = ItemDatabase::GetInstance().GetItem(ShopList[ShopListCount]);

		if (TargetItem == nullptr)
		{
			MyErrLog("Error: Shop::Shop 알 수 없는 아이템 이름이 들어왔습니다[" + std::string(ShopList[ShopListCount]) + "]");
		}
		else if (TargetItem->GetItemType() == EItemType::Consum)
		{
			if (InShopType == EShopType::Dungeon)
				ItemConsumList.push_back(std::make_pair(TargetItem,
					static_cast<int>(static_cast<float>(TargetItem->GetItemPurchasePrice()) * kDungeonExtraCharge)));
			else
				ItemConsumList.push_back(std::make_pair(TargetItem, TargetItem->GetItemPurchasePrice()));

		}
		else if (TargetItem->GetItemType() == EItemType::Equip)
		{
			if (InShopType == EShopType::Dungeon)
				ItemEquipList.push_back(std::make_pair(TargetItem,
					static_cast<int>(static_cast<float>(TargetItem->GetItemPurchasePrice()) * kDungeonExtraCharge)));
			else
				ItemEquipList.push_back(std::make_pair(TargetItem, TargetItem->GetItemPurchasePrice()));
		}
		else
		{
			MyErrLog("Error: Shop::Shop 잘못된 타입의 아이템이 들어왔습니다[" + TargetItem->GetItemName() + "]\n");
		}
		ShopListCount++;
	}
	return (std::make_pair(ItemConsumList, ItemEquipList));
}

int Shop::SelectPurchaseSale_(Character* InPlayer)
{
	std::string	InputStr;
	int			SelectPS = -1;

	do
	{
		PrintScreenClear(UIOffset::GamePrompt);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("구매할지 판매할지 선택해주세요.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("엔터를 누르면 창을 닫습니다.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
		SelectPS = atoi(InputStr.c_str());
	} while ((SelectPS < 0 && SelectPS > kSelectPurchaseSaleSize) && InputStr.size());
	return (SelectPS);
}

int Shop::SelectPurchaseItemType_(Character* InPlayer)
{
	std::string	InputStr;
	int			SelectNum = -1;

	do
	{
		PrintScreenClear(UIOffset::GamePrompt);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("구매할 아이템 타입을 선택해주세요.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("엔터를 누르면 창을 닫습니다.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
		SelectNum = atoi(InputStr.c_str());
	} while (SelectNum < 0 && SelectNum > kSelectPurchaseTypeSize && InputStr.size());
	return (SelectNum);
}

int Shop::SelectPurchaseItem_(Character* InPlayer, TShopItemList& InShopList)
{
	std::string	InputStr;
	int			SelectNum = -1;

	do
	{
		PrintScreenClear(UIOffset::GamePrompt);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("구매할 아이템을 선택해주세요.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("엔터를 누르면 창을 닫습니다.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
		printf("소지금 %d Gold", InPlayer->GetGold());
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
		SelectNum = atoi(InputStr.c_str());
	} while (SelectNum < 0 && SelectNum > InShopList.size() && InputStr.size());
	return (SelectNum);
	//return 0;
}
