#include "./Dungeon.h"

Dungeon::~Dungeon()
{
	for (int DungeonRoomCounter = 0;
		DungeonRoomCounter != this->DungeonRooms_.size(); DungeonRoomCounter++)
	{
		delete	this->DungeonRooms_[DungeonRoomCounter];
	}
}

Dungeon::Dungeon(EDungeonType DungenType, ETownType InTownType)
	:DungenType_(DungenType),
	TownType_(InTownType)
	//Name_(std::string(kDungeonName[static_cast<int>(DungenType)]))
{
	std::string	MapFileName = std::string(kMapPath) + "/"
		+ kTownNameFilePath[static_cast<int>(InTownType)]
		+ kDungeonNameFilePath[static_cast<int>(DungenType)]
		+ std::string(this->DungeonFileName_);
	std::ifstream	MapFile(MapFileName);

	if (!MapFile.is_open())
	{
		MyErrLog("Error: Town StartDungeon이 맵파일을 열 수 없습니다.\n");
		return;
	}
	nlohmann::json	MapData;

	MapFile >> MapData;
	MapFile.close();
	this->Name_ = MapData[this->JsonName_];
	this->Level_ = MapData[this->JsonLevel_];
	this->Height_ = MapData[this->JsonHeight_];
	this->Width_ = MapData[this->JsonWidth_];
	// json 기반 Enemy 가중치 설정
	const TEnemyTable	EnemyTable = EnemyDatabase::GetInstance().GetEnemyTable();

	for (int EnemyCount = 0; EnemyCount < MapData[JsonEnemy_].size(); EnemyCount++)
	{
		this->EnemyWeightVec_.push_back(std::make_pair(EnemyTable.find(EnemyTypeClassMapper(MapData[JsonEnemy_][EnemyCount][JsonEnemyName_]))->second, // Engine의 enemyDB 클래스에서 찾는다.
			MapData[JsonEnemy_][EnemyCount][JsonWeight_]));
	}
	this->BossEnemy_ = EnemyTable.find(EnemyTypeClassMapper(MapData[JsonBoss_]))->second;
}

// Setter
void	Dungeon::SetDungenType(EDungeonType InDungenType)
{
	this->DungenType_ = InDungenType;
}

void	Dungeon::SetName(const std::string& InName)
{
	this->Name_ = InName;
}

void	Dungeon::SetLevel(int InLevel)
{
	this->Level_ = InLevel;
}

void	Dungeon::SetHeight(int InHeight)
{
	this->Height_ = InHeight;
}

void	Dungeon::SetWidth(int InWidth)
{
	this->Width_ = InWidth;
}

void	Dungeon::SetIsPlayer(bool InIsPlayer)
{
	this->bIsPlayer_ = InIsPlayer;
}

const Room* Dungeon::FindPlayer(void) const
{
	for (auto Iter = this->DungeonRooms_.begin(); Iter != this->DungeonRooms_.end(); Iter++)
	{
		if ((*Iter)->GetIsPlayer())
			return (*Iter);
	}
	return nullptr;
}

//void	Dungeon::SetIsOpen(bool InIsOpen)
//{
//	this->bIsOpen_ = InIsOpen;
//}

void	Dungeon::AddDungeonRooms(Room InDungeonRoom)
{
	Room* NewDungeonRoom = new Room(InDungeonRoom);

	if (!NewDungeonRoom)
	{
		MyErrLog("Error: Dungeon AddDungeonRooms Room alloc fail");
	}
	this->DungeonRooms_.push_back(NewDungeonRoom);
}

void	Dungeon::SetRoomDoor(int InRoomId)
{
	Room*	TargetRoom = this->DungeonRooms_[InRoomId];
	int		TargetRoomX = TargetRoom->GetX();
	int		TargetRoomY = TargetRoom->GetY();

	// Neighbor와 Door의 개수는 똑같아야 한다
	// DFS 기반 Door 작업
	// 순환이 일어날 수 있는 구조이므로 먼저 Door를 세팅한 뒤에 Door를 세팅한 Neighbor로 넘어간다
	while (TargetRoom->GetDoor().size() < TargetRoom->GetNeighbor().size())
	{
		int	NeighborId = TargetRoom->GetNeighbor()[TargetRoom->GetDoor().size()];
		int	NeighborX = this->DungeonRooms_[NeighborId]->GetX();

		// Door 먼저 뚫기
		if (TargetRoomX < NeighborX)
		{
			TargetRoom->AddDoor(ECommonDirection::Right);
		}
		else if (TargetRoomX > NeighborX)
		{
			TargetRoom->AddDoor(ECommonDirection::Left);
		}
		else
		{
			int	NeighborY = this->DungeonRooms_[NeighborId]->GetY();

			if (TargetRoomY < NeighborY)
			{
				TargetRoom->AddDoor(ECommonDirection::Down);
			}
			else if (TargetRoomY > NeighborY)
			{
				TargetRoom->AddDoor(ECommonDirection::Up);
			}
			else
			{
				std::cerr << "Error at Dungeon SetRoomDoor" << std::endl;
			}
		}
		// 이후 문 뚫은 Neighbor 뚫기.
		this->SetRoomDoor(NeighborId);
	}
}

