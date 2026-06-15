#include "./SrcCode/Utils/MyInclude.h"
#include "./SrcCode/Engine.h"

int main()
{
	Engine	GameEngine;
	std::string	ConsoleWidth = std::to_string(kGameScreenWidth + 2);
	std::string	ConsoleHeight = std::to_string(kGameScreenMainHeight + kGameScreenPromptHeight + 2);
	std::string	ConsoleSizeControlStr = "mode con cols=" + ConsoleWidth + " lines=" + ConsoleHeight;
	
	system(ConsoleSizeControlStr.c_str());
	HWND consoleWindow = GetConsoleWindow();
	if (consoleWindow != NULL) {
		LONG style = GetWindowLong(consoleWindow, GWL_STYLE);
		style &= ~WS_THICKFRAME;
		style &= ~WS_MAXIMIZEBOX;
		SetWindowLong(consoleWindow, GWL_STYLE, style);
	}
	srand(static_cast<unsigned int>(time(NULL)));
	GameEngine.Run();
	MySetCursorPosition(UIOffset::GameScreenEnd.X, UIOffset::GameScreenEnd.Y);
	return (0);
}
