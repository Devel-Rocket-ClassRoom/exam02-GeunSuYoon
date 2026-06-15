#include "./Room.h"
#include "Dungeon.h"

Room::Room()
	: Id_(kInitIntVal),
	X_(kInitIntVal),
	Y_(kInitIntVal),
	DungenEvent_(EDungeonEvent::Normal),
	bIsClear_(false),
	bIsPlayer_(false)
{
}

Room::~Room()
{
}

Room::Room(const Room& other)
	: Id_(other.Id_),
	X_(other.X_),
	Y_(other.Y_),
	DungenEvent_(other.DungenEvent_),
	bIsClear_(other.bIsClear_),
	bIsPlayer_(other.bIsPlayer_),
	DungeonPTR_(other.DungeonPTR_)
{
	for (int NeighborCount = 0; NeighborCount < other.Neighbor_.size(); NeighborCount++)
	{
		int	TmpVal = other.Neighbor_[NeighborCount];

		this->Neighbor_.push_back(TmpVal);
	}
	for (int DoorCount = 0; DoorCount < other.Door_.size(); DoorCount++)
	{
		ECommonDirection	TmpVal = other.Door_[DoorCount];

		this->Door_.push_back(TmpVal);
	}
}

Room::Room(nlohmann::json RoomData, const Dungeon* InDungeonPTR)
	: DungeonPTR_(InDungeonPTR)
{
    std::string	JsonRoomType = RoomData[JsonType_];

    this->Id_ = RoomData[JsonId_];
    this->X_ = RoomData[JsonX_];
    this->Y_ = RoomData[JsonY_];
	if (JsonRoomType == "Normal")
	{
		this->DungenEvent_ = EDungeonEvent::Normal;
	}
	else if (JsonRoomType == "Start")
	{
		this->DungenEvent_ = EDungeonEvent::Start;

	}
	else if (JsonRoomType == "Boss")
	{
		this->DungenEvent_ = EDungeonEvent::Boss;
	}
	else
	{
		std::cerr << "Error" << std::endl;
	}
    for (int RoomNeighborCount = 0; RoomNeighborCount < RoomData[JsonNeighbor_].size(); RoomNeighborCount++)
	{
        this->Neighbor_.push_back(RoomData[JsonNeighbor_][RoomNeighborCount]);
	}
	this->bIsClear_ = false;
	this->bIsPlayer_ = false;
}

Room& Room::operator=(const Room& other)
{
	if (this != &other)
	{
		this->Id_ = other.Id_;
		this->X_ = other.X_;
		this->Y_ = other.Y_;
		this->DungenEvent_ = other.DungenEvent_;
		this->Neighbor_.clear();
		for (int NeighborCount = 0; NeighborCount < other.Neighbor_.size(); NeighborCount++)
		{
			this->Neighbor_.push_back(other.Neighbor_[NeighborCount]);
		}
		this->Door_.clear();
		for (int DoorCount = 0; DoorCount < other.Door_.size(); DoorCount++)
		{
			this->Door_.push_back(other.Door_[DoorCount]);
		}
		this->RoomEnemy_.clear();
		for (int EnemyCount = 0; EnemyCount < other.RoomEnemy_.size(); EnemyCount++)
		{
			this->RoomEnemy_.push_back(other.RoomEnemy_[EnemyCount]);
		}
		this->bIsClear_ = other.bIsClear_;
		this->bIsPlayer_ = other.bIsPlayer_;
		this->DungeonPTR_ = other.DungeonPTR_;
	}
	return (*this);
}

// Setter
void	Room::SetRoom(nlohmann::json RoomData, EDungeonEvent DungenEvent)
{
	std::string	JsonRoomType = RoomData[JsonType_];

	this->Id_ = RoomData[JsonId_];
	this->X_ = RoomData[JsonX_];
	this->Y_ = RoomData[JsonY_];
	if (JsonRoomType == "Start")
	{
		this->DungenEvent_ = EDungeonEvent::Start;

	}
	else if (JsonRoomType == "Boss")
	{
		this->DungenEvent_ = EDungeonEvent::Boss;
	}
	else
	{
		this->DungenEvent_ = DungenEvent;
	}
	for (int RoomNeighborCount = 0; RoomNeighborCount < RoomData[JsonNeighbor_].size(); RoomNeighborCount++)
	{
		this->Neighbor_.push_back(RoomData[JsonNeighbor_][RoomNeighborCount]);
	}
	this->bIsClear_ = false;
	this->bIsPlayer_ = false;
}

