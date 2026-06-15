#pragma once

#include "../Utils/MyInclude.h"
#include "../Utils/MyDefine.h"
#include "../Enemy/AEnemy.h"
#include "../User/Character/Character.h"
#include "./Dungeon.h"
#include "../Manager/BattleManager.h"
#include "../Shop/Shop.h"

// 함정 방에서 사용할 확률
static const float	kNormTrap_ = 0.60f;
static const float	kBleedingTrap_ = 0.10f;
static const float	kBurnTrap_ = 0.10f;
static const float	kShockTrap_ = 0.10f;
static const float	kPoisonTrap_ = 0.10f;

class Dungeon;
class AEnemy;

class Room
{
public:
	Room(void);
	Room(const Room& other);
	Room&	operator=(const Room &other);
	~Room(void);
	Room(nlohmann::json RoomData, const Dungeon* InDungeonPTR);

	// Setter
	void	SetRoom(nlohmann::json RoomData, EDungeonEvent DungenEvent);
	void	SetId(int Id);
	void	SetX(int X);
	void	SetY(int Y);
	void	SetDungenEvent(EDungeonEvent DungenEvent);
	void	AddNeighbor(int NeighborId);
	void	AddDoor(ECommonDirection Door);
	void	AddEnemy(AEnemy* InEnemy);
	void	SetIsClear(bool bIsClear);
	void	SetIsPlayer(bool bIsPlayer);

	// Getter
	int										GetId(void) const;
	int										GetX(void) const;
	int										GetY(void) const;
	EDungeonEvent							GetDungenEvent(void) const;
	const std::vector<int>&					GetNeighbor(void) const;
	const std::vector<ECommonDirection>&	GetDoor(void) const;
	const std::vector<AEnemy*>&				GetEnemy(void) const;
	bool									GetIsClear(void) const;
	bool									GetIsPlayer(void) const;
	int										GetNeighborId(ECommonDirection InDirection) const;

	// 플레이어가 방에 입장. 이벤트에 따라 EventEVENTNAME_ 함수로 연결된다.
	void	PlayerEnterRoom(Character* InPlayer);
	// 문 위치 출력
	void	PrintDoor(void) const;
	bool	IsCanMove(ECommonDirection InDirection) const;

	Room*	clone(void) const;

protected:
	// 각종 이벤트 함수
	void	EventEnemyCounter_(Character* InPlayer);
	void	EventShop_(Character* InPlayer);
	void	EventHeal_(Character* InPlayer);
	void	EventTrap_(Character* InPlayer);
	void	EventTreasure_(Character* InPlayer);
	void	EventBoss_(Character* InPlayer);

private:
	//Dun
	int								Id_ = kInitIntVal;						// 방 id
	int								X_ = kInitIntVal;						// 방 x좌표
	int								Y_ = kInitIntVal;						// 방 y좌표
	EDungeonEvent					DungenEvent_ = EDungeonEvent::Normal;	// 방 이벤트(무슨 방인가)
	std::vector<int>				Neighbor_;								// 문 열린 방 좌표
	std::vector<ECommonDirection>	Door_;									// 문 열린 방향
	std::vector<AEnemy*>			RoomEnemy_;								// 방 내부 적
	bool							bIsClear_ = false;						// 방을 클리어 했는지 여부
	bool							bIsPlayer_ = false;						// 플레이어 지금 있는지 여부
	const Dungeon*					DungeonPTR_ = nullptr;

	static const int	HealEncounterHP_ = 40;
	static const int	HealEncounterMP_ = 40;
	static const int	HealEncounterHPMP_ = 20;

	// json 파일에서 값을 불러올 때 사용할 string
	static constexpr const char*	JsonId_ = "id";
	static constexpr const char*	JsonNeighbor_ = "neighbors";
	static constexpr const char*	JsonType_ = "type";
	static constexpr const char*	JsonX_ = "x";
	static constexpr const char*	JsonY_ = "y";
};
