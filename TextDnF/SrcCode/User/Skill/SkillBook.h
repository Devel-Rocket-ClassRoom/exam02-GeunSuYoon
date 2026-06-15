#pragma once

#include <iostream>
#include <algorithm>
#include <vector>
#include "../../Utils/MyDefine.h"
#include "../../Utils/MyInclude.h"
#include "../../Utils/MyDefine/MyTypedef.h"

class	ASkill;
class	Character;
// 스킬 인스턴스와 현재 남은 쿨타임을 같이 저장한다.
typedef std::vector<std::pair<ASkill*, int>>	TSkillList;

class	SkillBook
{
public:
	SkillBook() = delete;
	SkillBook(const SkillBook &other) = delete;
	SkillBook &operator=(const SkillBook &other) = delete;
	~SkillBook();
	SkillBook(EUserClass InUserClass);

	// float	UseSkill(Character* InPlayer);

	const ASkill*	SelectSkill(Character* InPlayer);

	void	CheckSkillList(void) const;
	void	PrintSkillList(void) const;
	void	PrintSkill(size_t InSkillIdx) const;

	void	LearnSkill(int InLevel);
	void	SkillCoolReduce(void);

protected:

private:
	EUserClass	UserClass_;
	TSkillList	UserSkills_;

	static constexpr const char*	JsonType_ = "type";
};
