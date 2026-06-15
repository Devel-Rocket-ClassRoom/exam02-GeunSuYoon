#include "./BattleManager.h"
#include "../User/Skill/ASkill.h"
#include "../User/Skill/SkillDamage.h"
#include "../User/Skill/SkillBuff.h"

// 적과 배틀하는 함수
void BattleManager::StartBattle(const Dungeon* InDungeon, Character* InPlayer, std::vector<AEnemy*>& InEnemyVec, AEnemy* InBoss)
{
	std::priority_queue<FCombatActor, std::vector<FCombatActor>, FTurnCompare>	TurnQueue;
	// 턴 관련 큐.
	// 각 인스턴스의 스피드 값을 이용해 스피드 누적 값으로 공격 차례를 정한다.
	// 스피드 누적 값이 작은 쪽이 공격 후 스피드 누적 값에 스피드값을 더한다.
	// 이런 로직에 의해 연속으로 두 번 공격하는 경우가 생길 수 있다!
    TurnQueue.push(FCombatActor(static_cast<void*>(InPlayer), ECombatActorType::Player, InPlayer->GetSpeed()));
    for (auto Iter = InEnemyVec.begin(); Iter != InEnemyVec.end(); Iter++)
	{
		TurnQueue.push(FCombatActor(static_cast<void*>(*Iter), ECombatActorType::Enemy, (*Iter)->GetEnemySpeed()));
	}
    if (InBoss != nullptr)
	{
        TurnQueue.push(FCombatActor(static_cast<void*>(InBoss), ECombatActorType::Boss, (InBoss)->GetEnemySpeed(), InPlayer->GetSpeed() + 1));
        InEnemyVec.push_back(InBoss);
	}
	PrintScreenClear(UIOffset::GamePrompt);

    size_t		EnemyAliveCount = InEnemyVec.size();
	std::string	InputStr;

	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	printf("적과 조우했다!");
    BattleManager::PrintEnemyVec_(InEnemyVec);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	std::getline(std::cin, InputStr);
	PrintScreenClear(UIOffset::GamePrompt);
	// 모든 적이 살아있는 동안
    while (EnemyAliveCount && InPlayer->GetHeathPoint())
	{
		FCombatActor	Current = TurnQueue.top();

		TurnQueue.pop();
		BattleManager::TurnStart_(InPlayer, InEnemyVec);
		if (Current.Type == ECombatActorType::Player)
		{
			// Player턴
			FPlayerTurnResult TurnResult = BattleManager::PlayerTurn_(InDungeon, InPlayer, InEnemyVec);
			// 인벤토리가 아니라면 무언가 추가 액션을 취해야만 한다.
			if (TurnResult.Action != EPlayerAction::Inventory)
			{
				if (TurnResult.Action == EPlayerAction::Attack)
					BattleManager::PlayerAttackEnemy_(InPlayer, TurnResult.Targets[0]);
				else
					BattleManager::PlayerUseSkill_(InPlayer, TurnResult.Skill, TurnResult.Targets);
				// 공격한 적이 사망했을 때
				//MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
				//std::getline(std::cin, InputStr);
				for (auto Iter = TurnResult.Targets.begin(); Iter != TurnResult.Targets.end(); Iter++)
				{
					if ((*Iter)->GetEnemyHeathPoint() == 0.0f)
					{
						MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
						std::getline(std::cin, InputStr);
						BattleManager::TakeResult(InPlayer, (*Iter));
						EnemyAliveCount--;
						InPlayer->PrintStatMini();
					}
				}
			}
			Current.Speed = InPlayer->GetSpeed();
			Current.NextActionTime += Current.Speed;
			TurnQueue.push(Current);
		}
		else
		{
			// Enemy턴
			if (static_cast<AEnemy*>(Current.Owner)->GetEnemyHeathPoint() != 0)
			{
                BattleManager::EenemyTurn_(InPlayer, static_cast<AEnemy*>(Current.Owner));
				Current.NextActionTime += Current.Speed;
				TurnQueue.push(Current);
			}
			else
				continue;
		}
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		printf("엔터를 눌러 턴을 넘겨주세요.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
	}
	PrintScreenClear(UIOffset::GameScreen);
}

// 인벤토리를 열어 조작을 하거나 공격할 적을 선택하는 함수
FPlayerTurnResult BattleManager::PlayerTurn_(const Dungeon* InDungeon, Character* InPlayer, std::vector<AEnemy*>& InEnemyVec)
{
	std::string	InputStr;

	// Player Battle UI
	std::vector<AEnemy*>	SelectedEnemy;

	while (true)
	{
		PrintScreenClear(UIOffset::GamePrompt);
		BattleManager::PrintEnemyVec_(InEnemyVec);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("[A]: 일반 공격. [K]: 스킬 사용. [I]: 인벤토리 확인.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
		ClearOneLine(UIOffset::GamePrompt, 0);
		ClearOneLine(UIOffset::GamePrompt, 1);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		// 인벤토리 조작
		if (InputStr.size() == 1 && strchr(kKeyMapInventory, InputStr[0]))
		{
			printf("인벤토리를 확인합니다.");
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
			InPlayer->UseInventory();
			InDungeon->PrintMiniMap(InDungeon->FindPlayer());
			return { EPlayerAction::Inventory, SelectedEnemy, nullptr };
			break ;
		}
		else if (InputStr.size() == 1 && strchr(kKeyMapSkill, InputStr[0]))
		{
			printf("스킬을 사용합니다.");
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
			ClearOneLine(UIOffset::GamePrompt, 0);
			const ASkill*	TargetSkill = InPlayer->SelectSkill();

			if (TargetSkill != nullptr)
			{
				if (TargetSkill->GetType() == EUserSkillType::Damage)
				{
					if (static_cast<const SkillDamage*>(TargetSkill)->GetTargetType() == EUserSkillTargetType::Single)
					{
						int Target = BattleManager::SelectEnemy_(InEnemyVec);

						SelectedEnemy.push_back(InEnemyVec[Target - 1]);
						return {EPlayerAction::Skill, SelectedEnemy, TargetSkill};
					}
					else
					{
						for (size_t i = 0; i < InEnemyVec.size(); i++)
						{
							if (InEnemyVec[i]->GetEnemyHeathPoint())
							{
								SelectedEnemy.push_back(InEnemyVec[i]);
							}
						}
						return {EPlayerAction::Skill, SelectedEnemy, TargetSkill};
					}
				}
				else
				{
					return { EPlayerAction::Skill, SelectedEnemy, TargetSkill };
				}
			}
			else
			{
				PrintScreenClear(UIOffset::GamePrompt);
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
				printf("스킬 사용을 취소합니다.");
			}
			PrintScreenClear(UIOffset::GameScreen);
		}
		else if (InputStr.size() == 1 && strchr("Aa", InputStr[0]))
		{
			int	Target = BattleManager::SelectEnemy_(InEnemyVec);

			if (InEnemyVec[Target - 1]->GetEnemyHeathPoint())
			{
				SelectedEnemy.push_back(InEnemyVec[Target - 1]);
				return { EPlayerAction::Attack, SelectedEnemy, nullptr };
			}
		}
		Sleep(500);
	}
}

// 선택한 적을 공격하는 함수.
// TODO: 스킬 공격
void BattleManager::PlayerAttackEnemy_(Character* InPlayer, AEnemy* InEnemy)
{
	float	EnemyPrevHP = InEnemy->GetEnemyHeathPoint();
	int		Count = 3;

	PrintScreenClear(UIOffset::GamePrompt);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	InPlayer->Attack(*InEnemy, InPlayer->GetNowElement());
	printf("플레이어의 공격!");
	Sleep(500);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
	if (EnemyPrevHP != InEnemy->GetEnemyHeathPoint())
	{
		if ((InPlayer->GetDamageEffectState() & ECommonDamageEffect::Burn) != ECommonDamageEffect::None)
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
			printf("화상상태 입니다. 데미지가 %.1f%%만큼 만큼 덜 들어갑니다.", kBurn * 100.0f);
		}
		if ((InEnemy->GetDamageEffectState() & ECommonDamageEffect::Shock) != ECommonDamageEffect::None)
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
			printf("적이 감전상태 입니다. 데미지가 %.1f%%만큼 만큼 더 들어갑니다.", kShock * 100.0f);
		}
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
		printf("%s에게 %.1f 데미지를 입혔습니다.", InEnemy->GetEnemyName().c_str(), EnemyPrevHP - InEnemy->GetEnemyHeathPoint());
	}
	else
	{
		printf("%s이/가 공격을 회피했습니다...", InEnemy->GetEnemyName().c_str());
	}
	if ((InPlayer->GetDamageEffectState() & ECommonDamageEffect::Bleeding) != ECommonDamageEffect::None)
	{
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
		printf("출혈상태 입니다. 체력을 %.1f만큼 잃습니다.", InPlayer->GetMaxHeathPoint() * kBleeding);
		InPlayer->LossHP(InPlayer->GetMaxHeathPoint() * kBleeding);
	}
}

