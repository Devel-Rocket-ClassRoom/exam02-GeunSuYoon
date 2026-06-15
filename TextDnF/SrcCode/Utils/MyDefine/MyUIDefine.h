#pragma once

const int	kGameScreenWidth = 128;
const int	kGameScreenMainHeight = 32;
const int	kGameScreenPromptHeight = 20;
const int	kGameScreenTerm = 2;
// 화면에 print할 때 offset 구조체 정의
typedef struct SOffset
{
	int	X;
	int	Y;
	int	Width;
	int	Height;
}	TOffset;
// 출력 offset 목록
namespace UIOffset
{
	const SOffset GameScreenEnd = { 0, kGameScreenMainHeight + kGameScreenPromptHeight,
		0, 0 };

	const SOffset GameScreenOutline = { 0, 0,
		kGameScreenWidth, kGameScreenMainHeight };
	const SOffset GameScreen = { 1, 1,
		kGameScreenWidth / 2 - 2 * kGameScreenTerm, kGameScreenMainHeight - 2 };

	const SOffset MiniMap = { 1, 1, 9, 7 };
	const SOffset MyStatus = { kGameScreenTerm,	kGameScreenMainHeight - kGameScreenTerm - 10,
		30, 10 };
	//const TOffset DivideLine = { 0, 20, 34, 1 };
	const SOffset GamePromptOutline = { 0, kGameScreenMainHeight,
		kGameScreenWidth, kGameScreenPromptHeight };
	const SOffset GamePrompt = { kGameScreenTerm + kGameScreenTerm, kGameScreenMainHeight + kGameScreenTerm,
		kGameScreenWidth - 2 * kGameScreenTerm, kGameScreenPromptHeight - 2 * kGameScreenTerm };

	const SOffset EventVisualOutline = { kGameScreenWidth / 2, 0,
		kGameScreenWidth / 2, kGameScreenMainHeight };
	const SOffset EventVisual = { kGameScreenWidth / 2 + kGameScreenTerm, kGameScreenTerm,
		kGameScreenWidth / 2 - 2 * kGameScreenTerm, kGameScreenMainHeight - 2 * kGameScreenTerm };
	const SOffset EventStatus = { kGameScreenWidth / 2 + kGameScreenTerm, kGameScreenTerm,
		30, 10 };
}
