#pragma once

#include "../../Utils/MyInclude.h"
#include "../../Utils/MyDefine.h"
#include "../../Utils/MyDefine/MyTypedef.h"
#include "../Inventory/Inventory.h"
#include "../Skill/SkillBook.h"
//#include "../../Item/AItem.h"
#include "../../Item/ItemEquip.h"
#include "../../Enemy/AEnemy.h"
#include "../Skill/SkillBuff.h"

typedef std::vector<std::pair<const SkillBuff*, int>>	TBuffList;

class Inventory;
class ItemEquip;
class ASkill;

class Character
{
public:
	// 캐릭터는 하나 뿐이므로 복사 불가 걸어두기
	Character(void);
	Character(const Character &other) = delete;
	Character &operator=(const Character &other) = delete;
	~Character(void);
	Character(nlohmann::json CharacterData, const std::string &Name);

	const std::string&	GetName(void) const;
	int					GetLevel(void) const;
	float				GetHeathPoint(void)	const;
	float				GetMaxHeathPoint(void) const;
	float				GetManaPoint(void) const;
	float				GetMaxManaPoint(void) const;
	float				GetHPRecorvery(void) const;
	float				GetMPRecorvery(void) const;
	float				GetDefense(void) const;
	float				GetAttackDamage(void) const;
	float				GetCriticalRate(void) const;
	float				GetCriticalDamage(void)	const;
	float				GetEvasionRate(void) const;
	int					GetExperiment(void) const;
	EUserClass			GetClass(void) const;
	int					GetElement(ECommonElement Element) const;
	float				GetSkillDamage(void) const;
	int					GetMoney(void) const;
	int					GetSpeed(void) const;
	ECommonElement		GetNowElement(void) const { return (this->NowElement_); }
	const ItemEquip*	GetWeapon(void) const { return (this->Weapon_); }
	const ItemEquip*	GetArmor(void) const { return (this->Armor_); }
	ECommonDamageEffect	GetDamageEffectState(void) const { return (this->DamageEffectState_); }
	int					GetGold(void) const { return (this->Gold_); }

