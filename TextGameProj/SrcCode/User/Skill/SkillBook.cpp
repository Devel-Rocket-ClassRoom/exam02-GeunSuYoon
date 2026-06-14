#include "./SkillBook.h"
#include "./ASkill.h"
#include "./SkillDamage.h"
#include "./SkillBuff.h"
#include "../Character/Character.h"

SkillBook::~SkillBook()
{
	for (auto UserSkillIter = this->UserSkills_.begin();
		UserSkillIter != this->UserSkills_.end(); UserSkillIter++)
	{
		if (UserSkillIter->first)
			delete UserSkillIter->first;
		UserSkillIter->first = nullptr;
	}
}

SkillBook::SkillBook(EUserClass InUserClass)
	: UserClass_(InUserClass)
{
	std::string	SkillPath = std::string(kCharacterPath) + 
		"/" + std::string(kUserClassNameEngTable.find(InUserClass)->second) + 
		"/Skill";

	for (const auto& Entry : std::filesystem::recursive_directory_iterator(SkillPath))
	{
		if (Entry.path().extension() != ".json")
		{
			continue;
		}
		nlohmann::json	SkillData = ReadJsonFile(Entry.path());
		ASkill*			NewSkill = nullptr;

		if (SkillData[JsonType_] == kSkillTypeName[static_cast<int>(EUserSkillType::Damage)])
		{
			NewSkill = new SkillDamage(SkillData);

			if (NewSkill == nullptr)
			{
				MyErrLog("Error: SkillBook::SkillBook 메모리 할당에 실패했습니다[" + Entry.path().string() + "]");
				continue;
			}
		}
		else if (SkillData[JsonType_] == kSkillTypeName[static_cast<int>(EUserSkillType::Buff)])
		{
			NewSkill = new SkillBuff(SkillData);

			if (NewSkill == nullptr)
			{
				MyErrLog("Error: SkillBook::SkillBook 메모리 할당에 실패했습니다[" + Entry.path().string() + "]");
				continue;
			}
		}
		else
		{
			MyErrLog("Error: SkillBook::SkillBook 알 수 없는 json 파일이 읽혔습니다["+ Entry.path().string() + "]");
			continue;
		}
		this->UserSkills_.push_back(std::make_pair(NewSkill, 0));
	}
}

// float SkillBook::UseSkill(Character* InPlayer)
// {
// 	std::string	InputStr;
// 	int			InputNum = -1;

// 	while (InputNum)
// 	{
// 		this->PrintSkillList();
// 		PrintScreenClear(UIOffset::GamePrompt);
// 		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
// 		printf("사용할 스킬을 선택해주세요.");
// 		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
// 		printf("엔터를 누르면 사용을 취소합니다.");
// 		do
// 		{
// 			ClearOneLine(UIOffset::GamePrompt, 0);
// 			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
// 			std::getline(std::cin, InputStr);
// 			InputNum = atoi(InputStr.c_str());
// 		} while ((InputNum < 0 || InputNum > this->UserSkills_.size()) && InputStr.size());
// 		if (InputNum > 0 && InputNum <= this->UserSkills_.size())
// 		{
// 			//size_t			SkillIndex = static_cast<size_t>(InputNum - 1);
// 			const ASkill*	TargetSkill = this->UserSkills_[InputNum - 1].first;

// 			//this->PrintSkill(SkillIndex);
// 			if (this->UserSkills_[InputNum - 1].second)
// 			{
// 				PrintScreenClear(UIOffset::GamePrompt);
// 				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
// 				printf("아직 쿨타임 입니다.");
				
// 				continue ;
// 			}
// 			this->UserSkills_[InputNum - 1].second = this->UserSkills_[InputNum - 1].first->GetCooldown();
// 			return (this->UserSkills_[InputNum - 1].first->Use(InPlayer));
// 		}
// 	}
// 	return (0.0f);
// }

