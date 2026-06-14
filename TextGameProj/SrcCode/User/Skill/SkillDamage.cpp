#include "./SkillDamage.h"
#include "../Character/Character.h"

SkillDamage::SkillDamage(nlohmann::json SkillData)
	:ASkill(SkillData)
{
	this->DamageRate_ = SkillData[JsonDamageRate_];
	this->DamageEffect_ = kDamageEffctNameTable.find(SkillData[JsonDamageEffect_])->second;
	this->DamageEffectRate_ = SkillData[JsonDamageEffectRate_];
	this->Element_ = kElementNameTable.find(SkillData[JsonElement_])->second;
	this->TargetType_ = kSkillDamageTargetTypeNameTable.find(SkillData[JsonTargetType_])->second;
}

float SkillDamage::Use(Character* InPlayer) const
{
	float				CharacterAttackDamage = InPlayer->GetAttackDamage();
	float				CharacterSkillDamage = InPlayer->GetSkillDamage();
	float				CharacterCirtDamage = InPlayer->GetCriticalDamage();
	float				CharacterCirtRate = InPlayer->GetCriticalRate();
	ECommonElement		CharacterElement = InPlayer->GetNowElement();
	ECommonDamageEffect	CharacterDamageEffectState = InPlayer->GetDamageEffectState();

	float	TmpCiritRate = GetProbability();
	float	TmpDamage = 0.0f;

	if (CharacterElement == ECommonElement::None)
	{
		if (this->Element_ != ECommonElement::None)
		{
			TmpDamage = GetRandomDamage(CharacterAttackDamage + InPlayer->GetElement(this->Element_));
		}
		else
		{
			TmpDamage = GetRandomDamage(CharacterAttackDamage);
		}
	}
	else
	{
		TmpDamage = GetRandomDamage(CharacterAttackDamage + InPlayer->GetElement(CharacterElement));
	}
	float	SkillDamageResult = CharacterSkillDamage * this->DamageRate_;

	TmpDamage *= SkillDamageResult;
	if (TmpCiritRate < CharacterCirtRate)
	{
		TmpDamage *= CharacterCirtDamage;
	}
	if ((CharacterDamageEffectState & ECommonDamageEffect::Burn) != ECommonDamageEffect::None)
	{
		TmpDamage *= 1.0f - kBurn;
	}
	return (TmpDamage);
}
