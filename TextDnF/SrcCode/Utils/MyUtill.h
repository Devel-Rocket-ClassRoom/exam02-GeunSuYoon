#pragma once

#include "./MyInclude.h"
#include "./MyDefine.h"

// 외곽선 그릴 때 쓰는 문자열들
constexpr const char*	kOutlineHorizontal = u8"─";
constexpr const char*	kOutlineVertical = u8"│";
constexpr const char*	kOutlineTopLeftCorner = u8"┌";
constexpr const char*	kOutlineTopRightCorner = u8"┐";
constexpr const char*	kOutlineBottomLeftCorner = u8"└";
constexpr const char*	kOutlineBottomRightCorner = u8"┘";

// 확률 얻는 함수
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
// 데미지 주고 받을 때 주는 공격 및 받는 데미지 계산
float	CalcDamage(float InDamage, float InDefence);
float	GetRandomDamage(float Damage);
// json 파일 읽을 때 쓰는 함수
nlohmann::json	ReadJsonFile(const std::string& InPath);
nlohmann::json	ReadJsonFile(const std::filesystem::path& InPath);
EEnemyTypeClass	EnemyTypeClassMapper(const std::string& InTypeStr);
// 에러 입력할 때 쓰는 함수
void			MyErrLog(const std::string& Msg);
std::string		GetDateString(void);
// 입력 문자열 확인 함수
bool	IsKeyMap(const std::string& InStr);
bool	IsYes(const std::string& InStr);
