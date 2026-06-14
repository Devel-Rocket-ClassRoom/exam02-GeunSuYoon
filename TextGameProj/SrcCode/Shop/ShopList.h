#pragma once

#include "../Utils/MyDefine.h"
#include "../Utils/MyInclude.h"

const char* const	kElvenguardShopList[] =
{
	"낡은 천 방어구",
	"낡은 가죽 방어구",
	"낡은 경갑 방어구",
	"낡은 중갑 방어구",
	"낡은 판금 방어구",
	"녹슨 소검",
	"녹슨 대검",
	"하급 체력 회복약",
	"중급 체력 회복약",
	"상급 체력 회복약",
	"하급 마나 회복약",
	"중급 마나 회복약",
	"상급 마나 회복약",
	"지혈제",
	"화상 치료제",
	"감전 치료제",
	"해독제",
};

// Use pointer to array for the map value type
using ShopListType = const char* const*;

const std::unordered_map<ETownType, ShopListType> kShopListMapper =
{
	{ETownType::Elvenguard, kElvenguardShopList}
};