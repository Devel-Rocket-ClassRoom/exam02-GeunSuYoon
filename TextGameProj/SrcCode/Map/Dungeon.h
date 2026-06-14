#pragma once

#include "../Utils/MyDefine.h"
#include "../Utils/MyInclude.h"
#include "./Room.h"
#include "../User/Character/Character.h"
#include "../Manager/ItemDatabase.h"
#include "../Manager/EnemyDatabase.h"
#include "../Utils/MyDefine/MyTypedef.h"

class Room;

class Dungeon
{
public:
	Dungeon() = default;
	Dungeon(const Dungeon &other) = delete;
	Dungeon& operator=(const Dungeon &other) = delete;
	~Dungeon();
	Dungeon(EDungeonType DungenType, ETownType InTownType);

	// Getter
	EDungeonType				GetDungeonType(void) const;
	const std::string&			GetName(void) const;
	int							GetLevel(void) const;
	int							GetHeight(void) const;
	int							GetWidth(void) const;
	bool						GetIsPlayer(void) const;
	bool						GetIsClear(void) const { return (this->bIsClear_); }
	bool						GetIsOpen(void) const { return (this->bIsOpen_); }
	const std::vector<Room*>&	GetDungeonRooms(void) const;
	Room*						GetDungeonRoom(const int RoomId) const;
	Room*						GetDungeonRoom(const int InPosX, const int InPosY) const;
	ETownType					GetTownType(void) const { return (this->TownType_); }

	// 플레이어 위치 찾는  함수. 미니맵 그릴 때 사용된다.
	const Room*	FindPlayer(void) const;
	// 이전 던전을 클리어하면 다음 던전을 열어준다
	//void	SetIsOpen(bool InIsOpen);

	// 던전 입장 함수
	void	EnterDungeon(Character* InPlayer);
	// 맵 생성 함수
	void	GenerateMap(nlohmann::json MapData);
	// 맵 삭제 함수
	void	ClearMap(void);
	// 던전 외형 그리는 함수
	//void	PrintDungeon(void) const;
	// 미니맵 그리는 함수
	void	PrintMiniMap(int PosX, int PosY) const;
	void	PrintMiniMap(const Room* InRoom) const;
	// 미니맵 그리는 함수에서 불러올 방 그리는 함수. 방 상태 따라서 출력이 다르다.
	void	PrintMiniMapRoom(int PosX, int PosY) const;
	// 던전 이름 출력
	void	PrintDungeonInfo(void) const;

	void	OpenDungeon(void) { this->bIsOpen_ = true; }
	// 던전의 적 생성 확률과 보스몹
	std::vector<AEnemy*>	GetDungeonEnemy(void) const { return (this->EnemyDB_->GenEnemyList(this->EnemyWeightVec_, this->Level_)); }
	AEnemy*					GetDungeonBoss(void) const { return (this->BossEnemy_->Clone()); }

protected:
	// Setter
	void	SetDungenType(EDungeonType InDungenType);
	void	SetName(const std::string& Name);
	void	SetLevel(int Level);
	void	SetHeight(int Height);
	void	SetWidth(int Width);
	void	SetIsPlayer(bool InIsPlayer);
	void	AddDungeonRooms(Room DungeonRoom);	// 던전 방 추가하기. DungeonType, MapPath 인자로 받을 때만 불러옴
	void	SetRoomDoor(int RoomId);			// 던전 룸끼리 문 만들기. AddDungeonRooms에서만 불러옴

	//void	EnemyGenerator_(void);
	Room*	FindStart_(void);
private:
	EDungeonType		DungenType_ = EDungeonType::Init;
	std::string			Name_ = kDungeonName[static_cast<int>(EDungeonType::Init)];
	int					Level_ = kInitIntVal;
	int					Height_ = kInitIntVal;
	int					Width_ = kInitIntVal;
	bool				bIsPlayer_ = false;
	bool				bIsClear_ = false;
	bool				bIsOpen_ = false;
	std::vector<Room*>	DungeonRooms_;
	const EnemyDatabase*EnemyDB_;
	TEnemyWeightVec 	EnemyWeightVec_;
	AEnemy*				BossEnemy_;
	ETownType			TownType_ = ETownType::Init;

	// 던전 멤버 함수 안에서만 불리는 함수
	EDungeonEvent	GetEventProb_(void) const;

	// json으로 파일을 읽을 때 사용할 문자열
	static constexpr const char*	DungeonFileName_ = "/dungeon.json";
	static constexpr const char*	JsonName_ = "mapName";
	static constexpr const char*	JsonLevel_ = "mapLevel";
	static constexpr const char*	JsonHeight_ = "height";
	static constexpr const char*	JsonWidth_ = "width";
	static constexpr const char*	JsonRoom_ = "rooms";
	static constexpr const char*	JsonEnemy_ = "enemy";
	static constexpr const char*	JsonEnemyName_ = "enemyName";
	static constexpr const char*	JsonWeight_ = "weight";
	static constexpr const char*	JsonBoss_ = "boss";
	// 미니맵 만들 때 사용할 인자들. 중앙을 기준으로 그릴거라 홀수로 설정할 예정.
	static constexpr int			MiniMapWidth_ = 3;
	static constexpr int			MiniMapHeight_ = 3;
	static constexpr const char*	MiniMapSymbol_ = "0EHSTTSB";
	static constexpr char			MiniMapPlayer_ = 'P';
	static constexpr char			MiniMapNone_ = 'X';
	static constexpr char			MiniMapClear_ = 'C';
	// 방 이벤트 확률값
	static constexpr int	EnemyEncounterProb_ = 65;
	static constexpr int	HealProb_ = EnemyEncounterProb_ + 15;
	static constexpr int	ShopProb_ = HealProb_ + 10;
	static constexpr int	TrapProb_ = ShopProb_ + 5;
	static constexpr int	TreasureProb_ = TrapProb_ + 5;
};