	// json 기반 만들어진 캐릭터 인스턴스 초기화하는 함수
	void	SetCharacterInit(nlohmann::json CharacterData, const std::string &Name);
	// 인벤토리에 아이템 추가하는 함수.
	bool	AddItem(const AItem* InItem);
	// 공격하거나 맞는 함수.
	void	Attack(AEnemy &InEnemy, ECommonElement InElement) const;
	void	TakeDamage(const float& InDamage, ECommonElement InElement);
	void	TakeBuff(const SkillBuff* InBuff);
	// 몹 잡았을 때 경험치랑 골드 받는 함수.
	void	TakeExpr(int InExp) { this->Experiment_ += InExp; IsLevelUp_();  }
	void	TakeGold(int InGold) { this->Gold_ += InGold; }
	// 인자가 없는 함수는 매 턴마다 불려오는 자가 치유 함수.
	// 인자가 있는 함수는 아이템 사용이나 기타 외부 요소로 치유할 때 불러올 함수.
	void	RecorverHP(void)
	{
		this->HeathPoint_ = this->HeathPoint_ + this->HPRecorvery_ < this->MaxHeathPoint_ + this->ItemMaxHeathPoint_ ?
			this->HeathPoint_ + this->HPRecorvery_ : this->MaxHeathPoint_ + this->ItemMaxHeathPoint_;
	}
	void	RecorverHP(float InHPRecover) 
	{
		this->HeathPoint_ = this->HeathPoint_ + InHPRecover < this->MaxHeathPoint_ + this->ItemMaxHeathPoint_
		? this->HeathPoint_ + InHPRecover : this->MaxHeathPoint_ + this->ItemMaxHeathPoint_;
	}
	void	RecorverMP(void)
	{
		this->ManaPoint_ = this->ManaPoint_ + this->MPRecorvery_ < this->MaxManaPoint_ + this->ItemMaxManaPoint_
			? this->ManaPoint_ + this->MPRecorvery_ : this->MaxManaPoint_ + this->ItemMaxManaPoint_;
	}
	void	RecorverMP(float InMPRecover)
	{
		this->ManaPoint_ = this->ManaPoint_ + InMPRecover < this->MaxManaPoint_ + this->ItemMaxManaPoint_
			? this->ManaPoint_ + InMPRecover : this->MaxManaPoint_ + this->ItemMaxManaPoint_;
	}
	// 방어력 상관 없이 무조건 들어오는 데미지.
	void	LossHP(float InLoss) { this->HeathPoint_ = this->HeathPoint_ - InLoss < 0.0f ? 0.0f : this->HeathPoint_ - InLoss; }
	// 데미지 이펙트 관련 함수.
	void	AddDamageEffectState(ECommonDamageEffect InEffect) { this->DamageEffectState_ |= InEffect; }
	void	RestoreDamageEffectState(ECommonDamageEffect InEffect) { this->DamageEffectState_ &= ~InEffect; }
	void	ResetDamageEffectState(void) { this->DamageEffectState_ = ECommonDamageEffect::None; }
	// 장비 착용 해제할 때 itemequip class에서 부를 함수. 착용 가능, 불가능을 리턴한다.
	bool	IsEquip(const ItemEquip * InItem);
	bool	IsUnEquip(const ItemEquip * InItem);
	// 출력용 함수
	void	PrintStatMini(void) const;
	void	PrintStatus(void) const;
	// 플레이어 매뉴 여는 함수. 플레이어 스탯, 인벤토리 열기, 스킬 목록을 확인할 수 있다.
	void	OpenCharacterMenu(void);
	// 인벤토리 열어서 사용하는 함수
	void	UseInventory(void);
	// 인벤토리 열어서 판매하는 함수
	void	SaleInventory(EShopType InShopType);
	void	UseGold(int InGold) { this->Gold_ -= InGold; }
	// 스킬 확인하는 함수
	void	OpenSkillBook(void);
	// 스킬 사용하는 함수
	// float	UseSkill(void);
	const ASkill*	SelectSkill(void);
	void	SkillCoolReduce(void);
	void	LossMP(int InMana) { this->ManaPoint_ = 
		this->ManaPoint_ - InMana > 0 ? this->ManaPoint_ - InMana : 0;}
	void	TickBuffDuration(void);
	// item에서 equip, unequip할 때만 부를 예정임.
	void	SetItemMaxHeathPoint(float InItemMaxHeathPoint) { this->ItemMaxHeathPoint_ = InItemMaxHeathPoint; }
	void	SetItemMaxManaPoint(float InItemMaxManaPoint) { this->ItemMaxManaPoint_ = InItemMaxManaPoint; }
	void	SetItemHPRecorvery(float InItemHPRecorvery) { this->ItemHPRecorvery_ = InItemHPRecorvery; }
	void	SetItemMPRecorvery(float InItemMPRecorvery) { this->ItemMPRecorvery_ = InItemMPRecorvery; }
	void	SetItemDefense(float InItemDefense) { this->ItemDefense_ = InItemDefense; }
	void	SetItemAttackDamage(float InItemAttackDamage) { this->ItemAttackDamage_ = InItemAttackDamage; }
	void	SetItemCriticalRate(float InItemCriticalRate) { this->ItemCriticalRate_ = InItemCriticalRate; }
	void	SetItemCriticalDamage(float InItemCriticalDamage) { this->ItemCriticalDamage_ = InItemCriticalDamage; }
	void	SetItemEvasionRate(float InItemEvasionRate) { this->ItemEvasionRate_ = InItemEvasionRate; }
	void	SetItemSkillDamage(float InItemSkillDamage) { this->ItemSkillDamage_ = InItemSkillDamage; }
	void	SetItemSpeed(int InItemSpeed) { this->ItemSpeed_ = InItemSpeed; }

protected:
	void	SetName_(const std::string& Name);
	void	SetLevel_(int Level);
	void	SetHeathPoint_(float HeathPoint);
	void	SetManaPoint_(float ManaPoint);
	void	SetHPRecorvery_(float HeathPoint);
	void	SetMPRecorvery_(float HeathPoint);
	void	SetDefense_(float Defendent);
	void	SetAttackDamage_(float AttackDamage);
	void	SetCriticalRate_(float CriticalRate);
	void	SetCriticalDamage_(float CriticalDamage);
	void	SetEvasionRate_(float EvasionRate);
	void	SetExperiment_(int Experiment);
	void	SetClass_(EUserClass UserClass);
	void	SetElement_(float UserElement, ECommonElement Element);
	void	SetSkillDamage_(float SkillDamage);
	void	SetMoney_(int Money);
	void	SetSpeed_(int InSpeed);
	bool	IsLevelUp_(void);

private:
	// 기본 캐릭터 스테이터스
	std::string	Name_;												// 사용자이름
	EUserClass	Class_ = EUserClass::None;							// 직업
	int			Level_ = kInitIntVal;								// 플레이어 레벨
	float		MaxHeathPoint_ = kInitFloatVal;						// 최대 hp
	float		MaxManaPoint_ = kInitFloatVal;						// 최대 mp
	float		HeathPoint_ = kInitFloatVal;						// hp
	float		ManaPoint_ = kInitFloatVal;							// mp
	float		HPRecorvery_ = kInitFloatVal;						// hp 회복량
	float		MPRecorvery_ = kInitFloatVal;						// mp 회복량
	float		Defense_ = kInitFloatVal;							// 방어력
	float		AttackDamage_ = kInitFloatVal;						// 공격력
	float		CriticalRate_ = kInitFloatVal;						// 치명타율
	float		CriticalDamage_ = kInitFloatVal;					// 치명타데미지 배율
	float		SkillDamage_ = kInitFloatVal;						// 스킬 추가 데미지
	float		EvasionRate_ = kInitFloatVal;						// 회피율
	int			Speed_ = kInitIntVal;								// 속도
	ECommonElement	NowElement_ = ECommonElement::None;				// 지금 속성
	int			Experiment_ = kInitIntVal;							// 경험치
	std::array<float,
		static_cast<int>(
			ECommonElement::Size
			)>	Elements_;											// 속성 추가데미지
	std::array<float,
		static_cast<int>(
			ECommonElement::Size
			)>	ElementRegist_;										// 속성 저항
	ECommonDamageEffect	DamageEffectState_ = ECommonDamageEffect::None;	// 상태 이상 상황
	float		Shield_ = kInitFloatVal;				// 방어막
	//float		DamageState_ = kInitFloatVal;			// 상태 이상 상황
	int			Gold_ = kInitIntVal;					// 소지금
	// 아이템 관련 캐릭터 스테이터스
	float		ItemMaxHeathPoint_ = kFloatValZero;		// 아이템으로 오르는 hp
	float		ItemMaxManaPoint_ = kFloatValZero;		// 아이템으로 오르는 mp
	float		ItemHPRecorvery_ = kFloatValZero;		// 아이템으로 오르는 hp 회복량
	float		ItemMPRecorvery_ = kFloatValZero;		// 아이템으로 오르는 mp 회복량
	float		ItemDefense_ = kFloatValZero;			// 아이템으로 오르는 방어력
	float		ItemAttackDamage_ = kFloatValZero;		// 아이템으로 오르는 공격력
	float		ItemCriticalRate_ = kFloatValZero;		// 아이템으로 오르는 치명타율
	float		ItemCriticalDamage_ = kFloatValZero;	// 아이템으로 오르는 치명타데미지 배율
	float		ItemEvasionRate_ = kFloatValZero;		// 아이템으로 오르는 회피율
	float		ItemSkillDamage_ = kFloatValZero;		// 아이템으로 오르는 스킬 데미지 추가
	int			ItemSpeed_ = kIntZeroVal;				// 아이템으로 오르는 속도
	// 레벨업당 스탯 상승량
	float		MaxHeathPointPerLevel_ = kInitFloatVal;
	float		MaxManaPointPerLevel_ = kInitFloatVal;
	float		MaxAttackDamagePerLevel_ = kInitFloatVal;
	float		MaxDefensePerLevel_ = kInitFloatVal;
	// 아이템 관련
	Inventory*			Inventory_;			// 인벤토리
	const ItemEquip*	Weapon_ = nullptr;	// 장착 무기
	const ItemEquip*	Armor_ = nullptr;	// 장착 방어구
	// 스킬 관련
	SkillBook*	SkillBook_;	// 스킬북
	TBuffList	BuffList;	// 걸린 버프

