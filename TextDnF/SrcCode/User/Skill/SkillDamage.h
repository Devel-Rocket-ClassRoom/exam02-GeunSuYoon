#pragma once

#include "./ASkill.h"

class Character;

class SkillDamage : public ASkill
{
public:
	SkillDamage(void) = delete;
	SkillDamage(const SkillDamage& InSkillBuff) = delete;
	SkillDamage& operator=(const SkillDamage& InSkillBuff) = delete;
	virtual ~SkillDamage(void) override = default;
	SkillDamage(nlohmann::json SkillData);

	float				GetDamageRate(void) const { return (this->DamageRate_); }
	ECommonDamageEffect	GetDamageEffect(void) const { return (this->DamageEffect_); }
	float				GetDamageEffectRate(void) const { return (this->DamageEffectRate_); }
	ECommonElement		GetElement(void) const { return (this->Element_); }
	EUserSkillTargetType GetTargetType(void) const { return (this->TargetType_); }

	virtual float	Use(Character* InPlayer) const override;

private:
	float					DamageRate_ = kInitFloatVal;				// 데미지 배율
	ECommonDamageEffect		DamageEffect_ = ECommonDamageEffect::None;	// 데미지 이펙트
	float					DamageEffectRate_ = kInitFloatVal;			// 이펙트 들어갈 확률
	ECommonElement			Element_ = ECommonElement::None;			// 속성 공격
	EUserSkillTargetType	TargetType_ = EUserSkillTargetType::None;	// 단일기, 다수기

	static constexpr const char*	JsonDamageRate_ = "damagePer";
	static constexpr const char*	JsonDamageEffect_ = "damageEffect";
	static constexpr const char*	JsonDamageEffectRate_ = "damageEffectRate";
	static constexpr const char*	JsonElement_ = "element";
	static constexpr const char*	JsonTargetType_ = "targetType";

};
