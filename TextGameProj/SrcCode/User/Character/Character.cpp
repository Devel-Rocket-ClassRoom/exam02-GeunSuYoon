#include "./Character.h"

Character::Character()
	: Inventory_(new Inventory())
{
	Elements_.fill(kInitIntVal);
	ElementRegist_.fill(kInitIntVal);
}

Character::~Character()
{
	delete	this->Inventory_;
	this->Inventory_ = nullptr;
	delete	this->SkillBook_;
	this->SkillBook_ = nullptr;
}

Character::Character(nlohmann::json CharacterData, const std::string& Name)
	: Name_(Name),
	Experiment_(0),
	Gold_(0)
{
	this->Class_ = CharacterData[this->JsonUserClass_];
	this->Level_ = 1;
	this->MaxHeathPoint_ = CharacterData[this->JsonMaxHeathPoint_];
	this->MaxManaPoint_ = CharacterData[this->JsonMaxManaPoint_];
	this->HeathPoint_ = this->MaxHeathPoint_;
	this->ManaPoint_ = this->MaxManaPoint_;
	this->HPRecorvery_ = CharacterData[this->JsonHPRecorvery_];
	this->MPRecorvery_ = CharacterData[this->JsonMPRecorvery_];
	this->Defense_ = CharacterData[this->JsonDefense_];
	this->AttackDamage_ = CharacterData[this->JsonAttackDamage_];
	this->CriticalRate_ = CharacterData[this->JsonCriticalRate_];
	this->CriticalDamage_ = CharacterData[this->JsonCriticalDamage_];
	this->EvasionRate_ = CharacterData[this->JsonEvasionRate_];
	this->Speed_ = CharacterData[this->JsonSpeed_];
	nlohmann::json	ElementData = CharacterData[this->JsonElement_];
	nlohmann::json	ElementRegiData = CharacterData[this->JsonElementRegist_];

	for (int ElementCount = 0; ElementCount < static_cast<int>(ECommonElement::Size); ElementCount++)
	{
		Elements_[ElementCount] = ElementData[ElementCount];
		ElementRegist_[ElementCount] = ElementRegiData[ElementCount];
	}
	SkillDamage_ = CharacterData[this->JsonSkillDamage_];
}

// Getter
const std::string& Character::GetName(void) const
{
	return (this->Name_);
}

int	Character::GetLevel(void)	const
{
	return	(this->Level_);
}

float	Character::GetHeathPoint(void)	const
{
	return	(this->HeathPoint_);
}

float Character::GetMaxHeathPoint(void) const
{
	return (this->MaxHeathPoint_ + this->ItemMaxHeathPoint_);
}

float	Character::GetManaPoint(void)	const
{
	return	(this->ManaPoint_);
}

float Character::GetMaxManaPoint(void) const
{
	return (this->MaxManaPoint_ + this->ItemMaxManaPoint_);
}

float	Character::GetHPRecorvery(void) const
{
	return (this->HPRecorvery_ + this->ItemHPRecorvery_);
}

float	Character::GetMPRecorvery(void) const
{
	return (this->MPRecorvery_ + this->ItemMPRecorvery_);
}

float	Character::GetDefense(void)	const
{
	float	RetDefense = this->Defense_ + this->ItemDefense_;

	for (auto Iter = BuffList.begin(); Iter != BuffList.end(); Iter++)
	{
		RetDefense *= (*Iter).first->GetDefense();
	}
	return	(RetDefense);
}

float	Character::GetAttackDamage(void) const
{
	float	RetAttackDamage = this->AttackDamage_ + this->ItemAttackDamage_;

	for (auto Iter = BuffList.begin(); Iter != BuffList.end(); Iter++)
	{
		RetAttackDamage *= (*Iter).first->GetAttackDamage();
	}
	return	(this->AttackDamage_ + this->ItemAttackDamage_);
}

float	Character::GetCriticalRate(void) const
{
	float	RetCritiacalRate = this->CriticalRate_ + this->ItemCriticalRate_;

	for (auto Iter = BuffList.begin(); Iter != BuffList.end(); Iter++)
	{
		RetCritiacalRate *= (*Iter).first->GetCriticalRate();
	}
	return	(this->CriticalRate_ + this->ItemCriticalRate_);
}

