#pragma once

#include "./Utils/MyInclude.h"
#include "./User/Character/Character.h"
#include "./Map/Town.h"
#include "./Manager/ItemDatabase.h"
#include "./Manager/EnemyDatabase.h"
#include "./Item/AItem.h"
#include "./Enemy/AEnemy.h"

extern const char* kGameStartLogo;
extern const char* kSeria;

// 여기서만 쓰는 STL.
// Town의 타입과 Town 클래스 포인터를 저장하는 역할을 한다.
typedef std::unordered_map<ETownType, Town*>	TTownMap;

class Character;
class ASkill;
class SkillBook;
class AEnemy;
class AItem;

class Engine
{
public:
	Engine(void);
	Engine(const Engine &other) = delete;
	Engine& operator=(const Engine &other) = delete;
	~Engine(void);

	// Getter
	Character*	GetUserCharacter(void) const;
	TTownMap	GetTowns(void) const;
	Town*		GetNowTown(void) const;

	// 메인에서 불러오는 시작 함수
	void	Run(void);

protected:
	// Setter
	// 지금 플레이어가 있는 마을을 바꾸는 함수
	void	SetNowTown_(Town* NowTown);

	// 게임 시작할 때 초기화하는 함수
	void			InitGameSetting_(void);
	// 사용자 초기 설정
	nlohmann::json	InitUserClass_(void);
	std::string		InitUserName_(void);
	// 진행할 것 고르기
	EEngineState	SelectGameMenu_(void) const;
	// 플레이어가 있는 마을의 던전 들어가기
	void			SelectDungeon_(void);
	// 마을 상점 들어가기
	void			SelectShop_(void);
	// 게임 종료
	bool			SelectGameEnd(void);

	// 게임 플레이 도중 출력하는 함수
	void	PrintStartGame_(void);
	void	PrintPlayerMiniStat_(void) const;
	//void

private:
	Character*		UserCharacter_;
	TTownMap		TownMap_;
	EEngineState	NowEngineState_ = EEngineState::None;
	Town*			NowTown_;

	static constexpr const char*	kUnlockCode = "Unlock";
};