// Getter
EDungeonType	Dungeon::GetDungeonType(void) const
{
	return (this->DungenType_);
}

const std::string& Dungeon::GetName(void) const
{
	return (this->Name_);
}

int	Dungeon::GetLevel(void) const
{
	return (this->Level_);
}

int	Dungeon::GetHeight(void) const
{
	return (this->Height_);
}

int	Dungeon::GetWidth(void) const
{
	return (this->Width_);
}

const std::vector<Room*>& Dungeon::GetDungeonRooms(void) const
{
	return (this->DungeonRooms_);
}

Room* Dungeon::GetDungeonRoom(const int RoomId) const
{
	for (std::vector<Room*>::const_iterator RoomIter = this->DungeonRooms_.begin();
		RoomIter != this->DungeonRooms_.end(); RoomIter++)
	{
		if ((*RoomIter)->GetId() == RoomId)
			return (*RoomIter);
	}
	return (nullptr);
}

Room* Dungeon::GetDungeonRoom(const int InPosX, const int InPosY) const
{
	for (std::vector<Room*>::const_iterator RoomIter = this->DungeonRooms_.begin();
		RoomIter != this->DungeonRooms_.end(); RoomIter++)
	{
		if ((*RoomIter)->GetX() == InPosX && (*RoomIter)->GetY() == InPosY)
			return (*RoomIter);
	}
	return (nullptr);
}

// Normal Funcs
void	Dungeon::GenerateMap(nlohmann::json InMapData)
{
	PrintScreenClear(UIOffset::GamePrompt);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	printf("던전 생성중...\n");
	// json 기반 던전 세팅
	this->Width_ = InMapData[JsonWidth_];
	this->Height_ = InMapData[JsonHeight_];
	// json 기반 Room 세팅
	for (int DungeonRoomCount = 0; DungeonRoomCount < InMapData[JsonRoom_].size(); DungeonRoomCount++)
	{
		nlohmann::json	RoomData = InMapData[JsonRoom_][DungeonRoomCount];
		EDungeonEvent	RoomEvent = this->GetEventProb_();
		Room			NewRoom(RoomData, this);

		if (NewRoom.GetDungenEvent() != EDungeonEvent::Start
			&& NewRoom.GetDungenEvent() != EDungeonEvent::Boss)
		{
			NewRoom.SetDungenEvent(RoomEvent);
		}
		this->AddDungeonRooms(NewRoom);
	}
	// Room끼리 Door 뚫기
	this->SetRoomDoor(this->DungeonRooms_[0]->GetId());
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	Sleep(500);
	printf("던전 생성 완료!\n");
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
	printf("입장하시려면 엔터를 눌러주세요.");
	std::string	InputStr;
	std::getline(std::cin, InputStr);
}

void	Dungeon::ClearMap(void)
{
	for (std::vector<Room*>::iterator It = this->DungeonRooms_.begin();
		It != this->DungeonRooms_.end(); It++)
	{
		delete (*It);
		*It = nullptr;
	}
	this->DungeonRooms_.clear();
}