void	Room::SetId(int Id)
{
	this->Id_ = Id;
}

void	Room::SetX(int X)
{
	this->X_ = X;
}

void	Room::SetY(int Y)
{
	this->Y_ = Y;
}

void	Room::SetDungenEvent(EDungeonEvent DungenEvent)
{
	this->DungenEvent_ = DungenEvent;
}

void	Room::AddNeighbor(int NeighborId)
{
	this->Neighbor_.push_back(NeighborId);
}

void	Room::AddDoor(ECommonDirection Door)
{
	this->Door_.push_back(Door);
}

void	Room::AddEnemy(AEnemy* InEnemy)
{
	this->RoomEnemy_.push_back(InEnemy);
}

void	Room::SetIsClear(bool bIsClear)
{
	this->bIsClear_ = bIsClear;
}

void	Room::SetIsPlayer(bool bIsPlayer)
{
	this->bIsPlayer_ = bIsPlayer;
}

// Getter
int	Room::GetId(void) const
{
	return (this->Id_);
}

int	Room::GetX(void) const
{
	return (this->X_);
}

int	Room::GetY(void) const
{
	return (this->Y_);
}

EDungeonEvent	Room::GetDungenEvent(void) const
{
	return (this->DungenEvent_);
}

const std::vector<int>& Room::GetNeighbor(void) const
{
	return (this->Neighbor_);
}

const std::vector<ECommonDirection>& Room::GetDoor(void) const
{
	return (this->Door_);
}

const std::vector<AEnemy*>& Room::GetEnemy(void) const
{
	return (this->RoomEnemy_);
}

bool	Room::GetIsClear(void) const
{
	return (this->bIsClear_);
}

bool	Room::GetIsPlayer(void) const
{
	return (this->bIsPlayer_);
}

int	Room::GetNeighborId(ECommonDirection InDirection) const
{
	for (int DoorCount = 0; DoorCount < this->Door_.size(); DoorCount++)
	{
		if (this->Door_[DoorCount] == InDirection)
		{
			return (this->Neighbor_[DoorCount]);
		}
	}
	MyErrLog("Error: Room GetNeighborId 인자에 알 수 없는 InDirection가 들어왔습니다.\n");
	return (-1);
}

// 플레이어 입장 시 이벤트에 맞춰 플레이어와 상호작용
void	Room::PlayerEnterRoom(Character* InPlayer)
{
	this->bIsPlayer_ = true;
	switch (this->DungenEvent_)
	{
	case (EDungeonEvent::EnemyEncounter):
	{
		this->EventEnemyCounter_(InPlayer);
		break ;
	}
	case (EDungeonEvent::Shop):
	{
		InPlayer->RecorverHP();
		InPlayer->RecorverMP();
		InPlayer->SkillCoolReduce();
		InPlayer->TickBuffDuration();
		InPlayer->PrintStatMini();
		this->EventShop_(InPlayer);
		break;
	}
	case (EDungeonEvent::Heal):
	{
		InPlayer->RecorverHP();
		InPlayer->RecorverMP();
		InPlayer->SkillCoolReduce();
		InPlayer->TickBuffDuration();
		InPlayer->PrintStatMini();
		this->EventHeal_(InPlayer);
		break;
	}
	case (EDungeonEvent::Trap):
	{
		InPlayer->RecorverHP();
		InPlayer->RecorverMP();
		InPlayer->SkillCoolReduce();
		InPlayer->TickBuffDuration();
		InPlayer->PrintStatMini();
		this->EventTrap_(InPlayer);
		break;
	}
	case (EDungeonEvent::Treasure):
	{
		InPlayer->RecorverHP();
		InPlayer->RecorverMP();
		InPlayer->SkillCoolReduce();
		InPlayer->TickBuffDuration();
		InPlayer->PrintStatMini();
		this->EventTreasure_(InPlayer);
		break;
	}
	case (EDungeonEvent::Start):
	{
		InPlayer->RecorverHP();
		InPlayer->RecorverMP();
		InPlayer->SkillCoolReduce();
		InPlayer->TickBuffDuration();
		InPlayer->PrintStatMini();
		this->EventShop_(InPlayer);
		break;
	}
	case (EDungeonEvent::Boss):
	{
		this->EventBoss_(InPlayer);
		break;
	}
	default:
	{
		MyErrLog("Room::PlayerEnterRoom 알 수 없는 이벤트가 설정됐습니다\n");
		break;
	}
	}
	PrintScreenClear(UIOffset::EventVisual);
	this->bIsPlayer_ = false;
}

