#include "./AEnemy.h"
#include "../Manager/ItemDatabase.h"

AEnemy::AEnemy(void)
{
	ElementRegist_.fill(kInitIntVal);
}

AEnemy::AEnemy(const AEnemy& other)
	: Name_(other.Name_),
	Level_(other.Level_),
	MaxHeathPoint_(other.MaxHeathPoint_),
	MaxManaPoint_(other.MaxManaPoint_),
	HeathPoint_(other.HeathPoint_),
	ManaPoint_(other.ManaPoint_),
	Defense_(other.Defense_),
	AttackDamage_(other.AttackDamage_),
	CriticalRate_(other.CriticalRate_),
	CriticalDamage_(other.CriticalDamage_),
	DamageEffect_(other.DamageEffect_),
	DamageEffectRate_(other.DamageEffectRate_),
	NowElement_(other.NowElement_),
	EvasionRate_(other.EvasionRate_),
	Speed_(other.Speed_),
	Type_(other.Type_),
	Exp_(other.Exp_),
	TypeClass_(other.TypeClass_),
	GoldDrop_(other.GoldDrop_),
	DamageEffectState_(other.DamageEffectState_)
{
	ElementRegist_ = other.ElementRegist_;
	for (auto Iter = other.ItemDrop_.begin(); Iter != other.ItemDrop_.end(); Iter++)
	{
		this->ItemDrop_.push_back(std::make_pair(Iter->first, Iter->second));
	}
}

AEnemy& AEnemy::operator=(const AEnemy& other)
{
	if (this != &other)
	{
		this->Name_ = other.Name_;
		this->Level_ = other.Level_;
		this->MaxHeathPoint_ = other.MaxHeathPoint_;
		this->MaxManaPoint_ = other.MaxManaPoint_;
		this->HeathPoint_ = other.HeathPoint_;
		this->ManaPoint_ = other.ManaPoint_;
		this->Defense_ = other.Defense_;
		this->AttackDamage_ = other.AttackDamage_;
		this->CriticalRate_ = other.CriticalRate_;
		this->CriticalDamage_ = other.CriticalDamage_;
		this->DamageEffect_ = other.DamageEffect_;
		this->DamageEffectRate_ = other.DamageEffectRate_;
		this->DamageEffectState_ = other.DamageEffectState_;
		this->EvasionRate_ = other.EvasionRate_;
		this->Speed_ = other.Speed_;
		this->Type_ = other.Type_;
		this->NowElement_ = other.NowElement_;
		this->ElementRegist_ = other.ElementRegist_;
		this->Exp_ = other.Exp_;
		this->TypeClass_ = other.TypeClass_;
		this->GoldDrop_ = other.GoldDrop_;
		this->ItemDrop_.clear();
		for (auto Iter = other.ItemDrop_.begin(); Iter != other.ItemDrop_.end(); Iter++)
		{
			this->ItemDrop_.push_back(std::make_pair(Iter->first, Iter->second));
		}
	}
	return (*this);
}

AEnemy::AEnemy(nlohmann::json EnemyData)
{
	this->Name_ = EnemyData[JsonName_];
	this->Level_ = EnemyData[JsonLevel_];
	this->MaxHeathPoint_ = EnemyData[JsonMaxHeathPoint_];
	this->MaxManaPoint_ = EnemyData[JsonMaxManaPoint_];
	this->HeathPoint_ = MaxHeathPoint_;
	this->ManaPoint_ = MaxManaPoint_;
	this->Defense_ = EnemyData[JsonDefense_];
	this->AttackDamage_ = EnemyData[JsonAttackDamage_];
	this->CriticalRate_ = EnemyData[JsonCriticalRate_];
	this->CriticalDamage_ = EnemyData[JsonCriticalDamage_];
	this->DamageEffect_ = kDamageEffctNameTable.find(EnemyData[JsonDamageEffect_])->second;
	this->DamageEffectRate_ = EnemyData[JsonDamageEffectRate_];
	this->NowElement_ = kElementNameTable.find(EnemyData[JsonElementType_])->second;
	this->EvasionRate_ = EnemyData[JsonEvasionRate_];
	this->Speed_ = EnemyData[JsonSpeed_];
	this->Type_ = this->TypeMapper(EnemyData[JsonType_]);
	this->TypeClass_ = EnemyTypeClassMapper(EnemyData[JsonClass_]);
	this->Exp_ = EnemyData[JsonExpr_];
	this->GoldDrop_ = EnemyData[JsonGoldDrop_];
	ItemDatabase& ItemDB = ItemDatabase::GetInstance();

	for (int ItemDropCount = 0; ItemDropCount < EnemyData[JsonItemDrop_].size(); ItemDropCount++)
	{
		const AItem*	TargetItem = ItemDB.GetItem(EnemyData[JsonItemDrop_][ItemDropCount][JsonItemName_]);
		
		if (TargetItem == nullptr)
		{
			MyErrLog("Error: Enemy Json ItemTable 생성자에 알 수 없는 Item 이름이 들어왔습니다.\n");
			continue ;
		}
		float	ItemWeight = EnemyData[JsonItemDrop_][ItemDropCount][JsonItemRate_];

		this->ItemDrop_.push_back(std::make_pair(TargetItem, ItemWeight));
	}
	this->NowElement_ = kElementNameTable.find(std::string(EnemyData[JsonElementType_]))->second;
	nlohmann::json	ElementRegiData = EnemyData[this->JsonElementRegist_];

	for (int ElementCount = 0; ElementCount < static_cast<int>(ECommonElement::Size); ElementCount++)
	{
		this->ElementRegist_[ElementCount] = ElementRegiData[ElementCount];
	}
}