void	Dungeon::EnterDungeon(Character* InPlayer)
{
	Room*	NowRoom = this->FindStart_();

	if (NowRoom == nullptr)
	{
		return ;
	}
	this->bIsPlayer_ = true;
	std::string	InputStr;
	while (true)
	{
		this->PrintMiniMap(NowRoom->GetX(), NowRoom->GetY());
		PrintScreenClear(UIOffset::EventStatus);
		MySetCursorPosition(UIOffset::EventStatus.X, UIOffset::EventStatus.Y + 1);
		printf("[%s]", kDungeonEventName[static_cast<int>(NowRoom->GetDungenEvent())]);
		NowRoom->SetIsPlayer(true);
		// TODO
		// 방 이벤트 실행
		NowRoom->PlayerEnterRoom(InPlayer);
		// 플레이어 상태 확인해서 종료여부 결정
		if (InPlayer->GetHeathPoint() == 0 || NowRoom->GetDungenEvent() == EDungeonEvent::Boss)
		{
			break ;
		}
		// 살아있으면 다음 이동할 맵 입력하기
		do
		{
			this->PrintMiniMap(NowRoom->GetX(), NowRoom->GetY());
			PrintScreenClear(UIOffset::GamePrompt);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("이동할 수 있는 방향은 아래와 같습니다. 화살표에 해당하는 문자를 입력해주세요.");
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
			NowRoom->PrintDoor();
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
			if ((InputStr == "W" || InputStr == "w") && NowRoom->IsCanMove(ECommonDirection::Up))
			{
				NowRoom->SetIsPlayer(false);
				//NowRoom->SetIsClear(true);
				NowRoom = this->DungeonRooms_[NowRoom->GetNeighborId(ECommonDirection::Up)];
				break ;
			}
			else if ((InputStr == "A" || InputStr == "a") && NowRoom->IsCanMove(ECommonDirection::Left))
			{
				NowRoom->SetIsPlayer(false);
				//NowRoom->SetIsClear(true);
				NowRoom = this->DungeonRooms_[NowRoom->GetNeighborId(ECommonDirection::Left)];
				break;
			}
			else if ((InputStr == "S" || InputStr == "s") && NowRoom->IsCanMove(ECommonDirection::Down))
			{
				NowRoom->SetIsPlayer(false);
				//NowRoom->SetIsClear(true);
				NowRoom = this->DungeonRooms_[NowRoom->GetNeighborId(ECommonDirection::Down)];
				break;
			}
			else if ((InputStr == "D" || InputStr == "d") && NowRoom->IsCanMove(ECommonDirection::Right))
			{
				NowRoom->SetIsPlayer(false);
				//NowRoom->SetIsClear(true);
				NowRoom = this->DungeonRooms_[NowRoom->GetNeighborId(ECommonDirection::Right)];
				break;
			}
			else if (IsKeyMap(InputStr))
			{
				InPlayer->OpenCharacterMenu();
				//CharacterMenu(InputStr, InPlayer);
			}
		} while(true);
		// 이동하기
		PrintScreenClear(UIOffset::GamePrompt);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("플레이어가 이동합니다. 준비가 됐으면 엔터를 눌러주세요.");
		std::getline(std::cin, InputStr);
	}
	PrintScreenClear(UIOffset::GamePrompt);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	if (InPlayer->GetHeathPoint() != 0.0f)
	{
		printf("던전을 클리어 했습니다. 마을로 이동하려면 엔터를 눌러주세요.");
		this->bIsClear_ = true;
	}
	else
		printf("던전에서 도망쳤습니다. 마을로 이동하려면 엔터를 눌러주세요.");
	std::getline(std::cin, InputStr);
	this->bIsPlayer_ = false;
}

void	Dungeon::PrintMiniMap(int PosX, int PosY) const
{
	const Room* TargetRoom = this->GetDungeonRoom(PosX, PosY);
	if (!TargetRoom)
	{
		MyErrLog("Error: Dungeon PrintMiniMap에 알 수 없는 위치가 들어왔습니다.\n");
	}
	const int	Const_RoomPosX = TargetRoom->GetX();
	const int	Const_RoomPosY = TargetRoom->GetY();

	PrintScreenClear(UIOffset::MiniMap);
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y);
	printf("┌───────┐");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 1);
	printf("│");
	this->PrintMiniMapRoom(Const_RoomPosX - 1, Const_RoomPosY - 1);
	printf("││");
	this->PrintMiniMapRoom(Const_RoomPosX, Const_RoomPosY - 1);
	printf("││");
	this->PrintMiniMapRoom(Const_RoomPosX + 1, Const_RoomPosY - 1);
	printf("│");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 2);
	printf("│─  ─  ─│");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 3);
	printf("│");
	this->PrintMiniMapRoom(Const_RoomPosX - 1, Const_RoomPosY);
	printf("││");
	//this->PrintMiniMapRoom(Const_RoomPosX, Const_RoomPosY);
	printf("%c", this->MiniMapPlayer_);
	printf("││");
	this->PrintMiniMapRoom(Const_RoomPosX + 1, Const_RoomPosY);
	printf("│");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 4);
	printf("│─  ─  ─│");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 5);
	printf("│");
	this->PrintMiniMapRoom(Const_RoomPosX - 1, Const_RoomPosY + 1);
	printf("││");
	this->PrintMiniMapRoom(Const_RoomPosX, Const_RoomPosY + 1);
	printf("││");
	this->PrintMiniMapRoom(Const_RoomPosX + 1, Const_RoomPosY + 1);
	printf("│");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 6);
	printf("└───────┘");
}

