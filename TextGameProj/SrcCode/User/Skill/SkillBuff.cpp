#include "./SkillBuff.h"
#include "../Character/Character.h"

SkillBuff::SkillBuff(nlohmann::json SkillData)
	:ASkill(SkillData)
{
	this->Duration_ = SkillData[JsonDuration_];
	this->AttackDamage_ = SkillData[JsonAttackDamage_];
	this->SkillDamage_ = SkillData[JsonSkillDamage_];
	this->Defense_ = SkillData[JsonDefense_];
	this->CriticalRate_ = SkillData[JsonCriticalRate_];
	this->CriticalDamage_ = SkillData[JsonCriticalDamage_];
	this->Evasion_ = SkillData[JsonEvasion_];
	this->Speed_ = SkillData[JsonSpeed_];
	this->ShieldRate_ = SkillData[JsonShieldRate_];
}

float SkillBuff::Use(Character* InPlayer) const
{
	InPlayer->TakeBuff(this);
	return (1.0f);
}