float	Character::GetCriticalDamage(void) const
{
	float	RetCritiacalDamage = this->CriticalDamage_ + this->ItemCriticalDamage_;

	for (auto Iter = BuffList.begin(); Iter != BuffList.end(); Iter++)
	{
		RetCritiacalDamage *= (*Iter).first->GetCriticalDamage();
	}
	return	(RetCritiacalDamage < 1.0f
			? RetCritiacalDamage : 1.0f);
}

float	Character::GetEvasionRate(void)	const
{
	float	RetCritiacalRate = this->EvasionRate_ + this->ItemEvasionRate_;

	for (auto Iter = BuffList.begin(); Iter != BuffList.end(); Iter++)
	{
		RetCritiacalRate *= (*Iter).first->GetEvasion();
	}
	return	(RetCritiacalRate);
}

int	Character::GetExperiment(void)	const
{
	return	(this->Experiment_);
}

EUserClass	Character::GetClass(void) const
{
	return (this->Class_);
}

int	Character::GetElement(ECommonElement Element) const
{
	return (this->Elements_[static_cast<int>(Element)]);
}

float	Character::GetSkillDamage(void) const
{
	return (this->SkillDamage_ + this->ItemSkillDamage_);
}

int	Character::GetMoney(void) const
{
	return (this->Gold_);
}

int Character::GetSpeed(void) const
{
	float	RetSpeed = this->Speed_ + this->ItemSpeed_;

	for (auto Iter = BuffList.begin(); Iter != BuffList.end(); Iter++)
	{
		RetSpeed *= (*Iter).first->GetSpeed();
	}
	return (RetSpeed > 0 ? RetSpeed : 1);
}

// Setter

void	Character::SetCharacterInit(nlohmann::json CharacterData, const std::string& Name)
{
	if (CharacterData == NULL)
	{
		return ;
	}
	this->Name_ = Name;
	this->Class_ = kUserClassNameTable.find(std::string(CharacterData[JsonUserClass_]))->second;
	this->Level_ = 1;
	this->MaxHeathPoint_ = CharacterData[this->JsonMaxHeathPoint_];
	this->MaxManaPoint_ = CharacterData[this->JsonMaxManaPoint_];
	this->HeathPoint_ = this->MaxHeathPoint_;
	this->ManaPoint_ = this->MaxManaPoint_;
	this->HPRecorvery_ = CharacterData[this->JsonHPRecorvery_];
	this->MPRecorvery_ = CharacterData[this->JsonMPRecorvery_];
	this->Defense_ = CharacterData[this->JsonDefense_];
	this->AttackDamage_ = CharacterData[this->JsonAttackDamage_];
	this->CriticalRate_ = CharacterData[this->JsonCriticalRate_];
	this->CriticalDamage_ = CharacterData[this->JsonCriticalDamage_];
	this->EvasionRate_ = CharacterData[this->JsonEvasionRate_];
	this->Speed_ = CharacterData[this->JsonSpeed_];
	nlohmann::json	ElementData = CharacterData[this->JsonElement_];
	nlohmann::json	ElementRegiData = CharacterData[this->JsonElementRegist_];

	for (int ElementCount = 0; ElementCount < static_cast<int>(ECommonElement::Size); ElementCount++)
	{
		Elements_[ElementCount] = ElementData[ElementCount];
		ElementRegist_[ElementCount] = ElementRegiData[ElementCount];
	}
	SkillDamage_ = CharacterData[this->JsonSkillDamage_];
	this->Experiment_ = 0;
	this->SkillDamage_ = CharacterData[JsonSkillDamage_];
	this->Gold_ = 0;
	this->MaxHeathPointPerLevel_ = CharacterData[JsonMaxHeathPointPerLevel_];
	this->MaxManaPointPerLevel_ = CharacterData[JsonMaxManaPointPerLevel_];
	this->MaxAttackDamagePerLevel_ = CharacterData[JsonMaxAttackDamagePerLevel_];
	this->MaxDefensePerLevel_ = CharacterData[JsonMaxDefensePerLevel_];
	this->SkillBook_ = new SkillBook(this->Class_);
	this->SkillBook_->LearnSkill(this->Level_);
}

void	Character::SetName_(const std::string& Name)
{
	this->Name_ = Name;
}

void	Character::SetLevel_(int Level)
{
	this->Level_ = Level;
}