// Normal Func
Room* Room::clone() const
{
	return (new Room(*this));
}

// 적 만나면 BattleManger 부르고 결과만 확인
void	Room::EventEnemyCounter_(Character* InPlayer)
{
	if (this->bIsClear_)
	{
		return ;
	}
	std::vector<AEnemy*>	EnemyVec = this->DungeonPTR_->GetDungeonEnemy();

    BattleManager::StartBattle(this->DungeonPTR_, InPlayer, EnemyVec, nullptr);
	PrintScreenClear(UIOffset::GamePrompt);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	if (InPlayer->GetHeathPoint())
	{
		printf("승리하셨습니다!");
		this->bIsClear_ = true;
	}
	else
	{
		printf("패배하셨습니다...");
	}
	for (auto Iter = EnemyVec.begin(); Iter != EnemyVec.end(); Iter++)
	{
		delete *Iter;
		*Iter = nullptr;
	}
	std::string	InputStr;
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	std::getline(std::cin, InputStr);
}

void	Room::EventShop_(Character* InPlayer)
{
	Shop::EnterShop(InPlayer, this->DungeonPTR_->GetTownType(), EShopType::Dungeon);
}

void	Room::EventHeal_(Character* InPlayer)
{
	std::string	InputStr;

	if (this->bIsClear_)
		return ;
	PrintScreenClear(UIOffset::EventVisual);
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 1);
	printf("요정을 만났습니다!");
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	printf("지금 축복을 받으시려면 [Y]를 입력해주세요.");
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	std::getline(std::cin, InputStr);
	if (IsYes(InputStr))
	{
		const int	Prob = static_cast<int>(GetProbability() * 100.0f);

		PrintScreenClear(UIOffset::GamePrompt);
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 3);
		if (Prob < HealEncounterHP_)
		{
			printf("HP를 30%% 회복합니다.");
			InPlayer->RecorverHP(InPlayer->GetMaxHeathPoint() * 0.3f);
		}
		else if (Prob < HealEncounterHP_ + HealEncounterMP_)
		{
			printf("MP를 30%% 회복합니다.");
			InPlayer->RecorverMP(InPlayer->GetMaxManaPoint() * 0.3f);
		}
		else
		{
			printf("HP와 MP를 각각 30%% 회복합니다.");
			InPlayer->RecorverHP(InPlayer->GetMaxHeathPoint() * 0.3f);
			InPlayer->RecorverMP(InPlayer->GetMaxManaPoint() * 0.3f);
		}
		InPlayer->PrintStatMini();
		this->bIsClear_ = true;
	}
	else
	{
		PrintScreenClear(UIOffset::GamePrompt);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("다시 방문하면 축복을 받을 수 있습니다.");
	}
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	std::getline(std::cin, InputStr);
}