// 적이 공격하는 함수
void BattleManager::EenemyTurn_(Character* InPlayer, AEnemy* InEnemy)
{
	float		PlayerPrevHP = InPlayer->GetHeathPoint();
	std::string	InputStr;
	int			Count = 3;
	float		DamageEffectProb = GetProbability();

	PrintScreenClear(UIOffset::GamePrompt);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	InEnemy->Attack(*InPlayer, InEnemy->GetNowElement());
	printf("%s의 공격!", InEnemy->GetEnemyName().c_str());
	Sleep(500);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
	if (PlayerPrevHP != InPlayer->GetHeathPoint())
	{
		if ((InEnemy->GetDamageEffectState() & ECommonDamageEffect::Burn) != ECommonDamageEffect::None)
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
			printf("적이 화상상태 입니다. 데미지가 %.1f%%만큼 만큼 덜 들어옵니다.", kBurn * 100.0f);
		}
		if ((InPlayer->GetDamageEffectState() & ECommonDamageEffect::Shock) != ECommonDamageEffect::None)
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
			printf("감전상태 입니다. 데미지가 %.1f%%만큼 만큼 더 들어옵니다.", kShock * 100.0f);
		}
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
		printf("%s에게 %.1f 데미지를 입었습니다.", InEnemy->GetEnemyName().c_str(), PlayerPrevHP - InPlayer->GetHeathPoint());
	}
	else
		printf("%s의 공격을 회피했습니다!", InEnemy->GetEnemyName().c_str());
	if ((InEnemy->GetDamageEffectState() & ECommonDamageEffect::Bleeding) != ECommonDamageEffect::None)
	{
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
		printf("적이 출혈상태 입니다. 적이 체력을 %.1f만큼 잃습니다.", InEnemy->GetEnemyMaxHeathPoint() * kBleeding);
		InEnemy->LossHP(InEnemy->GetEnemyMaxHeathPoint() * kBleeding);
	}
	if (InEnemy->GetDamageEffect() != ECommonDamageEffect::None && DamageEffectProb < InEnemy->GetDamageEffectRate())
	{
		if ((InPlayer->GetDamageEffectState() & InEnemy->GetDamageEffect()) == ECommonDamageEffect::None)
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
			printf("%s상태에 걸렸습니다.", kDamageEffectNameKr[static_cast<int>(InEnemy->GetDamageEffect())]);
			InPlayer->AddDamageEffectState(InEnemy->GetDamageEffect());
		}
	}
	InPlayer->PrintStatMini();
}

