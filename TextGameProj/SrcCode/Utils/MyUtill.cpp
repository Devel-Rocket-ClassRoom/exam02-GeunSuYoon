#include "./MyUtill.h"

float	GetProbability(void);
int		RandomNumGenerator(int Min, int Max);
void	MySetCursorPosition(int PosX, int PosY);
COORD	GetCurrentCursorPosition(void);
void	PrintTotalOutline(void);
void	PrintOutLine(TOffset Offset);
void	PrintScreenClear(SOffset Offset);
void	PrintEvent(const char* Ascii);
void	PrintAsciiRect(SOffset Offset, const char* Ascii);
void	ClearOneLine(TOffset InOffset, int InY);

float	GetProbability(void)
{
	return (static_cast<float>(rand()) / (static_cast<float>(RAND_MAX) + 1.0f));
}

int		RandomNumGenerator(int Min, int Max)
{
	return (Min + (rand() % (Max - Min + 1)));
}

void	MySetCursorPosition(int PosX, int PosY)
{
	HANDLE	NowConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD	Pos;

	Pos.X = PosX;
	Pos.Y = PosY;
	SetConsoleCursorPosition(NowConsole, Pos);
}

COORD	GetCurrentCursorPosition(void)
{
	HANDLE						NowConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO	NowCsbi;

	GetConsoleScreenBufferInfo(NowConsole, &NowCsbi);
	return (NowCsbi.dwCursorPosition);
}

// 메인 게임 화면과 프롬프트 테두리 따는 함수
void	PrintTotalOutline(void)
{
	PrintOutLine(UIOffset::GameScreenOutline);
	PrintOutLine(UIOffset::GamePromptOutline);
}

// 정확히 offset의 테두리 부분에만 선을 그리는 함수.
void	PrintOutLine(SOffset Offset)
{
	//COORD	NowCursor = GetCurrentCursorPosition();
	MySetCursorPosition(Offset.X, Offset.Y);
	printf("%s", kOutlineTopLeftCorner);
	for (int WidthCount = 0; WidthCount < Offset.Width - 2; WidthCount++)
		printf("%s", kOutlineHorizontal);
	printf("%s", kOutlineTopRightCorner);
	//printf("\n");
	for (int HeightCount = 0; HeightCount < Offset.Height - 2; HeightCount++)
	{
		MySetCursorPosition(Offset.X, Offset.Y + 1 + HeightCount);
		printf("%s", kOutlineVertical);
		MySetCursorPosition(Offset.X + Offset.Width - 1, Offset.Y + 1 + HeightCount);
		printf("%s", kOutlineVertical);
	}
	MySetCursorPosition(Offset.X, Offset.Y + Offset.Height - 1);
	printf("%s", kOutlineBottomLeftCorner);
	for (int WidthCount = 0; WidthCount < Offset.Width - 2; WidthCount++)
		printf("%s", kOutlineHorizontal);
	printf("%s", kOutlineBottomRightCorner);
	//printf("\n");
	//MySetCursorPosition(NowCursor.X, NowCursor.Y);
}

void	PrintScreenClear(SOffset Offset)
{
	for (int HeightCount = 0; HeightCount < Offset.Height; HeightCount++)
	{
		MySetCursorPosition(Offset.X, Offset.Y + HeightCount);
		printf("%*c", Offset.Width - 1, ' ');
	}
}

void	PrintEvent(const char* Ascii)
{
	PrintOutLine(UIOffset::EventVisualOutline);
	PrintAsciiRect(UIOffset::EventVisual, Ascii);
}

void	PrintAsciiRect(SOffset Offset, const char* Ascii)
{
	int	PrintX = Offset.X;
	int	PrintY = Offset.Y;

	MySetCursorPosition(PrintX, PrintY);
	for (size_t AsciiCount = 0; Ascii[AsciiCount]; AsciiCount++)
	{
		if (Ascii[AsciiCount] == '\n')
		{
			PrintX = Offset.X;
			PrintY++;
			if (PrintY == Offset.Height + Offset.Y)
				break;
			MySetCursorPosition(PrintX, PrintY);
			continue;
		}
		printf("%c", Ascii[AsciiCount]);
		//MySetCursorPosition(PrintX++, PrintY);
	}
}