void	Room::EventTrap_(Character* InPlayer)
{
	const float	Prob = GetProbability();

	if (this->bIsClear_)
		return ;
	PrintScreenClear(UIOffset::EventVisual);
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 1);
	printf("함정에 걸렸습니다...");
	if (Prob < kNormTrap_)
	{
		float	TrapDamage = 5.0f * static_cast<float>(this->DungeonPTR_->GetLevel());

		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 3);
		printf("%.1f 만큼의 데미지를 받았습니다.", TrapDamage);
		InPlayer->TakeDamage(TrapDamage, ECommonElement::None);
	}
	else if (Prob < kNormTrap_ + kBleedingTrap_)
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 3);
		printf("출혈에 걸렸습니다.");
		InPlayer->AddDamageEffectState(ECommonDamageEffect::Bleeding);
	}
	else if (Prob < kNormTrap_ + kBleedingTrap_ + kBurnTrap_)
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 3);
		printf("화상에 걸렸습니다.");
		InPlayer->AddDamageEffectState(ECommonDamageEffect::Burn);
	}
	else if (Prob < kNormTrap_ + kBleedingTrap_ + kBurnTrap_ + kShockTrap_)
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 3);
		printf("감전에 걸렸습니다.");
		InPlayer->AddDamageEffectState(ECommonDamageEffect::Shock);
	}
	else
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 3);
		printf("중독에 걸렸습니다.");
		InPlayer->AddDamageEffectState(ECommonDamageEffect::Poison);
	}
	this->bIsClear_ = true;
	std::string	InputStr;
	InPlayer->PrintStatMini();
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	std::getline(std::cin, InputStr);
}

void Room::EventTreasure_(Character* InPlayer)
{
	if (this->bIsClear_)
		return ;
	std::vector<const AItem*> ItemList = ItemDatabase::GetInstance().GenItemList(this->DungeonPTR_->GetDungeonBoss()->GetItemDrop());

	PrintScreenClear(UIOffset::EventVisual);
	MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 1);
	printf("보물을 발견했습니다!");
	if (ItemList.size() == 0)
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 2);
		printf("빈 보물상자였습니다...");
		return ;
	}
	for (size_t ItemCount = 0; ItemCount < ItemList.size(); ItemCount++)
	{
		MySetCursorPosition(UIOffset::EventVisual.X, UIOffset::EventVisual.Y + 2 + static_cast<int>(ItemCount));
		printf("%s", ItemList[ItemCount]->GetItemName().c_str());
		if (!InPlayer->AddItem(ItemList[ItemCount]))
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1 + static_cast<int>(ItemCount));
			printf("인벤토리가 부족해 %s를 얻지 못했습니다.", ItemList[ItemCount]->GetItemName().c_str());
		}
	}
	std::string	InputStr;

	this->bIsClear_ = true;
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	std::getline(std::cin, InputStr);
}

void	Room::EventBoss_(Character* InPlayer)
{
	std::vector<AEnemy*>	EnemyVec = this->DungeonPTR_->GetDungeonEnemy();
	// 보스는 battlemanager 내부에서 enemyvec에 포함된다. 따라서 따로 delete해주지 않는다
	AEnemy*					Boss = this->DungeonPTR_->GetDungeonBoss()->Clone();

    BattleManager::StartBattle(this->DungeonPTR_, InPlayer, EnemyVec, Boss);
	PrintScreenClear(UIOffset::GamePrompt);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	if (InPlayer->GetHeathPoint())
	{
		printf("승리하셨습니다!");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
	}
	else
	{
		printf("패배하셨습니다...");
	}
	for (auto Iter = EnemyVec.begin(); Iter != EnemyVec.end(); Iter++)
	{
		delete* Iter;
		*Iter = nullptr;
	}
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	printf("엔터를 눌러 다음으로 넘어가세요");
	std::string	InputStr;
	std::getline(std::cin, InputStr);
}

void	Room::PrintDoor(void) const
{
	for (int DoorCount = 0; DoorCount < this->Door_.size(); DoorCount++)
	{
		switch (this->Door_[DoorCount])
		{
		case(ECommonDirection::Up):
		{
			printf("W(↑)	");
			break ;
		}
		case(ECommonDirection::Left):
		{
			printf("A(←)	");
			break;
		}
		case(ECommonDirection::Down):
		{
			printf("S(↓)	");
			break;
		}
		case(ECommonDirection::Right):
		{
			printf("D(→)	");
			break;
		}
		default:
		{
			MyErrLog("Error: Room PrintDoor Door의 상태가 알 수 없습니다.");
			break;
		}
		}
	}
}

bool	Room::IsCanMove(ECommonDirection InDirection) const
{
	for (int DoorCount = 0; DoorCount < this->Door_.size(); DoorCount++)
	{
		if (this->Door_[DoorCount] == InDirection)
		{
			return (true);
		}
	}
	return false;
}