// 적을 출력하는 함수
void	BattleManager::PrintEnemyVec_(const std::vector<AEnemy*>& EnemyVec)
{
	PrintScreenClear(UIOffset::EventVisual);
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 1);
	printf("[적 목록]");
	for (size_t EnemyCount = 0; EnemyCount < EnemyVec.size(); EnemyCount++)
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 3 + static_cast<int>(EnemyCount));
		printf("%zu. %s[%.1f]",
			EnemyCount + 1,
			EnemyVec[EnemyCount]->GetEnemyName().c_str(),
			EnemyVec[EnemyCount]->GetEnemyHeathPoint());
	}
}

// 공격한 적이 죽었을 때 플레이어가 얻은 것을 출력하는 함수.
void	BattleManager::TakeResult(Character* InPlayer, AEnemy* InEnemy)
{
	std::vector<const AItem*>	EnemyDropItemList = InEnemy->GenerateItem();

	PrintScreenClear(UIOffset::GamePrompt);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	printf("%s을/를 쓰러뜨렸습니다!", InEnemy->GetEnemyName().c_str());
	InPlayer->TakeExpr(InEnemy->GetExp());
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
	printf("경험치를 %d 획득했습니다.", InEnemy->GetExp());
	InPlayer->TakeGold(InEnemy->GetGold());
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 4);
	printf("골드를 %d 획득했습니다.", InEnemy->GetGold());
	// 장비창이 다 차면 더 이상 얻을 수 없다.
	for (size_t ItemCount = 0; ItemCount < EnemyDropItemList.size(); ItemCount++)
	{
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 5 + static_cast<int>(ItemCount));
		printf("%s을/를 찾았습니다.", EnemyDropItemList[ItemCount]->GetItemName().c_str());
		if (InPlayer->AddItem(EnemyDropItemList[ItemCount]))
			printf(" 인벤토리에 공간이 충분해 챙길 수 있습니다.");
		else
			printf(" 인벤토리에 공간이 없어 챙길 수 없습니다.");
	}
}

