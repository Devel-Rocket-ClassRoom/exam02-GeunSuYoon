#pragma once

#include <iostream>
#include <string>
#include "../../Utils/MyDefine.h"
#include "../../Utils/MyInclude.h"

class Character;

class ASkill
{
public:
	ASkill(void) = delete;
	ASkill(const ASkill& other) = delete;
	ASkill &operator =(const ASkill& other) = delete;
	virtual ~ASkill(void) = 0;
	ASkill(nlohmann::json SkillData);

	// Getter
	int					GetId(void) const { return (this->Id_); }
	const std::string& GetName(void) const { return (this->Name_);}
	int					GetLevel(void) const { return (this->Level_); }
	float				GetHPCost(void) const { return (this->HPCost_);}
	float				GetMPCost(void) const { return (this->MPCost_);}
	int					GetCooldown(void) const { return (this->Cooldown_);}
	EUserSkillType		GetType(void) const { return (this->Type_);}
	bool				GetIsTurnConsum(void) const { return (this->IsTurnConsum_); }
	bool				GetIsLearn(void) const { return (this->IsLearn_); }

	virtual float	Use(Character* InPlayer) const = 0;

	void	LearnSkill(void) { this->IsLearn_ = true; }

protected:
	//void	UseCoolDown_(void) { this->NowCooldown_ = this->Cooldown_; }

private:
	int					Id_ = kInitIntVal;							// 스킬 id
	std::string			Name_;										// 스킬 이름
	int					Level_ = kInitIntVal;						// 배우는 레벨
	float				HPCost_ = kInitFloatVal;					// 스킬 체력 소모량
	float				MPCost_ = kInitFloatVal;					// 스킬 마나 소모량
	int					Cooldown_ = kInitIntVal;					// 스킬 쿨타임
	EUserSkillType		Type_ = EUserSkillType::None;				// 스킬 타입(데미지, 버프)
	bool				IsTurnConsum_ = true;						// 배웠는지
	bool				IsLearn_ = false;							// 배웠는지

	//int					NowCooldown_ = kInitIntVal;					// 지금 쿨타임
	//ECommonDamageEffect	DamageEffect_ = ECommonDamageEffect::None;	// 스킬 상태이상

	// json 읽을 때 쓸 str
	static constexpr const char*	JsonId_ = "id";
	static constexpr const char*	JsonName_ = "name";
	static constexpr const char*	JsonLevel_ = "level";
	static constexpr const char*	JsonHPCost_ = "HP";
	static constexpr const char*	JsonMPCost_ = "MP";
	static constexpr const char*	JsonCooldown_ = "coolDown";
	static constexpr const char*	JsonType_ = "type";
	static constexpr const char*	JsonIsTurnConsum_ = "turnComsun";
};
