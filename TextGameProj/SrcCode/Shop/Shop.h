#pragma once

#include "../Utils/MyInclude.h"
#include "./ShopList.h"
#include "../Manager/ItemDatabase.h"
#include "../Item/AItem.h"

static const float	kDungeonExtraCharge = 1.1f;
static const int	kShopListSize = 1.1f;
static const int	kSelectPurchaseSaleSize = 2;
static const int	kSelectPurchaseTypeSize = 2;
static const float	kDungeonSalePenalty = 0.8;

typedef std::vector<std::pair<const AItem*, int>> TShopItemList;

class AItem;

// 싱글톤화 및 인스턴스를 따로 만들지 않도록 설정
class Shop
{
public:
	// 상점 입장
	static void	EnterShop(Character* InPlayer, ETownType InTownType, EShopType InShopType);

private:
	// 플레이어 물품 판매
	static void	EnterSale_(Character* InPlayer, EShopType InShopType);
	// 상점 물품 구매
	static void	EnterPurchase_(Character* InPlayer, std::pair<TShopItemList, TShopItemList>& InShopIist);
	// 소모품 구매
	static void	EnterPurchaseConsum_(Character* InPlayer, TShopItemList& InShopList);
	// 장비 구매
	static void	EnterPurchaseEquip_(Character* InPlayer, TShopItemList& InShopList);
	// 각각 입력받는 함수
	static int	SelectPurchaseSale_(Character* InPlayer);
	static int	SelectPurchaseItemType_(Character* InPlayer);
	static int	SelectPurchaseItem_(Character* InPlayer, TShopItemList& InShopList);
	// 상점 내부 내용 출력용 함수
	static void	PrintCategory_(void);
	static void PrintPerchaseSail_(void);
	static void	PrintConsumItem_(TShopItemList& InShopList);
	static void	PrintEquipItem_(TShopItemList& InShopList);
	// 상점 내부 물품 생성 함수
	static std::pair<TShopItemList, TShopItemList>	GenShop_(ETownType InTownType, EShopType InShopType);

};