void Dungeon::PrintMiniMap(const Room* InRoom) const
{
	if (!InRoom)
	{
		MyErrLog("Error: Dungeon PrintMiniMap에 알 수 없는 위치가 들어왔습니다.\n");
	}
	const int	Const_RoomPosX = InRoom->GetX();
	const int	Const_RoomPosY = InRoom->GetY();

	PrintScreenClear(UIOffset::MiniMap);
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y);
	printf("┌───────┐");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 1);
	printf("│");
	this->PrintMiniMapRoom(Const_RoomPosX - 1, Const_RoomPosY - 1);
	printf("││");
	this->PrintMiniMapRoom(Const_RoomPosX, Const_RoomPosY - 1);
	printf("││");
	this->PrintMiniMapRoom(Const_RoomPosX + 1, Const_RoomPosY - 1);
	printf("│");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 2);
	printf("│─  ─  ─│");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 3);
	printf("│");
	this->PrintMiniMapRoom(Const_RoomPosX - 1, Const_RoomPosY);
	printf("││");
	//this->PrintMiniMapRoom(Const_RoomPosX, Const_RoomPosY);
	printf("%c", this->MiniMapPlayer_);
	printf("││");
	this->PrintMiniMapRoom(Const_RoomPosX + 1, Const_RoomPosY);
	printf("│");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 4);
	printf("│─  ─  ─│");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 5);
	printf("│");
	this->PrintMiniMapRoom(Const_RoomPosX - 1, Const_RoomPosY + 1);
	printf("││");
	this->PrintMiniMapRoom(Const_RoomPosX, Const_RoomPosY + 1);
	printf("││");
	this->PrintMiniMapRoom(Const_RoomPosX + 1, Const_RoomPosY + 1);
	printf("│");
	MySetCursorPosition(UIOffset::MiniMap.X, UIOffset::MiniMap.Y + 6);
	printf("└───────┘");

}

void	Dungeon::PrintMiniMapRoom(int InPosX, int InPosY) const
{
	Room* TargetRoom = this->GetDungeonRoom(InPosX, InPosY);

	if (!TargetRoom)
		printf("%c", this->MiniMapNone_);
	else if ((TargetRoom->GetDungenEvent() == EDungeonEvent::EnemyEncounter
		|| TargetRoom->GetDungenEvent() == EDungeonEvent::Start)
		&& TargetRoom->GetIsClear())
		printf("%c", this->MiniMapClear_);
	else
		printf("%c", this->MiniMapSymbol_[static_cast<int>(TargetRoom->GetDungenEvent())]);
}

void Dungeon::PrintDungeonInfo(void) const
{
	MySetCursorPosition(UIOffset::GamePrompt.X - 2, UIOffset::GamePrompt.Y + UIOffset::GamePrompt.Height);
	printf("%*c", UIOffset::GamePrompt.Width, ' ');
	MySetCursorPosition(UIOffset::GamePrompt.X - 2, UIOffset::GamePrompt.Y + UIOffset::GamePrompt.Height);
	printf("현재 위치: 던전 [%s]", this->Name_.c_str());
}

EDungeonEvent	Dungeon::GetEventProb_(void) const
{
	//int	Prob = RandomNumGenerator(0, 99);
	int	Prob = static_cast<int>(GetProbability() * 100.0f);

	if (Prob < this->EnemyEncounterProb_)
	{
		return (EDungeonEvent::EnemyEncounter);
	}
	else if (Prob < this->HealProb_)
	{
		return (EDungeonEvent::Heal);
	}
	else if (Prob < this->ShopProb_)
	{
		return (EDungeonEvent::Shop);
	}
	else if (Prob < this->TrapProb_)
	{
		return (EDungeonEvent::Trap);
	}
	return (EDungeonEvent::Treasure);
}

//void	Dungeon::EnemyGenerator_(void)
//{
//	float	EnemyTotalWeight = 0;
//
//	for (int EnemyCount = 0; EnemyCount < this->EnemyWeightVec_.size(); EnemyCount++)
//	{
//		EnemyTotalWeight += this->EnemyWeightVec_[EnemyCount].second;
//	}
//	float	RandProb = GetProbability() * 100.0f;
//	float	TmpWeight = 0;
//	int		TotalLevel = 0;
//
//	while (TotalLevel < this->Level_)
//	{
//
//	}
//
//}

Room* Dungeon::FindStart_(void)
{
	for (auto Iter = this->DungeonRooms_.begin(); Iter != this->DungeonRooms_.end(); Iter++)
	{
		if ((*Iter)->GetDungenEvent() == EDungeonEvent::Start)
			return (*Iter);
	}
	MyErrLog("Error: Dungeon FindStart 던전 이벤트가 start인 방을 찾을 수 없습니다.\n");
	return (nullptr);
}
