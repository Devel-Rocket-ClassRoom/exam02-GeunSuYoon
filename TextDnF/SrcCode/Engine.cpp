#include "./Engine.h"

Engine::Engine(void)
	: UserCharacter_(new Character)
{
	// 싱글톤 데이터베이스 초기화
	ItemDatabase::GetInstance();
	EnemyDatabase::GetInstance();

	// 모든 마을 생성
	for (auto Iter = kTownDungeonTable.begin();
		Iter != kTownDungeonTable.end(); Iter++)
	{
		this->TownMap_[Iter->first] = new Town(Iter->first);
	}

	// 시작 마을 설정
	this->NowTown_ = this->TownMap_.find(ETownType::Elvenguard)->second;
}

Engine::~Engine(void)
{
	// 플레이어 삭제
	if (this->UserCharacter_)
	{
		delete this->UserCharacter_;
		this->UserCharacter_ = 0;
	}

	// 생성된 모든 마을 삭제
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
Character* Engine::GetUserCharacter(void) const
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

// 게임 메인 루프
void	Engine::Run(void)
{
	PrintStartGame_();
	InitGameSetting_();

	while (true)
	{
		// 현재 상태 초기화
		this->NowEngineState_ = EEngineState::None;

		// 현재 마을 정보 출력
		this->NowTown_->PrintTownInfo();

		// 화면 정리
		PrintScreenClear(UIOffset::GameScreen);
		PrintScreenClear(UIOffset::EventVisual);

		// 게임 클리어
		if (this->NowTown_->IsAllClear())
		{
			PrintScreenClear(UIOffset::GamePrompt);
			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("엘븐가드 던전을 모두 클리어하셨습니다! 고생하셨습니다.");
			return ;
		}

		// 플레이어 행동 선택
		EEngineState	SelectedMenu = SelectGameMenu_();
		// 장비를 바꾸는 등 행위를 하면 최대 체력, 마나가 바뀔 수 있음
		this->UserCharacter_->RecorverHP(this->UserCharacter_->GetMaxHeathPoint());
		this->UserCharacter_->RecorverMP(this->UserCharacter_->GetMaxManaPoint());
		this->UserCharacter_->PrintStatMini();
		switch (SelectedMenu)
		{
		case (EEngineState::Dungeon):
		{
			SelectDungeon_();
			break;
		}
		case (EEngineState::Shop):
		{
			SelectShop_();
			break;
		}
		case (EEngineState::GameEnd):
		{
			if (SelectGameEnd())
				return;
			break;
		}
		default:
		{
			MyErrLog("Error: Engine PrintTownPrompt_에 알 수 없는 값이 입력통과됐습니다.\n");
			break;
		}
		}

		// 작업 종료 후 상태 초기화
		this->NowEngineState_ = EEngineState::None;
	}
}

// 게임 시작 전 플레이어 생성 및 초기 설정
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

		// 직업 선택
		SelectedCharacterData = InitUserClass_();

		// 이름 입력
		SelectedUserName = InitUserName_();

		if (SelectedCharacterData == NULL)
		{
			continue;
		}

		Sleep(500);

		PrintScreenClear(UIOffset::GamePrompt);

		// 캐릭터 초기화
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

// 플레이어 직업 선택
nlohmann::json	Engine::InitUserClass_(void)
{
	// 선택 가능한 직업 클래스 출력
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
	printf("직업을 정해 아래 숫자에 맞춰 입력해주세요.");

	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
	printf("1. 귀검사			2. 거너(개발중)		3. 마법사(개발중)");

	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
	std::string	InputStr;

	std::getline(std::cin, InputStr);

	// 현재는 귀검사만 선택 가능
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

	// 선택된 직업의 JSON 파일 경로 생성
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

	// 캐릭터 데이터 로드
	CharacterFile >> CharacterData;
	CharacterFile.close();

	return (CharacterData);
}

// 플레이어 이름 입력
std::string	Engine::InitUserName_(void)
{
	std::string	InputStr = "";

	// 빈 문자열은 허용하지 않음
	while (InputStr.size() == 0)
	{
		MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 4);
		printf("플레이어 이름을 설정해주세요: ");
		std::getline(std::cin, InputStr);
	}

	return (InputStr);
}

// 던전 선택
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

	// 0은 취소
	if (SelectedDungeon)
	{
		// 개방된 던전만 입장 가능
		if (this->NowTown_->GetDungeonMap()[static_cast<EDungeonType>(SelectedDungeon)]->GetIsOpen())
		{
			this->NowTown_->IntotheDungeon(this->UserCharacter_, static_cast<EDungeonType>(SelectedDungeon));
		}
	}

	return;
}

// 마을 상점 입장
void	Engine::SelectShop_(void)
{
	this->NowEngineState_ = EEngineState::Shop;
	Shop::EnterShop(this->UserCharacter_, NowTown_->GetTownType(), EShopType::Town);
}

// 게임 종료 여부 확인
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

// 메인 메뉴 선택
EEngineState	Engine::SelectGameMenu_(void) const
{
	this->UserCharacter_->PrintStatMini();

	PrintScreenClear(UIOffset::GamePrompt);

	std::string	InputStr = "0";

	do
	{
		// 단축키 입력 시 캐릭터 메뉴 오픈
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

		if (InputStr == std::string(kUnlockCode))
		{
			PrintScreenClear(UIOffset::GamePrompt);

			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 1);
			printf("레벨을 10까지 올리고 모든 던전을 개방합니다.");

			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + 2);
			printf("이 설정은 되돌릴 수 없습니다. 진행하시려면 [Y]를 입력해주세요.");

			MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y);
			std::getline(std::cin, InputStr);
			if (IsYes(InputStr))
			{
				this->UserCharacter_->Unlock();
				this->NowTown_->Unlock();
			}
		}
	} while ((InputStr != "1" && InputStr != "2" && InputStr != "3") || IsKeyMap(InputStr));

	return (static_cast<EEngineState>(atoi(InputStr.c_str()) - 1));
}

// 게임 시작 화면 출력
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

// 플레이어 간략 스탯 출력
void	Engine::PrintPlayerMiniStat_(void) const
{
	MySetCursorPosition(UIOffset::GamePrompt.X - 2, UIOffset::GamePrompt.Y - 1);
	this->UserCharacter_->PrintStatMini();
}