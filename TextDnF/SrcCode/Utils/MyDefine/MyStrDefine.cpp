#include "./MyStrDefine.h"

// Json 파일 폴더 경로
const char* const	kCharacterPath = "./JsonFile/CharacterFile";
const char* const	kEnemyPath = "./JsonFile/EnemyFile";
const char* const	kItemPath = "./JsonFile/ItemFile";
const char* const	kItemConsumPath = "./JsonFile/ItemFile";
const char* const	kItemEquipPath = "/Equip";
const char* const	kItemEquipArmorPath = "/Armor";
const char* const	kItemEquipWeaponPath = "/Weapon";
const char* const	kItemOtherPath = "/Other";
const char* const	kMapPath = "./JsonFile/MapFile";
const char* const	kMapFileName = "/map_00";
const char* const	kErrorLogPath = "./Log";

// 문자열 입력할 때 바로 매핑할 특수 키들.
// Yes
const char* const kKeyMapYes = "Yy";
// 캐릭터 메뉴 입장
const char* const kKeyMapCharMenu = "Pp";
// 캐릭터 스테이터스 출력
const char* const kKeyMapStatus = "Mm";
// 캐릭터 인벤토리 출력
const char* const kKeyMapInventory = "Ii";
// 캐릭터 스킬 목록 출력
const char* const kKeyMapSkill = "Kk";

// 유저 직업 이름. MyEnumDefine.h의 EUserClass와 대응된다.
const char* const	kUserClassNameKr[] =
{
	"귀검사",
	"거너",
	"마법사",
	"None",
};

const char* const	kUserClassNameEng[] =
{
	"None",
	"Slayer",
	"Gunner",
	"Mage",
};

const char* const	kDamageEffectName[] =
{
	"None",
	"Bleeding",
	"Burn",
	"Shock",
	"Poison",
};

const char* const	kDamageEffectNameKr[] =
{
	"없음",
	"출혈",
	"화상",
	"감전",
	"중독",
};

const char* const	kElementName[] =
{
	"None",
	"Fire",
	"Water",
	"Light",
	"Shadow",
};

const char* const	kElementNameKr[] =
{
	"무",
	"화",
	"수",
	"암",
	"명",
};

const char* const	kSkillTypeName[] =
{
	"Damage",
	"Buff",
};

const char* const	kSkillDamageTargetTypeName[] =
{
	"Single",
	"Multi",
};

const char* const	kSkillDamageTargetTypeNameKr[] =
{
	"단체",
	"단일",
};

const char* const	kItemEquipTypeName[] =
{
	"Weapon",
	"Armor",
};

const char* const	kItemAromorTypeName[] =
{
	"Cloth",
	"Leather",
	"Light Armor",
	"Heavy Armor",
	"Plate",
};

const char* const	kDungeonNameFilePath[] =
{
	"/InitDungeonName",
	"/Dungeon00_Mirkwood",
	"/Dungeon01_Thunderland",
	"/Dungeon02_PoisonThunderland",
	"/Dungeon03_MirkwoodFrost",
	"/Dungeon04_Grakqarak",
	"/Dungeon05_BlazingGrakqarak",
};

const char* const	kDungeonName[] =
{
	"Init",
	"머크우드",
	"선더랜드",
	"포이즌 선더랜드",
	"프로스트 머크우드",
	"그락카락",
	"불타는 그락카락",
};

const char* const	kTownNameFilePath[]
{
	"Elvenguard",
	"Init",
};

const char* const	kTownName[]
{
	"엘븐가드",
	"Init",
};

const char* const	kDungeonEventName[]
{
	"Normal",	// 아무것도 없는 던전 상태
	"전투",		// 적 조우
	"회복",		// 회복
	"상점",		// 상점
	"함정",		// 함정
	"보물",		// 보물
	"시작지점",	// 시작지점
	"보스",		// 보스방
};

const char* const	kEnemyTypeName[]
{
	"Goblin",
	"Lugaru",
	"Tau",
	"Human",
};

const char* const	kEnemyTypeClassName[]
{
	// 고블린 클래스
	"고블린",			// 고블린
	"고블린 투척병",	// 고블린 투척병
	"힐가브",			// 힐가브
	"시가브",			// 시가브
	"플래그 힐가브",	// 플래그 힐가브
	"플래그 시가브",	// 플래그 시가브
	"고블린 십장",	// 고블린 십장
	"고블린 투척 십장",// 고블린 투척병 십장
	"전격의 키놀",	// 전격의 키놀
	// 루가루 클래스
	"루가루",		// 루가루
	"쿠로가루",	// 쿠로가루
	"시로가루",	// 시로가루
	"정원사 랄",	// 정원사 랄
	"펜릴",		// 펜릴
	// 타우 클래스
	"타우 아미",		// 타우 아미
	"타우 비스트",	// 타우 비스트
	"타우 가드",		// 타우 가드
	"타우 어썰터",	// 타우 어썰터
	"타우 캡틴",		// 타우 캡틴
	"타우 왕 샤우타",	// 타우 왕 샤우타
	// 인간 클래스
	"결빙의 케라하",
	"화염의 비노슈",
};

const char* const	kItemTypeName[]
{
	"none",
	"consum",
	"equip",
	"other",
};