void BattleManager::PosionChecker(Character* InPlayer, std::vector<AEnemy*>& InEnemyVec)
{
	int	Count = 0;
	bool	IsStop = false;

	PrintScreenClear(UIOffset::GamePrompt);
	if ((InPlayer->GetDamageEffectState() & ECommonDamageEffect::Poison) != ECommonDamageEffect::None)
	{
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
		printf("플레이어가 중독상태 입니다. 데미지를 %.1f만큼 받습니다.", InPlayer->GetMaxHeathPoint() * kPoison);
		InPlayer->LossHP(InPlayer->GetMaxHeathPoint() * kPoison);
		IsStop = true;
	}
	for (auto Iter = InEnemyVec.begin(); Iter != InEnemyVec.end(); Iter++)
	{
		if ((*Iter)->GetEnemyHeathPoint() && ((*Iter)->GetDamageEffect() & ECommonDamageEffect::Poison) != ECommonDamageEffect::None)
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
			printf("%s이/가 출혈상태 입니다. 체력을 %.1f만큼 잃습니다.", (*Iter)->GetEnemyName().c_str(), (*Iter)->GetEnemyMaxHeathPoint() * kPoison);
			(*Iter)->LossHP((*Iter)->GetEnemyMaxHeathPoint() * kPoison);
			IsStop = true;
		}
	}
	if (IsStop)
	{
		std::string	InputStr;

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
	}
}

int BattleManager::SelectEnemy_(const std::vector<AEnemy*>& InEnemyVec)
{
	std::string InputStr;

	while (true)
	{
		PrintEnemyVec_(InEnemyVec);
		PrintScreenClear(UIOffset::GamePrompt);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("공격할 적 번호 입력");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
		int Target = atoi(InputStr.c_str());

		ClearOneLine(UIOffset::GamePrompt, 0);
		if (Target > 0 && Target <= static_cast<int>(InEnemyVec.size()) &&
			InEnemyVec[Target - 1]->GetEnemyHeathPoint())
		{
			return (Target);
		}
		else if (Target > 0 && Target <= static_cast<int>(InEnemyVec.size()))
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
			printf("잘못 입력하셨습니다. ");
		}
		else
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
			printf("이미 사망한 적입니다. ");
		}
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 5);
		printf("다시 입력해주세요.");
	}
	
}