void	Character::SetHeathPoint_(float HeathPoint)
{
	this->HeathPoint_ = HeathPoint;
}

void	Character::SetManaPoint_(float ManaPoint)
{
	this->ManaPoint_ = ManaPoint;
}

void	Character::SetHPRecorvery_(float InHPRecorvery)
{
	this->HPRecorvery_ = InHPRecorvery;
}

void	Character::SetMPRecorvery_(float InMPRecorvery)
{
	this->MPRecorvery_ = InMPRecorvery;
}

void	Character::SetDefense_(float Defendent)
{
	this->Defense_ = Defendent;
}

void	Character::SetAttackDamage_(float AttackDamage)
{
	this->AttackDamage_ = AttackDamage;
}

void	Character::SetCriticalRate_(float CriticalRate)
{
	this->CriticalRate_ = CriticalRate;
}

void	Character::SetCriticalDamage_(float CriticalDamage)
{
	this->CriticalDamage_ = CriticalDamage;
}

void	Character::SetEvasionRate_(float EvasionRate)
{
	this->EvasionRate_ = EvasionRate;
}

void	Character::SetExperiment_(int Experiment)
{
	this->Experiment_ = Experiment;
}

void	Character::SetClass_(EUserClass UserClass)
{
	this->Class_ = UserClass;
}

void	Character::SetElement_(float UserElement, ECommonElement Element)
{
	this->Elements_[static_cast<int>(Element)] = UserElement;
}

void	Character::SetSkillDamage_(float SkillDamage)
{
	this->SkillDamage_ = SkillDamage;
}

void	Character::SetMoney_(int Money)
{
	this->Gold_ = Money;
}

void	Character::SetSpeed_(int InSpeed)
{
	this->Speed_ = InSpeed;
}

bool	Character::IsLevelUp_(void)
{
	if (this->Experiment_ >= kUserExpr[this->Level_ - 1])
	{
		if (this->Level_ == kMaxLevel)
		{
			this->Experiment_ = kUserExpr[this->Level_ - 2];
			return (false);
		}
		this->Experiment_ -= kUserExpr[this->Level_ - 1];
		this->Level_++;
		this->MaxHeathPoint_ += this->MaxHeathPointPerLevel_;
		this->MaxManaPoint_ += this->MaxManaPointPerLevel_;
		this->AttackDamage_	+= this->MaxAttackDamagePerLevel_;
		this->Defense_	+= this->MaxDefensePerLevel_;
		this->HeathPoint_ = this->GetMaxHeathPoint();
		this->ManaPoint_ = this->GetMaxManaPoint();
		this->SkillBook_->LearnSkill(this->Level_++);
		return (true);
	}
	return (false);
}

bool	Character::AddItem(const AItem* InItem)
{
	return (this->Inventory_->AddItem(InItem));
}

void	Character::Attack(AEnemy& InEnemy, ECommonElement InElement) const
{
	float	TmpCiritRate = GetProbability();
	float	TmpDamage = 0.0f;
	
	if (this->NowElement_ == ECommonElement::None)
		TmpDamage = GetRandomDamage(this->AttackDamage_);
	else
		TmpDamage = GetRandomDamage(this->AttackDamage_ + this->Elements_[static_cast<int>(this->NowElement_)]);

	if (TmpCiritRate < this->CriticalRate_)
	{
		TmpDamage *= this->CriticalDamage_;
	}
	if ((this->DamageEffectState_& ECommonDamageEffect::Burn) != ECommonDamageEffect::None)
		TmpDamage *= 1.0f - kBurn;
	InEnemy.TakeDamage(TmpDamage, this->NowElement_);
}

void	Character::TakeDamage(const float& InDamage, ECommonElement InElement)
{
	float	EvasionIdentify = GetProbability();

	if (EvasionIdentify < this->EvasionRate_)
		return;

	float	GetDamage = 0.0f;

	if (InElement == ECommonElement::None)
	{
		GetDamage = CalcDamage(InDamage, this->Defense_);
	}
	else
	{
		GetDamage = CalcDamage(InDamage, this->ElementRegist_[static_cast<int>(InElement)]);
	}

	if ((this->DamageEffectState_ & ECommonDamageEffect::Shock) != ECommonDamageEffect::None)
		GetDamage *= 1.0f + kShock;
	if (this->Shield_ < GetDamage)
	{
		GetDamage -= this->Shield_;
		this->Shield_ = 0.0f;
	}
	else
	{
		this->Shield_ -= GetDamage;
		return ;
	}
	this->HeathPoint_ = this->HeathPoint_ - GetDamage > 0 ?
		this->HeathPoint_ - GetDamage : 0;
}

