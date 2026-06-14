#pragma once

#include "../Utils/MyInclude.h"
#include "../Utils/MyDefine/MyTypedef.h"
#include "../User/Character/Character.h"
#include "../Item/AItem.h"

class AItem;
class Character;

class AEnemy
{
public:
	AEnemy(void);
	AEnemy(const AEnemy &other);
	AEnemy& operator=(const AEnemy &other);
	virtual ~AEnemy(void) = default;
	AEnemy(nlohmann::json EnemyData);

	// Getter
	const std::string&		GetEnemyName(void) const;
	int						GetEnemyLevel(void) const;
	float					GetEnemyMaxHeathPoint(void) const { return (this->MaxHeathPoint_); }
	float					GetEnemyMaxManaPoint(void) const { return (this->MaxManaPoint_); }
	float					GetEnemyHeathPoint(void) const;
	float					GetEnemyManaPoint(void)	const;
	float					GetEnemyDefendent(void)	const;
	float					GetEnemyAttackDamage(void) const;
	float					GetEnemyCriticalRate(void) const;
	float					GetEnemyCriticalDamage(void) const;
	float					GetEnemyEvasionRate(void) const;
	int						GetEnemySpeed(void) const;
	EEnemyType				GetEnemyType(void) const;
	EEnemyTypeClass			GetEnemyTypeClass(void) const { return (this->TypeClass_); }
	ECommonElement			GetNowElement(void) const { return (this->NowElement_); };
	int						GetExp(void) const { return (this->Exp_); };
	int						GetGold(void) const { return (this->GoldDrop_); }
	ECommonDamageEffect		GetDamageEffect(void) const { return (this->DamageEffect_); }
	float					GetDamageEffectRate(void) const { return (this->DamageEffectRate_); }
	ECommonDamageEffect		GetDamageEffectState(void) const { return (this->DamageEffectState_); }
	const TItemDropTable&	GetItemDrop(void) const { return (this->ItemDrop_); }

	virtual void	Attack(Character &InCharacter, ECommonElement InElement) const;
	virtual void	TakeDamage(const float& InDamage, ECommonElement InElement);
	
	void	LossHP(float InLoss) { this->HeathPoint_ = this->HeathPoint_ - InLoss < 0.0f ? 0.0f : this->HeathPoint_ - InLoss; }
	void	TakeDamageEffect(ECommonDamageEffect InDamageEffect) { this->DamageEffectState_ |= InDamageEffect; }
	EEnemyType		TypeMapper(const std::string& InTypeStr) const;

	std::vector<const AItem*>	GenerateItem(void) const;

	AEnemy*	Clone(void) const { return (new AEnemy(*this)); }

protected:
	// Setter
	void	SetEnemyName_(const std::string& InName);
	void	SetEnemyLevel_(int Level);
	void	SetEnemyHeathPoint_(float HeathPoint);
	void	SetEnemyManaPoint_(float ManaPoint);
	void	SetEnemyDefendent_(float Defendent);
	void	SetEnemyAttackDamage_(float AttackDamage);
	void	SetEnemyCriticalRate_(float CriticalRate);
	void	SetEnemyCriticalDamage_(float CriticalDamage);
	void	SetEvasionRate_(float EvasionRate);
	void	SetSpeed_(int InSpeed);
	void	SetType_(EEnemyType InType);

private:
	std::string			Name_;											// 적 이름
	int					Level_ = kInitIntVal;							// 적 레벨
	float				MaxHeathPoint_ = kInitFloatVal;					// 최대 hp
	float				MaxManaPoint_ = kInitFloatVal;					// 최대 mp
	float				HeathPoint_ = kInitFloatVal;					// hp
	float				ManaPoint_ = kInitFloatVal;						// mp
	float				Defense_ = kInitFloatVal;						// 방어력
	float				AttackDamage_ = kInitFloatVal;					// 공격력
	float				CriticalRate_ = kInitFloatVal;					// 치명타율
	float				CriticalDamage_ = kInitFloatVal;				// 치명타데미지
	ECommonDamageEffect	DamageEffect_ = ECommonDamageEffect::None;		// 걸 수 있는 상태이상
	float				DamageEffectRate_ = kInitFloatVal;				// 상태이상 걸 확률
	ECommonElement		NowElement_ = ECommonElement::None;				// 공격 속성
	std::array<int,
		static_cast<int>(
			ECommonElement::Size
			)>		ElementRegist_;										// 속성 저항
	float			EvasionRate_ = kInitFloatVal;						// 회피율
	int				Speed_ = kInitIntVal;								// 속도

	EEnemyType			Type_ = EEnemyType::None;						// 몹 타입
	EEnemyTypeClass		TypeClass_ = EEnemyTypeClass::None;				// 몹 타입
	TItemDropTable		ItemDrop_;										// 아이템 드롭율
	int					GoldDrop_ = kInitIntVal;						// 주는 골드
	int					Exp_ = kInitIntVal;								// 주는 경험치
	ECommonDamageEffect	DamageEffectState_ = ECommonDamageEffect::None;	// 걸린 상태이상

	static constexpr const char*	JsonName_ = "name";
	static constexpr const char*	JsonLevel_ = "level";
	static constexpr const char*	JsonMaxHeathPoint_ = "MaxHP";
	static constexpr const char*	JsonMaxManaPoint_ = "MaxMP";
	static constexpr const char*	JsonDefense_ = "defense";
	static constexpr const char*	JsonAttackDamage_ = "attackDamage";
	static constexpr const char*	JsonCriticalRate_ = "criticalRate";
	static constexpr const char*	JsonCriticalDamage_ = "criticalDamage";
	static constexpr const char*	JsonEvasionRate_ = "evasionRate";
	static constexpr const char*	JsonSpeed_ = "speed";
	static constexpr const char*	JsonType_ = "type";
	static constexpr const char*	JsonClass_ = "class";
	static constexpr const char*	JsonItemDrop_ = "itemDrop";
	static constexpr const char*	JsonItemName_ = "itemName";
	static constexpr const char*	JsonItemType_ = "itemType";
	static constexpr const char*	JsonItemId_ = "id";
	static constexpr const char*	JsonItemRate_ = "dropRate";
	static constexpr const char*	JsonGoldDrop_ = "goldDrop";
	static constexpr const char*	JsonDamageEffect_ = "damageEffect";
	static constexpr const char*	JsonDamageEffectRate_ = "damageEffectRate";
	static constexpr const char*	JsonElementType_ = "elementType";
	static constexpr const char*	JsonElementRegist_ = "elementRegist";
	static constexpr const char*	JsonExpr_ = "exp";
};