void BattleManager::TurnStart_(Character* InPlayer, std::vector<AEnemy*>& InEnemyVec)
{
	PrintScreenClear(UIOffset::GamePrompt);
	PrintScreenClear(UIOffset::GameScreen);
	BattleManager::PrintEnemyVec_(InEnemyVec);
	PosionChecker(InPlayer, InEnemyVec);
	// 플레이어는 매 턴마다 자가치유를 할 수 있다.
	InPlayer->RecorverHP();
	InPlayer->RecorverMP();
	InPlayer->SkillCoolReduce();
	InPlayer->TickBuffDuration();
	InPlayer->PrintStatMini();
}

void BattleManager::PlayerUseSkill_(Character* InPlayer, const ASkill* InSkill, std::vector<AEnemy*>& InTargets)
{
	PrintScreenClear(UIOffset::GameScreen);
	PrintScreenClear(UIOffset::GamePrompt);
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
	printf("%s를 사용합니다.", InSkill->GetName().c_str());
	if (InSkill->GetType() != EUserSkillType::Damage)
	{
		InSkill->Use(InPlayer);
		return;
	}
	const SkillDamage*	Skill = static_cast<const SkillDamage*>(InSkill);
	float				Damage = Skill->Use(InPlayer);

	for (AEnemy* TargetEnemy : InTargets)
	{
		if (!TargetEnemy->GetEnemyHeathPoint())
		{
			continue;
		}
		PrintScreenClear(UIOffset::GameScreen);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
		printf("%s를 사용합니다.", InSkill->GetName().c_str());

		float	EnemyPrevHP = TargetEnemy->GetEnemyHeathPoint();
		int		Count = 3;

		TargetEnemy->TakeDamage(Damage, Skill->GetElement());
		if (Skill->GetDamageEffect() != ECommonDamageEffect::None)
		{
			if (GetProbability() < Skill->GetDamageEffectRate())
			{
				TargetEnemy->TakeDamageEffect(Skill->GetDamageEffect());
			}
		}
		PrintScreenClear(UIOffset::GamePrompt);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
		if (EnemyPrevHP != TargetEnemy->GetEnemyHeathPoint())
		{
			if ((InPlayer->GetDamageEffectState() & ECommonDamageEffect::Burn) != ECommonDamageEffect::None)
			{
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
				printf("화상상태 입니다. 데미지가 %.1f%%만큼 만큼 덜 들어갑니다.", kBurn * 100.0f);
			}
			if ((TargetEnemy->GetDamageEffectState() & ECommonDamageEffect::Shock) != ECommonDamageEffect::None)
			{
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
				printf("적이 감전상태 입니다. 데미지가 %.1f%%만큼 만큼 더 들어갑니다.", kShock * 100.0f);
			}
			printf("%s에게 %.1f 데미지를 입혔습니다.", TargetEnemy->GetEnemyName().c_str(), EnemyPrevHP - TargetEnemy->GetEnemyHeathPoint());
		}
		else
		{
			printf("%s이/가 공격을 회피했습니다...", TargetEnemy->GetEnemyName().c_str());
		}
		if ((InPlayer->GetDamageEffectState() & ECommonDamageEffect::Bleeding) != ECommonDamageEffect::None)
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + Count++);
			printf("출혈상태 입니다. 체력을 %.1f만큼 잃습니다.", InPlayer->GetMaxHeathPoint() * kBleeding);
			InPlayer->LossHP(InPlayer->GetMaxHeathPoint() * kBleeding);
		}
	}
}
