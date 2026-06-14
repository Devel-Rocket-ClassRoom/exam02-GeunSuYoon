#pragma once

#include "./MyInclude.h"
#include "./MyDefine.h"

constexpr const char*	kOutlineHorizontal = u8"─";
constexpr const char*	kOutlineVertical = u8"│";
constexpr const char*	kOutlineTopLeftCorner = u8"┌";
constexpr const char*	kOutlineTopRightCorner = u8"┐";
constexpr const char*	kOutlineBottomLeftCorner = u8"└";
constexpr const char*	kOutlineBottomRightCorner = u8"┘";

float	GetProbability(void);
int		RandomNumGenerator(int Min, int Max);
// 화면에 뭔가 그릴 때 쓸 함수들.
// 콘솔의 커서 위치를 조정한다.
void	MySetCursorPosition(int PosX, int PosY);
// 콘솔의 지금 커서 위치 정보를 얻는다.
COORD	GetCurrentCursorPosition(void);
// 출력할 때 테두리 그리는 함수
void	PrintTotalOutline(void);
void	PrintOutLine(SOffset Offset);
void	PrintScreenClear(SOffset Offset);
void	PrintEvent(const char* Ascii);
void	PrintAsciiRect(SOffset Offset, const char *Ascii);
void	ClearOneLine(TOffset InOffset, int InY);

float	CalcDamage(float InDamage, float InDefence);
float	GetRandomDamage(float Damage);

nlohmann::json	ReadJsonFile(const std::string& InPath);
nlohmann::json	ReadJsonFile(const std::filesystem::path& InPath);
void			MyErrLog(const std::string& Msg);
std::string		GetDateString(void);
EEnemyTypeClass	EnemyTypeClassMapper(const std::string& InTypeStr);

bool	IsKeyMap(const std::string& InStr);
bool	IsYes(const std::string& InStr);
