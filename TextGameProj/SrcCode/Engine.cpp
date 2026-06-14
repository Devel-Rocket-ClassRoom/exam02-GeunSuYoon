#include "./Engine.h"

Engine::Engine(void)
	: UserCharacter_(new Character)
{
	ItemDatabase::GetInstance();
	EnemyDatabase::GetInstance();

	for (auto Iter = kTownDungeonTable.begin();
		Iter != kTownDungeonTable.end(); Iter++)
	{
		this->TownMap_[Iter->first] = new Town(Iter->first);
	}
	this->NowTown_ = this->TownMap_.find(ETownType::Elvenguard)->second;
}

Engine::~Engine(void)
{
	if (this->UserCharacter_)
	{
		delete this->UserCharacter_;
		this->UserCharacter_ = 0;
	}
	for (auto Iter = this->TownMap_.begin();
		Iter != this->TownMap_.end(); Iter++)
	{
		if (Iter->second)
			delete Iter->second;
		Iter->second = nullptr;
	}
	//this->NowTown_ = nullptr;
}

// Getter
Character*	Engine::GetUserCharacter(void) const
{
	return (this->UserCharacter_);
}

TTownMap	Engine::GetTowns(void) const
{
	return (this->TownMap_);
}

Town* Engine::GetNowTown(void) const
{
	return (this->NowTown_);
}

void	Engine::SetNowTown_(Town* NowTown)
{
	this->NowTown_ = NowTown;
}

// public 일반 멤버 함수
void	Engine::Run(void)
{
	PrintStartGame_();
	InitGameSetting_();
	while (true)
	{
		this->NowEngineState_ = EEngineState::None;
		this->NowTown_->PrintTownInfo();
		PrintScreenClear(UIOffset::GameScreen);
		PrintScreenClear(UIOffset::EventVisual);
		EEngineState	SelectedMenu = SelectGameMenu_();
		switch (SelectedMenu)
		{
		case (EEngineState::Dungeon):
		{
			SelectDungeon_();
			break ;
		}
		case (EEngineState::Shop):
		{
			SelectShop_();
			break;
		}
		case (EEngineState::MoveTown):
		{
			SelectMoveTown_();
			break;
		}
		case (EEngineState::GameEnd):
		{
			if (SelectGameEnd())
				return ;
			break;
		}
		default:
		{
			MyErrLog("Error: Engine PrintTownPrompt_에 알 수 없는 값이 입력통과됐습니다.\n");
			break;
		}
		}
		this->NowEngineState_ = EEngineState::None;
	}
}

// protected 일반 멤버 함수
void	Engine::InitGameSetting_(void)
{
	PrintTotalOutline();
	PrintEvent(kSeria);
	bool			IsPlayerReady = false;
	nlohmann::json	SelectedCharacterData;
	std::string		SelectedUserName;
	while (!IsPlayerReady)
	{
		PrintScreenClear(UIOffset::GamePrompt);
		SelectedCharacterData = InitUserClass_();
		SelectedUserName = InitUserName_();
		if (SelectedCharacterData == NULL)
		{
			continue ;
		}
		Sleep(500);
		PrintScreenClear(UIOffset::GamePrompt);
		this->UserCharacter_->SetCharacterInit(SelectedCharacterData, SelectedUserName);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		printf("플레이어 직업: %s", kUserClassNameKr[static_cast<int>(this->UserCharacter_->GetClass())]);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("플레이어 이름: %s", this->UserCharacter_->GetName().c_str());
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("게임을 시작하시겠습니까? 시작하시려면 'Y'/'y'를 눌러주세요: ");
		std::string	InputStr;
		std::getline(std::cin, InputStr);
		if (InputStr == "Y" || InputStr == "y")
			IsPlayerReady = true;
	}
	//std::string	TmpStr;
}

nlohmann::json	Engine::InitUserClass_(void)
{
	// 선택 가능한 직업 클래스 띄우기
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	printf("직업을 정해 아래 숫자에 맞춰 입력해주세요.");
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
	printf("1. 귀검사			2. 거너(개발중)		3. 마법사(개발중)");
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	std::string	InputStr;

	std::getline(std::cin, InputStr);
	while (InputStr != "1")
	{
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		printf("%*c", UIOffset::GamePrompt.Width - 1, ' ');
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("%*c", UIOffset::GamePrompt.Width - 1, ' ');
		if (InputStr == "2" || InputStr == "3")
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("%*c", UIOffset::GamePrompt.Width - 1, ' ');
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("개발중인 캐릭터입니다. 다시 선택해주세요. ");
		}
		else
		{
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("%*c", UIOffset::GamePrompt.Width - 1, ' ');
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("잘못 입력하셨습니다. 다시 선택해주세요. ");
		}
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
	}
	std::string		CharacterMapPath = std::string(kCharacterPath) + "/" + kUserClassNameEngTable.find(static_cast<EUserClass>(atoi(InputStr.c_str()) - 1))->second + "/Character_00" + InputStr[0] + ".json";
	std::ifstream	CharacterFile(CharacterMapPath);

	if (!CharacterFile.is_open())
	{
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		MyErrLog("Error: Engine InitGameSetting에 알 수 없는 캐릭터 파일이 들어왔습니다.\n");
		return (NULL);
	}
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
	printf("%s를 선택하셨습니다.\n", kUserClassNameKr[static_cast<int>(InputStr[0] - '1')]);
	nlohmann::json	CharacterData;

	CharacterFile >> CharacterData;
	CharacterFile.close();
	return (CharacterData);
}

