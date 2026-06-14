#pragma once

#include "./ASkill.h"

class SkillBuff : public ASkill
{
public:
	SkillBuff(void) = delete;
	SkillBuff(const SkillBuff& InSkillBuff) = delete;
	SkillBuff& operator=(const SkillBuff& InSkillBuff) = delete;
	virtual ~SkillBuff(void) override = default;
	SkillBuff(nlohmann::json SkillData);

	int		GetDuration(void) const { return (this->Duration_); }
	float	GetAttackDamage(void) const { return (this->AttackDamage_); }
	float	GetSkillDamage(void) const { return (this->SkillDamage_); }
	float	GetDefense(void) const { return (this->Defense_); }
	float	GetCriticalRate(void) const { return (this->CriticalRate_); }
	float	GetCriticalDamage(void) const { return (this->CriticalDamage_); }
	float	GetEvasion(void) const { return (this->Evasion_); }
	int		GetSpeed(void) const { return (this->Speed_); }
	float	GetShieldRate(void) const { return (this->ShieldRate_); }

	virtual float	Use(Character* InPlayer) const override;

private:
	int		Duration_ = kInitIntVal;
	float	AttackDamage_ = kInitFloatVal;
	float	SkillDamage_ = kInitFloatVal;
	float	Defense_ = kInitFloatVal;
	float	CriticalRate_ = kInitFloatVal;
	float	CriticalDamage_ = kInitFloatVal;
	float	Evasion_ = kInitFloatVal;
	int		Speed_ = kInitFloatVal;
	float	ShieldRate_ = kInitFloatVal;

	static constexpr const char*	JsonDuration_ = "duration";
	static constexpr const char*	JsonAttackDamage_ = "attackDamage";
	static constexpr const char*	JsonSkillDamage_ = "skillDamage";
	static constexpr const char*	JsonDefense_ = "defense";
	static constexpr const char*	JsonCriticalRate_ = "cirtRate";
	static constexpr const char*	JsonCriticalDamage_ = "critDamage";
	static constexpr const char*	JsonEvasion_ = "evasionRate";
	static constexpr const char*	JsonSpeed_ = "speed";
	static constexpr const char*	JsonShieldRate_ = "ShieldRate";

};

