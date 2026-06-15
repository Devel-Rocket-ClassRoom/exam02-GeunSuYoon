#pragma

#include "../Utils/MyInclude.h"
#include "./Dungeon.h"
#include "../Shop/Shop.h"
#include "../Manager/ItemDataBase.h"
#include "../Manager/EnemyDatabase.h"
#include "../User/Character/Character.h"

// 여기서만 쓰는 STL.
// Dungeon의 타입과 Dungeon 클래스 포인터를 저장하는 역할을 한다.
typedef std::unordered_map<EDungeonType, Dungeon*>	TDungeonMap;

class Town
{
public:
	Town() = default;
	~Town();
	Town(const Town &other) = delete;
	Town& operator=(const Town &other) = delete;
	Town(ETownType TownType);

	// Getter
	ETownType			GetTownType(void) const;
	const std::string&	GetTownName(void) const;
	TDungeonMap			GetDungeonMap(void) const;
	bool				GetIsDungeonActive(void) const;
	bool				GetIsTownOpen(void) const;

	// 마을 던전 목록 출력
	void	PrintDungeonList(void) const;
	// 던전 입장
	void	IntotheDungeon(Character* InPlayer, EDungeonType InDungeonType);
	// 마을 이름 출력
	void	PrintTownInfo(void) const;
	// 던전 전부 클리어했는지 확인하는 함수
	bool	IsAllClear(void) const;

	void	Unlock(void);
protected:
	// Setter
	void	SetTownType_(ETownType TownType);
	void	SetTownName_(const std::string &TownName);
	void	SetIsDungeonActive_(bool IsDungeonActive);
	void	SetIsTownOpen_(bool IsTownOpen);

private:
	ETownType	TownType_			= ETownType::Init;	// 어떤 마을인가
	std::string	TownName_;								// 마을 이름
	TDungeonMap	DungeonMap_;							// 어떤 던전이 있는가
	bool		IsDungeonActive_	= false;			// 던전이 활성화 중인가 (플레이어가 던전에 들어갔는가)
	bool		IsTownOpen_			= false;			// 마을이 활성화됐나
	//Shop*		Shop_;									// 상점
};