void Character::TakeBuff(const SkillBuff* InBuff)
{
	this->BuffList.push_back(std::make_pair(InBuff, InBuff->GetDuration()));
	if (InBuff->GetShieldRate())
	{
		this->Shield_ += this->GetMaxHeathPoint() * InBuff->GetShieldRate();
	}
}

bool	Character::IsEquip(const ItemEquip* InItem)
{
	if (InItem->GetEquipType() == EItemEquipType::Weapon)
	{
		this->Weapon_ = InItem;
		return (true);
	}
	else if (InItem->GetEquipType() == EItemEquipType::Armor)
	{
		this->Armor_ = InItem;
		return (true);
	}
	else
	{
		MyErrLog("Error: Character::IsEquip에 알 수 없는 장비가 들어왔습니다[" + InItem->GetItemName() + "]\n");
		return (false);
	}
}

bool	Character::IsUnEquip(const ItemEquip* InItem)
{
	if (InItem->GetEquipType() == EItemEquipType::Weapon)
	{
		this->Weapon_ != InItem;
		{
			MyErrLog("Error: Character::IsUnEquip에 착용하지 않은 장비가 들어왔습니다[" + InItem->GetItemName() + "]\n");
			return (false);
		}
		this->Weapon_ = nullptr;
		return (true);
	}
	else if (InItem->GetEquipType() == EItemEquipType::Armor)
	{
		this->Armor_ != InItem;
		{
			MyErrLog("Error: Character::IsUnEquip에 착용하지 않은 장비가 들어왔습니다[" + InItem->GetItemName() + "]\n");
			return (false);
		}
		this->Armor_ = nullptr;
		return (true);
	}
	else
	{
		MyErrLog("Error: Character::IsUnEquip에 알 수 없는 장비가 들어왔습니다[" + InItem->GetItemName() + "]\n");
		return (false);
	}
}

void Character::PrintStatMini(void) const
{
	MySetCursorPosition(UIOffset::GamePrompt.X - 2, UIOffset::GamePrompt.Y - 1);
	printf("%*c", UIOffset::GamePrompt.Width, ' ');
	MySetCursorPosition(UIOffset::GamePrompt.X - 2, UIOffset::GamePrompt.Y - 1);
	printf("직업: [%s] 이름: [%s] 체력: [%.1f / %.1f] 마나: [%.1f / %.1f] Lv: [%d] 경험치: [%d, %.2f%%]",
		kUserClassNameKr[static_cast<int>(this->Class_)],
		this->Name_.c_str(),
		this->HeathPoint_,
		this->GetMaxHeathPoint(),
		this->ManaPoint_,
		this->GetMaxManaPoint(),
		this->Level_,
		this->Experiment_,
		100.0f * static_cast<float>(this->Experiment_) / static_cast<float>(kUserExpr[this->Level_ - 1]));
}

void	Character::PrintStatus(void) const
{
	PrintScreenClear(UIOffset::GameScreen);
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y);
	printf("캐릭터 스테이터스");

	PrintScreenClear(UIOffset::GameScreen);
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
	printf("최대 체력: %.1f", this->GetMaxHeathPoint());
	MySetCursorPosition(UIOffset::GameScreen.X + UIOffset::GameScreen.Width / 2, UIOffset::GameScreen.Y + 1);
	printf("최대 마나: %.1f", this->GetMaxManaPoint());
	
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 2);
	printf("턴당 체력 회복량: %.1f", this->GetHPRecorvery());
	MySetCursorPosition(UIOffset::GameScreen.X + UIOffset::GameScreen.Width / 2, UIOffset::GameScreen.Y + 2);
	printf("턴당 마나 회복량: %.1f", this->GetMPRecorvery());

	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 4);
	printf("방어력: %.1f", this->GetDefense());
	MySetCursorPosition(UIOffset::GameScreen.X + UIOffset::GameScreen.Width / 2, UIOffset::GameScreen.Y + 4);
	printf("회피율: %.1f", this->GetEvasionRate());
	
	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 6);
	printf("공격력: %.1f", this->GetAttackDamage());
	MySetCursorPosition(UIOffset::GameScreen.X + UIOffset::GameScreen.Width / 2, UIOffset::GameScreen.Y + 6);
	printf("스킬 공격력: %.1f", 100.0f * this->GetSkillDamage());

	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 8);
	printf("크리티컬 확률: %.1f", 100.0f * this->GetCriticalRate());
	MySetCursorPosition(UIOffset::GameScreen.X + UIOffset::GameScreen.Width / 2, UIOffset::GameScreen.Y + 8);
	printf("크리티컬 데미지 배율: %.1f", 100.0f * this->GetCriticalDamage());

	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 10);
	printf("공격 속도: %d", Speed_);

	MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 12);
	printf("화: %d	수: %d	명: %d	암: %d",
		static_cast<int>(Elements_[0]), static_cast<int>(Elements_[1]), static_cast<int>(Elements_[2]), static_cast<int>(Elements_[3]));
}

