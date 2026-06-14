#pragma once

#include "../Utils/MyDefine.h"
#include "../Utils/MyInclude.h"
#include "../User/Character/Character.h"
#include "../Enemy/AEnemy.h"
#include "../Map/Dungeon.h"

//class Character;
//class AEnemy;

class Dungeon;

enum class EPlayerAction
{
	Attack,
	Skill,
	Inventory
};

struct FPlayerTurnResult
{
	EPlayerAction			Action;
	std::vector<AEnemy*>	Targets;
	const ASkill* Skill = nullptr;
};

enum class ECombatActorType
{
	Player,
	Enemy,
	Boss
};

static struct FCombatActor
{
	int	NextActionTime = -1;
	int	Speed = -1;

	ECombatActorType	Type;
	void* Owner;

	FCombatActor(void* InAddr, ECombatActorType InType, int InSpeed)
		: Owner(InAddr),
		Type(InType),
		Speed(InSpeed),
		NextActionTime(InSpeed)
	{ }
	FCombatActor(void* InAddr, ECombatActorType InType, int InSpeed, int InActionTime)
		: Owner(InAddr),
		Type(InType),
		Speed(InSpeed),
		NextActionTime(InActionTime)
	{ }
};

static struct FTurnCompare
{
	bool operator()(
		const FCombatActor& Left,
		const FCombatActor& Right) const
	{
		return (Left.NextActionTime > Right.NextActionTime);
	}
};

class BattleManager
{
public:
	//static void	StartBattle(Character* InPlayer, std::vector<AEnemy*>& InEnemyVec);
	static void	StartBattle(const Dungeon* InDungeon, Character* InPlayer, std::vector<AEnemy*>& InEnemyVec, AEnemy* InBoss);

private:
	static FPlayerTurnResult	PlayerTurn_(const Dungeon* InDungeon, Character* InPlayer, std::vector<AEnemy*>& InEnemyVec);
	static void	PlayerAttackEnemy_(Character* InPlayer, AEnemy* InEnemy);
	static void	EenemyTurn_(Character* InPlayer, AEnemy* InEnemy);
	static void	PrintEnemyVec_(const std::vector<AEnemy*>& EnemyVec);
	static void	TakeResult(Character* InPlayer, AEnemy* InEnemy);
	static void PosionChecker(Character* InPlayer, std::vector<AEnemy*>& InEnemyVec);
	static int	SelectEnemy_(const std::vector<AEnemy*>& InEnemyVec);
	static void	TurnStart_(Character* InPlayer, std::vector<AEnemy*>& InEnemyVec);
	static void PlayerUseSkill_(Character* InPlayer, const ASkill* InSkill, std::vector<AEnemy*>& InTargets);

	//static void	
	//static void	PrintBattleLog_(Character* InPlayer, AEnemy* InEnemy, ECombatActorType InActorType);
};