std::string	Engine::InitUserName_(void)
{
	std::string	InputStr = "";

	while (InputStr.size() == 0)
	{
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 4);
		printf("플레이어 이름을 설정해주세요: ");
		std::getline(std::cin, InputStr);
	}
	return (InputStr);
}

void	Engine::SelectDungeon_(void)
{
	std::string	InputStr;

	this->NowEngineState_ = EEngineState::Dungeon;
	PrintScreenClear(UIOffset::GamePrompt);
	this->NowTown_->PrintDungeonList();
	int	SelectedDungeon = -1;
	do
	{
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		ClearOneLine(UIOffset::GamePrompt, 1);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("들어가실 던전을 선택해주세요. 잘못 입력하면 취소됩니다. ");
		std::getline(std::cin, InputStr);
		SelectedDungeon = atoi(InputStr.c_str());
	} while (SelectedDungeon > this->NowTown_->GetDungeonMap().size() || SelectedDungeon < 0);
	if (SelectedDungeon)
	{
		if (this->NowTown_->GetDungeonMap()[static_cast<EDungeonType>(SelectedDungeon)]->GetIsOpen())
		{
			this->NowTown_->IntotheDungeon(this->UserCharacter_, static_cast<EDungeonType>(SelectedDungeon));
		}
	}
	return ;
}

void	Engine::SelectShop_(void)
{
	this->NowEngineState_ = EEngineState::Shop;
	Shop::EnterShop(this->UserCharacter_, NowTown_->GetTownType(), EShopType::Town);
}

bool	Engine::SelectGameEnd(void)
{
	PrintScreenClear(UIOffset::GamePrompt);
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	printf("정말 게임을 종료하시겠습니까? 모든 데이터는 게임 종료시 리셋됩니다.");
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 3);
	printf("게임을 종료하시려면 아무 문자를 입력한 상태로 엔터를 눌러주세요.");
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 4);
	std::string	Tmp;
	std::getline(std::cin, Tmp);
	if (Tmp.size())
	{
		this->NowEngineState_ = EEngineState::GameEnd;
		return (true);
	}
	return (false);
}

EEngineState	Engine::SelectGameMenu_(void) const
{
	this->UserCharacter_->PrintStatMini();
	PrintScreenClear(UIOffset::GamePrompt);
	std::string	InputStr = "0";
	//MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	//printf("아래 번호에 맞춰 할 작업을 고르세요.\n");
	//MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
	//printf("1. 던전 탐험		2. 상점 이용		3. 마을 변경(개발 중)	4. 게임 종료");
	//MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	//std::getline(std::cin, InputStr);
	do
	{
		//std::getline(std::cin, InputStr);
		if (IsKeyMap(InputStr))
		{
			this->UserCharacter_->OpenCharacterMenu();
		}
		PrintScreenClear(UIOffset::GamePrompt);
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
		printf("아래 번호에 맞춰 할 작업을 고르세요.\n");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
		printf("1. 던전 탐험		2. 상점 이용		3. 게임 종료");
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
		std::getline(std::cin, InputStr);
	} while ((InputStr != "1" && InputStr != "2" && InputStr != "3") || IsKeyMap(InputStr));
	return (static_cast<EEngineState>(atoi(InputStr.c_str()) - 1));
}

// 게임 시작 시 출력 화면
void	Engine::PrintStartGame_(void)
{
	//system("mode con: cols=열숫자 lines=행숫자");
	std::string	Tmp;
	printf("%s", kGameStartLogo);
	printf("원활한 게임 플레이를 위해 전체화면으로 만들어주세요.\n");
	printf("시작 하시려면 아무 키를 입력하세요.\n");
	std::getline(std::cin, Tmp);
	PrintScreenClear(UIOffset::GamePromptOutline);
}

void	Engine::PrintPlayerMiniStat_(void) const
{
	MySetCursorPosition(UIOffset::GamePrompt.X - 2, UIOffset::GamePrompt.Y - 1);
	this->UserCharacter_->PrintStatMini();
}