const std::string&	AEnemy::GetEnemyName(void) const
{
	return (this->Name_);
}

int	AEnemy::GetEnemyLevel(void) const
{
	return (this->Level_);
}

float	AEnemy::GetEnemyHeathPoint(void) const
{
	return (this->HeathPoint_);
}

float	AEnemy::GetEnemyManaPoint(void)	const
{
	return (this->ManaPoint_);
}

float	AEnemy::GetEnemyDefendent(void)	const
{
	return (this->Defense_);
}

float	AEnemy::GetEnemyAttackDamage(void) const
{
	return (this->AttackDamage_);
}

float	AEnemy::GetEnemyCriticalRate(void) const
{
	return (this->CriticalRate_);
}

float	AEnemy::GetEnemyCriticalDamage(void) const
{
	return (this->CriticalDamage_);
}

float	AEnemy::GetEnemyEvasionRate(void) const
{
	return (this->EvasionRate_);
}

int AEnemy::GetEnemySpeed(void) const
{
	return (this->Speed_);
}

EEnemyType AEnemy::GetEnemyType(void) const
{
	return (this->Type_);
}

void	AEnemy::Attack(Character& InCharacter, ECommonElement InElement) const
{
	float	TmpCiritRate = GetProbability();
	float	TmpDamage = 0.0f;
	
	//if (InElement == ECommonElement::None)
		TmpDamage = GetRandomDamage(this->AttackDamage_);
	//else
	//	TmpDamage = GetRandomDamage(this->AttackDamage_ + this->Elements_[static_cast<int>(this->NowElement_)]);
	if (TmpCiritRate < this->CriticalRate_)
	{
		TmpDamage *= this->CriticalDamage_;
	}
	InCharacter.TakeDamage(TmpDamage, this->NowElement_);
}

void	AEnemy::TakeDamage(const float& InDamage, ECommonElement InElement)
{
	float	EvasionIdentify = GetProbability();

	if (EvasionIdentify < this->EvasionRate_)
		return ;

	float	GetDamage = 0.0f;

	if (InElement == ECommonElement::None)
	{
		GetDamage = CalcDamage(InDamage, this->Defense_);
	}
	else
	{
		GetDamage = CalcDamage(InDamage, this->ElementRegist_[static_cast<int>(InElement)]);
	}
	if ((this->DamageEffect_ & ECommonDamageEffect::Shock) != ECommonDamageEffect::None)
		GetDamage *= 1.0f + kShock;
	this->HeathPoint_ = this->HeathPoint_ - GetDamage > 0 ?
		this->HeathPoint_ - GetDamage : 0;
}

void	AEnemy::SetEnemyName_(const std::string& InName)
{
	this->Name_ = InName;
}

void	AEnemy::SetEnemyLevel_(int Level)
{
	this->Level_ = Level;
}

void	AEnemy::SetEnemyHeathPoint_(float HeathPoint)
{
	this->HeathPoint_ = HeathPoint;
}

void	AEnemy::SetEnemyManaPoint_(float ManaPoint)
{
	this->ManaPoint_= ManaPoint;
}

void	AEnemy::SetEnemyDefendent_(float Defendent)
{
	this->Defense_ = Defendent;
}

void	AEnemy::SetEnemyAttackDamage_(float AttackDamage)
{
	this->AttackDamage_ = AttackDamage;
}

void	AEnemy::SetEnemyCriticalRate_(float CriticalRate)
{
	this->CriticalRate_ = CriticalRate;
}

void	AEnemy::SetEnemyCriticalDamage_(float CriticalDamage)
{
	this->CriticalDamage_ = CriticalDamage;
}

void	AEnemy::SetEvasionRate_(float EvasionRate)
{
	this->EvasionRate_ = EvasionRate;
}

void	AEnemy::SetSpeed_(int InSpeed)
{
	this->Speed_ = InSpeed;
}

void	AEnemy::SetType_(EEnemyType InType)
{
	this->Type_ = InType;
}

EEnemyType	AEnemy::TypeMapper(const std::string& InTypeStr) const
{
	auto	Iter = kEnemyNameTypeTable.find(InTypeStr);

	if (Iter != kEnemyNameTypeTable.end())
		return (Iter->second);
	return (EEnemyType::None);
}

std::vector<const AItem*> AEnemy::GenerateItem(void) const
{
	std::vector<const AItem*>	RetItemList;

	for (auto Iter = this->ItemDrop_.begin(); Iter != this->ItemDrop_.end(); Iter++)
	{
		float	Prob = GetProbability();

		if (Prob < Iter->second)
			RetItemList.push_back(Iter->first);
	}
	return (RetItemList);
}