	// json파일 읽을 때 쓸 문자열들
	static constexpr const char*	JsonUserClass_ = "class";

	static constexpr const char*	JsonMaxHeathPoint_ = "maxHP";
	static constexpr const char*	JsonMaxManaPoint_ = "maxMP";
	static constexpr const char*	JsonHPRecorvery_ = "HPRecorvery";
	static constexpr const char*	JsonMPRecorvery_ = "MPRecorvery";

	static constexpr const char*	JsonAttackDamage_ = "attackDamage";
	static constexpr const char*	JsonCriticalRate_ = "criticalRate";
	static constexpr const char*	JsonCriticalDamage_ = "criticalDamage";
	static constexpr const char*	JsonElement_ = "element";
	static constexpr const char*	JsonSkillDamage_ = "skillDamage";
	static constexpr const char*	JsonSpeed_ = "speed";

	static constexpr const char*	JsonDefense_ = "defense";
	static constexpr const char*	JsonEvasionRate_ = "evasionRate";
	static constexpr const char*	JsonElementRegist_ = "elementRegist";

	static constexpr const char*	JsonMaxHeathPointPerLevel_ = "maxHpPerLevel";
	static constexpr const char*	JsonMaxManaPointPerLevel_ = "maxMpPerLevel";
	static constexpr const char*	JsonMaxAttackDamagePerLevel_ = "attackDamagePerLevel";
	static constexpr const char*	JsonMaxDefensePerLevel_ = "defensePerLevel";
};

//void	CharacterMenu(const std::string& InStr, Character* Player);