void	ClearOneLine(TOffset InOffset, int InY)
{
	MySetCursorPosition(UIOffset::GamePrompt.X, UIOffset::GamePrompt.Y + InY);
	printf("%*c", InOffset.Width - 1, ' ');
}

float	CalcDamage(float InDamage, float InDefence)
{
	return (InDamage * 100.0f / (InDefence + 100.0f));
}

float	GetRandomDamage(float Damage)
{
	static std::random_device rd;
	static std::mt19937 gen(rd());
	float				NDDamge = Damage * 0.1f;
	float				Result = 0.0f;

	NDDamge = NDDamge < 0.5f ? 0.5f : NDDamge;
	std::normal_distribution<double> dist(Damage, 0.1f * Damage);


	do
	{
		Result = static_cast<int>(std::round(dist(gen)));
	} while (Result < Damage - 0.1f * Damage || Result > Damage + 0.1f * Damage);
	Result = std::floor(Result * 10.0f) / 10.0f;

	return Result;
}

nlohmann::json	ReadJsonFile(const std::string& InPath)
{
	std::ifstream	InFile(InPath);
	nlohmann::json	OutData;

	if (InFile.is_open())
	{
		InFile >> OutData;
		InFile.close();
	}
	else
	{
		MyErrLog("Error: ReadJsonFile에 알 수 없는 Path가 들어왔습니다.");
		OutData = NULL;
	}
	return (OutData);
}

nlohmann::json ReadJsonFile(const std::filesystem::path& InPath)
{
	std::ifstream	InFile(InPath);
	nlohmann::json	OutData;

	if (InFile.is_open())
	{
		InFile >> OutData;
		InFile.close();
	}
	else
	{
		MyErrLog("Error: ReadJsonFile에 알 수 없는 Path가 들어왔습니다.");
		OutData = NULL;
	}
	return (OutData);
}

void	MyErrLog(const std::string& Msg)
{
	std::string FileName = std::string(kErrorLogPath) + "/Error_" + GetDateString() + ".log";
	std::ofstream ErrFile(FileName, std::ios::app);

	if (!ErrFile.is_open())
	{
		return;
	}

	time_t Now = time(nullptr);

	tm LocalTime;
	localtime_s(&LocalTime, &Now);

	ErrFile << '['
		<< std::put_time(&LocalTime, "%Y-%m-%d %H:%M:%S")
		<< "] "
		<< Msg
		<< '\n';
	ErrFile.close();
}

std::string GetDateString()
{
	time_t Now = time(nullptr);

	tm LocalTime;
	localtime_s(&LocalTime, &Now);

	std::stringstream SS;

	SS << std::put_time(&LocalTime, "%Y%m%d");

	return SS.str();
}

EEnemyTypeClass	EnemyTypeClassMapper(const std::string& InTypeStr)
{
	auto Iter = kEnemyNameTypeClassTable.find(InTypeStr);

	if (Iter != kEnemyNameTypeClassTable.end())
		return (Iter->second);
	return (EEnemyTypeClass::None);
}

bool	IsKeyMap(const std::string& InStr)
{
	if (InStr.size() != 1)
		return false;
	if (strchr(kKeyMapCharMenu, InStr[0]))
	{
		return (true);
	}
	//if (strchr(kKeyMapInventory, InStr[0])
	//	|| strchr(kKeyMapSkill, InStr[0])
	//	|| strchr(kKeyMapStatus, InStr[0]))
	//	return (true);
	return (false);
}

bool IsYes(const std::string& InStr)
{
	if (InStr.size() != 1)
		return false;
	if (strchr(kKeyMapYes, InStr[0]))
	{
		return (true);
	}
	return false;
}
