#pragma once

#include "./MyDefine/MyKeyMap.h"
#include "./MyDefine/MyEnumDefine.h"
#include "./MyDefine/MyUIDefine.h"
#include "./MyDefine/MyTableDefine.h"
#include "./MyDefine/MyAsciiArt.h"
#include "./MyDefine/MyStrDefine.h"
//#include "./MyDefine/MyTypedef.h"

#define	DEBUGFLAG 0

const int	kInitIntVal = -1;
const int	kIntZeroVal = 0;
const float	kInitFloatVal = -1.0f;
const float	kFloatValZero = 0.0f;
const int	kPromptAThird = 42;
const int	kMaxLevel = 10;
// 데미지 이펙트
const float	kBleeding = 0.03f;
const float	kBurn = 0.10f;
const float	kShock = 0.10f;
const float	kPoison = 0.01f;

// 레벨업 경험치
const int	kUserExpr[] =
{
	10,	// 1->2렙에 필요한 경험치. 이후론 쭉 idx + 1->idx + 2로 동일하다.
	20, // 3
	30, // 4
	50, // 5
	70, // 6
	90, // 7
	110, // 8
	130, // 9
	160, // 10
};