const ASkill* SkillBook::SelectSkill(Character* InPlayer)
{
	std::string	InputStr;
	int			InputNum = -1;

	while (InputNum)
	{
		this->PrintSkillList();
		PrintScreenClear(UIOffset::GamePrompt);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("사용할 스킬을 선택해주세요.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("엔터를 누르면 사용을 취소합니다.");
		do
		{
			ClearOneLine(UIOffset::GamePrompt, 0);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
			InputNum = atoi(InputStr.c_str());
		} while ((InputNum < 0 || InputNum > this->UserSkills_.size()) && InputStr.size());
		if (InputNum > 0 && InputNum <= this->UserSkills_.size())
		{
			//size_t			SkillIndex = static_cast<size_t>(InputNum - 1);
			const ASkill* TargetSkill = this->UserSkills_[InputNum - 1].first;

			//this->PrintSkill(SkillIndex);
			if (this->UserSkills_[InputNum - 1].second)
			{
				PrintScreenClear(UIOffset::GamePrompt);
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
				printf("아직 쿨타임 입니다.");
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
				std::getline(std::cin, InputStr);
			}
			else if (!this->UserSkills_[InputNum - 1].first->GetIsLearn())
			{
				PrintScreenClear(UIOffset::GamePrompt);
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
				printf("아직 배우지 못했습니다.");
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
				std::getline(std::cin, InputStr);
			}
			else if (this->UserSkills_[InputNum - 1].first->GetHPCost() >= InPlayer->GetHeathPoint()
				|| this->UserSkills_[InputNum - 1].first->GetMPCost() > InPlayer->GetManaPoint())
			{
				PrintScreenClear(UIOffset::GamePrompt);
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
				printf("체력 혹은 마나가 부족합니다.");
				MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
				std::getline(std::cin, InputStr);
			}
			else
			{
				InPlayer->LossHP(this->UserSkills_[InputNum - 1].first->GetHPCost());
				InPlayer->LossMP(this->UserSkills_[InputNum - 1].first->GetMPCost());
				this->UserSkills_[InputNum - 1].second = this->UserSkills_[InputNum - 1].first->GetCooldown();
				return (this->UserSkills_[InputNum - 1].first);
			}
		}
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
	}
	return (nullptr);
}

void	SkillBook::CheckSkillList(void) const
{
	std::string	InputStr;
	int			InputNum = -1;

	while (InputNum)
	{
		this->PrintSkillList();
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("확인할 스킬을 선택해주세요.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("엔터를 누르면 창이 닫힙니다.");
		do
		{
			ClearOneLine(UIOffset::GamePrompt, 0);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
			InputNum = atoi(InputStr.c_str());
		} while ((InputNum < 0 || InputNum > this->UserSkills_.size()) && InputStr.size());
		if (InputNum > 0 && InputNum <= this->UserSkills_.size())
		{
			size_t SkillIndex = static_cast<size_t>(InputNum - 1);

			this->PrintSkill(SkillIndex);
			ClearOneLine(UIOffset::GamePrompt, 0);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
		}
	}
}

void	SkillBook::PrintSkillList(void) const
{
	PrintScreenClear(UIOffset::GameScreen);
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
	printf("[스킬 목록]");

	for (size_t SkillCount = 0; SkillCount < this->UserSkills_.size(); SkillCount++)
	{
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 3 + SkillCount);
		printf("%zu. %s",
			SkillCount + 1, 
			this->UserSkills_[SkillCount].first->GetName().c_str());
		MySetCursorPosition(UIOffset::GameScreen.X + UIOffset::GameScreen.Width / 2, UIOffset::GameScreen.Y + 3 + SkillCount);
		printf("[HP:%.0f/MP:%.0f](Cool:%d)",
			this->UserSkills_[SkillCount].first->GetHPCost(),
			this->UserSkills_[SkillCount].first->GetMPCost(),
			this->UserSkills_[SkillCount].second);
	}
}

void	SkillBook::PrintSkill(size_t InSkillIdx) const
{
	const ASkill*	TargetSkill = this->UserSkills_[InSkillIdx].first;

	PrintScreenClear(UIOffset::GameScreen);
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
	printf("[%s]", TargetSkill->GetName().c_str());

	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 3);
	printf("습득 레벨: %d", TargetSkill->GetLevel());
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 4);
	printf("습득 여부: %c", TargetSkill->GetIsLearn() ? 'O' : 'X');
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 5);
	printf("HP 소모: %.1f", TargetSkill->GetHPCost());
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 6);
	printf("MP 소모: %.1f", TargetSkill->GetMPCost());
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 7);
	printf("쿨타임: %d", TargetSkill->GetCooldown());
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 8);
	printf("턴 소모: %c", TargetSkill->GetIsTurnConsum() ? 'O' : 'X');
	if (TargetSkill->GetType() == EUserSkillType::Damage)
	{
		const SkillDamage* TargetDamageSkill = static_cast<const SkillDamage*>(TargetSkill);

		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 9);
		printf("데미지 배율: %.1f%%", TargetDamageSkill->GetDamageRate() * 100.0f);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 10);
		printf("상태 이상: %s", kDamageEffectNameKr[static_cast<int>(TargetDamageSkill->GetDamageEffect())]);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 11);
		printf("상태 이상 확률: %.1f%%", TargetDamageSkill->GetDamageEffectRate() * 100.0f);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 12);
		printf("상태 이상: %s", kElementNameKr[static_cast<int>(TargetDamageSkill->GetElement())]);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 13);
		printf("공격 대상: %s", kSkillDamageTargetTypeNameKr[static_cast<int>(TargetDamageSkill->GetTargetType())]);
	}
	else
	{
		const SkillBuff* TargetBuffSkill = static_cast<const SkillBuff*>(TargetSkill);

		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 9);
		printf("지속 시간: %d", TargetBuffSkill->GetDuration());
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 10);
		printf("추가 공격력: %.1f%%", TargetBuffSkill->GetAttackDamage() * 100.0f);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 11);
		printf("추가 스킬 데미지: %.1f%%", TargetBuffSkill->GetSkillDamage() * 100.0f);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 12);
		printf("추가 방어력: %.1f", TargetBuffSkill->GetDefense());
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 13);
		printf("추가 치명타율: %.1f%%", TargetBuffSkill->GetCriticalRate() * 100.0f);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 14);
		printf("추가 치명타 데미지: %.1f%%", TargetBuffSkill->GetCriticalDamage() * 100.0f);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 15);
		printf("추가 회피율: %.1f%%", TargetBuffSkill->GetEvasion() * 100.0f);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 16);
		printf("속도: %d", TargetBuffSkill->GetSpeed());
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 17);
		printf("실드량: %.1f%%", TargetBuffSkill->GetShieldRate() * 100.0f);
	}
}

void SkillBook::LearnSkill(int InLevel)
{
	for (auto Iter = this->UserSkills_.begin(); Iter != this->UserSkills_.end(); Iter++)
	{
		if (!Iter->first->GetIsLearn() && Iter->first->GetLevel() == InLevel)
		{
			Iter->first->LearnSkill();
		}
	}
}

void SkillBook::SkillCoolReduce(void)
{
	for (auto Iter = this->UserSkills_.begin(); Iter != this->UserSkills_.end(); Iter++)
	{
		if (Iter->second)
		{
			Iter->second--;
		}
	}
}
