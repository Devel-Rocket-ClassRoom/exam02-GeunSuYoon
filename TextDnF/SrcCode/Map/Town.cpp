#include "./Town.h"

Town::~Town()
{
	for (auto It = this->DungeonMap_.begin();
		It != this->DungeonMap_.end(); It++)
	{
		if (It->second)
			delete (It->second);
		It->second = nullptr;
	}
}

Town::Town(ETownType TownType)
	:TownType_(TownType)
{
	if (TownType == ETownType::Init)
	{
		MyErrLog("Error: Town ETownType 생성자에 Init이 들어왔습니다\n");
		return ;
	}
	auto It = kTownDungeonTable.find(TownType);

	if (It == kTownDungeonTable.end())
	{
		MyErrLog("Error: Town ETownType 생성자에 알 수 없는 값이 들어왔습니다.\n");
		return;
	}
	const std::vector<EDungeonType>& TownDungeonTypes = It->second;

	// 마을에 속한 던전 전체 생성
	for (size_t DungeonTypeCount = 0;
		DungeonTypeCount < TownDungeonTypes.size(); DungeonTypeCount++)
	{
		EDungeonType DungeonType = TownDungeonTypes[DungeonTypeCount];

		this->DungeonMap_[DungeonType] = new Dungeon(DungeonType, TownType);
		if (!DungeonTypeCount)
			this->DungeonMap_[DungeonType]->OpenDungeon();
	}
	this->TownName_ = kTownName[static_cast<int>(TownType)];
}

// Getter
ETownType	Town::GetTownType(void) const
{
	return (this->TownType_);
}

const std::string& Town::GetTownName(void) const
{
	return (this->TownName_);
}

TDungeonMap	Town::GetDungeonMap(void) const
{
	return (this->DungeonMap_);
}

bool	Town::GetIsDungeonActive(void) const
{
	return (this->IsDungeonActive_);
}

bool	Town::GetIsTownOpen(void) const
{
	return (this->IsTownOpen_);
}

// 던전 입장 함수
void	Town::IntotheDungeon(Character* InPlayer, EDungeonType InDungeonType)
{
	int	MapVal = RandomNumGenerator(0, 5);
	std::string	MapFileName = std::string(kMapPath) + "/"
		+ kTownNameFilePath[static_cast<int>(this->TownType_)]
		+ kDungeonNameFilePath[static_cast<int>(InDungeonType)]
		+ std::string(kMapFileName) + std::to_string(MapVal) + ".json";
	std::ifstream	MapFile(MapFileName);

	if (!MapFile.is_open())
	{
		MyErrLog("Error: Town StartDungeon이 맵파일을 열 수 없습니다.\n");
		return ;
	}
	nlohmann::json	MapData;

	MapFile >> MapData;
	MapFile.close();
	// 던전 구조 생성 후 나온다
	this->DungeonMap_[InDungeonType]->GenerateMap(MapData);
	this->DungeonMap_[InDungeonType]->PrintDungeonInfo();
	this->DungeonMap_[InDungeonType]->EnterDungeon(InPlayer);
	this->DungeonMap_[InDungeonType]->ClearMap();
	// 플레이어가 상태 초기화
	InPlayer->RecorverHP(InPlayer->GetMaxHeathPoint());
	InPlayer->RecorverMP(InPlayer->GetMaxManaPoint());
	InPlayer->ResetDamageEffectState();
	InPlayer->ClearBuff();
	if (this->DungeonMap_[InDungeonType]->GetIsClear()
		&& this->DungeonMap_.find(static_cast<EDungeonType>(static_cast<int>(InDungeonType) + 1)) != this->DungeonMap_.end())
	{
		this->DungeonMap_.find(static_cast<EDungeonType>(static_cast<int>(InDungeonType) + 1))->second->OpenDungeon();
	}
}

// Setter
void	Town::SetTownType_(ETownType TownType)
{
	this->TownType_ = TownType;
}

void	Town::SetTownName_(const std::string& TownName)
{
	this->TownName_ = TownName;
}

void	Town::SetIsDungeonActive_(bool IsDungeonActive)
{
	this->IsDungeonActive_ = IsDungeonActive;
}

void	Town::SetIsTownOpen_(bool IsTownOpen)
{
	this->IsTownOpen_ = IsTownOpen;
}

void Town::PrintTownInfo(void) const
{
	MySetCursorPosition(UIOffset::GamePrompt.X - 2, UIOffset::GamePrompt.Y + UIOffset::GamePrompt.Height);
	printf("%*c", UIOffset::GamePrompt.Width, ' ');
	MySetCursorPosition(UIOffset::GamePrompt.X - 2, UIOffset::GamePrompt.Y + UIOffset::GamePrompt.Height);
	printf("현재 위치: 마을 [%s]", this->TownName_.c_str());
}

bool Town::IsAllClear(void) const
{
	for (auto Iter = this->DungeonMap_.begin(); Iter != this->DungeonMap_.end(); Iter++)
	{
		if (!Iter->second->GetIsClear())
			return (false);
	}
	return (true);
}

// 던전 목록 출력. 아직 안 열린 던전은 출력되지 않는다
void	Town::PrintDungeonList(void) const
{
	auto It = kTownDungeonTable.find(this->TownType_);

	const std::vector<EDungeonType>& TownDungeonTypes = It->second;

	for (size_t DungeonTypeCount = 0;
		DungeonTypeCount < TownDungeonTypes.size(); DungeonTypeCount++)
	{
		EDungeonType	DungeonType = TownDungeonTypes[DungeonTypeCount];
		auto			Iter = this->DungeonMap_.find(DungeonType);

		if (!Iter->second->GetIsOpen())
			break ;
		MySetCursorPosition(UIOffset::GamePrompt.X + kPromptAThird * (static_cast<int>(DungeonTypeCount) % 3),
			UIOffset::GamePrompt.Y + 1 + (static_cast<int>(DungeonTypeCount) / 3) + 1);
		if (Iter != this->DungeonMap_.end())
			printf("%zu. [lv.%d %s]", DungeonTypeCount + 1, Iter->second->GetLevel(), Iter->second->GetName().c_str());
		else
			printf("%zu. [Error]", DungeonTypeCount + 1);
	}
}

void	Town::Unlock(void)
{
	for (auto Iter = this->DungeonMap_.begin(); Iter != this->DungeonMap_.end(); Iter++)
	{
		Iter->second->OpenDungeon();
	}
}