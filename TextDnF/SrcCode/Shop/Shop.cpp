#include "Shop.h"

// 상점 진입 함수
void	Shop::EnterShop(Character* InPlayer, ETownType InTownType, EShopType InShopType)
{
	// 마을 및 상점 타입에 맞는 판매 목록 생성
	std::pair<TShopItemList, TShopItemList>	ShopList = Shop::GenShop_(InTownType, InShopType);
	int	SelectNum = -1;

	// 사용자가 종료할 때까지 반복
	do
	{
		Shop::PrintPerchaseSail_();
		SelectNum = Shop::SelectPurchaseSale_(InPlayer);

		// 구매 선택
		if (SelectNum == 1)
		{
			Shop::EnterPurchase_(InPlayer, ShopList);
		}
		// 판매 선택
		else if (SelectNum == 2)
		{
			Shop::EnterSale_(InPlayer, InShopType);
		}
	} while (SelectNum);
}

// 판매 메뉴 진입
void	Shop::EnterSale_(Character* InPlayer, EShopType InShopType)
{
	PrintScreenClear(UIOffset::EventVisual);
	InPlayer->SaleInventory(InShopType);
}

// 구매 메뉴 진입
void Shop::EnterPurchase_(Character* InPlayer, std::pair<TShopItemList, TShopItemList>& InShopIist)
{
	int	SelectNum = -1;

	do
	{
		Shop::PrintCategory_();
		SelectNum = Shop::SelectPurchaseItemType_(InPlayer);

		// 소모품 구매
		if (SelectNum == 1)
		{
			Shop::EnterPurchaseConsum_(InPlayer, InShopIist.first);
		}
		// 장비 구매
		else if (SelectNum == 2)
		{
			Shop::EnterPurchaseEquip_(InPlayer, InShopIist.second);
		}
	} while (SelectNum);
}

// 소모품 구매 처리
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
				// 소지금 부족
				if (InPlayer->GetGold() < TargetItem.second)
				{
					PrintScreenClear(UIOffset::GamePrompt);
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
					printf("소지금이 부족합니다.");
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
					std::getline(std::cin, InputStr);
					continue ;
				}
				// 인벤토리 공간 부족
				else if (!InPlayer->AddItem(TargetItem.first))
				{
					PrintScreenClear(UIOffset::GamePrompt);
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
					printf("인벤토리 칸이 부족합니다.");
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
					std::getline(std::cin, InputStr);
					continue;
				}

				// 구매 완료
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

// 장비 구매 처리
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
				// 소지금 부족
				if (InPlayer->GetGold() < TargetItem.second)
				{
					PrintScreenClear(UIOffset::GamePrompt);
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
					printf("소지금이 부족합니다.");
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
					std::getline(std::cin, InputStr);
					continue;
				}
				// 인벤토리 공간 부족
				else if (!InPlayer->AddItem(TargetItem.first))
				{
					PrintScreenClear(UIOffset::GamePrompt);
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
					printf("인벤토리 칸이 부족합니다.");
					MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
					std::getline(std::cin, InputStr);
					continue;
				}

				// 구매 완료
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

// 구매 카테고리 출력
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

// 구매/판매 선택 화면 출력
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

// 소모품 목록 출력
void Shop::PrintConsumItem_(TShopItemList& InShopList)
{
	PrintScreenClear(UIOffset::EventVisual);

	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y);
	printf("[소모품]");

	for (size_t ListCount = 0; ListCount < InShopList.size(); ListCount++)
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + static_cast<int>(ListCount) + 1);
		printf("%zu. %s: %d Gold",
			ListCount + 1,
			InShopList[ListCount].first->GetItemName().c_str(),
			InShopList[ListCount].second);
	}
}

// 장비 목록 출력
void Shop::PrintEquipItem_(TShopItemList& InShopList)
{
	PrintScreenClear(UIOffset::EventVisual);

	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y);
	printf("[장비]");

	for (size_t ListCount = 0; ListCount < InShopList.size(); ListCount++)
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + static_cast<int>(ListCount) + 1);
		printf("%zu. %s: %d Gold",
			ListCount + 1,
			InShopList[ListCount].first->GetItemName().c_str(),
			InShopList[ListCount].second);
	}
}

// 마을 및 상점 타입에 맞는 판매 목록 생성
std::pair<TShopItemList, TShopItemList> Shop::GenShop_(ETownType InTownType, EShopType InShopType)
{
	// 해당 마을의 상점 판매 목록 조회
	ShopListType	ShopList = kShopListMapper.at(InTownType);
	size_t			ShopListCount = 0;

	// 소모품 목록
	TShopItemList	ItemConsumList;

	// 장비 목록
	TShopItemList	ItemEquipList;

	// nullptr이 나올 때까지 순회
	while (ShopList[ShopListCount])
	{
		// 아이템 원본 데이터 조회
		const AItem* TargetItem = ItemDatabase::GetInstance().GetItem(ShopList[ShopListCount]);

		if (TargetItem == nullptr)
		{
			MyErrLog("Error: Shop::Shop 알 수 없는 아이템 이름이 들어왔습니다[" + std::string(ShopList[ShopListCount]) + "]");
		}
		// 소모품인 경우
		else if (TargetItem->GetItemType() == EItemType::Consum)
		{
			// 던전 상점은 추가 요금 적용
			if (InShopType == EShopType::Dungeon)
			{
				ItemConsumList.push_back(std::make_pair(
					TargetItem,
					static_cast<int>(
						static_cast<float>(TargetItem->GetItemPurchasePrice()) * kDungeonExtraCharge)));
			}
			else
			{
				ItemConsumList.push_back(
					std::make_pair(TargetItem, TargetItem->GetItemPurchasePrice()));
			}
		}
		// 장비인 경우
		else if (TargetItem->GetItemType() == EItemType::Equip)
		{
			// 던전 상점은 추가 요금 적용
			if (InShopType == EShopType::Dungeon)
			{
				ItemEquipList.push_back(std::make_pair(
					TargetItem,
					static_cast<int>(
						static_cast<float>(TargetItem->GetItemPurchasePrice()) * kDungeonExtraCharge)));
			}
			else
			{
				ItemEquipList.push_back(
					std::make_pair(TargetItem, TargetItem->GetItemPurchasePrice()));
			}
		}
		else
		{
			MyErrLog("Error: Shop::Shop 잘못된 타입의 아이템이 들어왔습니다[" + TargetItem->GetItemName() + "]\n");
		}

		ShopListCount++;
	}

	// 소모품 목록과 장비 목록 반환
	return (std::make_pair(ItemConsumList, ItemEquipList));
}

// 구매/판매 선택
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

		// 입력값을 숫자로 변환
		SelectPS = atoi(InputStr.c_str());

	} while ((SelectPS < 0 || SelectPS > kSelectPurchaseSaleSize) && InputStr.size());

	return (SelectPS);
}

// 구매할 아이템 종류 선택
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

		// 입력값을 숫자로 변환
		SelectNum = atoi(InputStr.c_str());

	} while ((SelectNum < 0 || SelectNum > kSelectPurchaseTypeSize) && InputStr.size());

	return (SelectNum);
}

// 구매할 아이템 선택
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

		// 현재 소지금 출력
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
		printf("소지금 %d Gold", InPlayer->GetGold());

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);

		std::getline(std::cin, InputStr);

		// 입력값을 숫자로 변환
		SelectNum = atoi(InputStr.c_str());

	} while ((SelectNum < 0 || SelectNum > InShopList.size()) && InputStr.size());

	return (SelectNum);
}