void	Character::OpenCharacterMenu(void)
{
	const int kCharacterMenuSize = 3;

	std::string	InputStr;
	int			SelectMenu = -1;

	do
	{
		PrintScreenClear(UIOffset::GamePrompt);
		PrintScreenClear(UIOffset::GameScreen);
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 1);
		printf("확인할 캐릭터 정보를 선택하세요.");
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 3);
		printf("1. 캐릭터 스테이터스");
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 5);
		printf("2. 캐릭터 인벤토리");
		MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + 7);
		printf("3. 캐릭터 스킬");

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("엔터를 입력하면 종료합니다.");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
		SelectMenu = atoi(InputStr.c_str());
		switch (SelectMenu)
		{
		case(1):
		{
			this->PrintStatus();
			std::string	InputStr;

			PrintScreenClear(UIOffset::GamePrompt);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			printf("엔터를 눌러 종료하세요.");
			std::getline(std::cin, InputStr);
			break ;
		}
		case(2):
		{
			this->UseInventory();
			break;
		}
		case(3):
		{
			this->OpenSkillBook();
			break;
		}
		default:
			break ;
		}
		PrintScreenClear(UIOffset::GamePrompt);
		PrintScreenClear(UIOffset::GameScreen);
	} while (SelectMenu || InputStr.size());
	this->PrintStatMini();
}

void	Character::UseInventory(void)
{
	PrintScreenClear(UIOffset::GamePrompt);
	this->Inventory_->SelectUseInventory(this);
	PrintScreenClear(UIOffset::GameScreen);
	this->PrintStatMini();
}

void Character::SaleInventory(EShopType InShopType)
{
	PrintScreenClear(UIOffset::GamePrompt);
	this->Inventory_->SelectSaleInventory(this, InShopType);
	PrintScreenClear(UIOffset::GameScreen);
	this->PrintStatMini();
}

void Character::OpenSkillBook(void)
{
	PrintScreenClear(UIOffset::GamePrompt);
	this->SkillBook_->CheckSkillList();
	PrintScreenClear(UIOffset::GameScreen);
	this->PrintStatMini();
}

// float	Character::UseSkill(void)
// {
// 	return (this->SkillBook_->UseSkill(this));
// 	//return 0.0f;
// }

void	Character::SkillCoolReduce(void)
{
	this->SkillBook_->SkillCoolReduce();
}

void Character::TickBuffDuration(void)
{
	int		Count = 1;
	bool	bIsPrint = false;

	PrintScreenClear(UIOffset::GameScreen);
	for (auto Iter = this->BuffList.begin(); Iter != this->BuffList.end();)
	{
		Iter->second--;
		if (Iter->second <= 0)
		{
			MySetCursorPosition(UIOffset::GameScreen.X, UIOffset::GameScreen.Y + Count++);
			printf("%s의 지속시간이 끝났습니다.");
			Iter = this->BuffList.erase(Iter);
			bIsPrint = true;
		}
		else
			++Iter;
	}
	if (bIsPrint)
	{
		std::string InputStr;

		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
		PrintScreenClear(UIOffset::GameScreen);
	}
}

const ASkill* Character::SelectSkill(void)
{
	PrintScreenClear(UIOffset::GamePrompt);
	return (this->SkillBook_->SelectSkill(this));
	PrintScreenClear(UIOffset::GameScreen);
}
