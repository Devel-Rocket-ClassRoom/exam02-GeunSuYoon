#pragma once

// 공통
// 공격 속성
enum class ECommonElement
{
	Fire,	// 화
	Water,	// 수
	Light,	// 명
	Shadow,	// 암
	Size,	// 개수
	None,	// 없음
};
// 공통 상태 이상
enum class ECommonDamageEffect
{
	None		= 0,		// 없음
	Bleeding	= 1 << 0,	// 출혈, 해당 상태에서 공격 시 최대 체력의 3퍼센트 피해
	Burn		= 1 << 1,	// 화상, 해당 상태에서 공격 시 데미지 10퍼센트 반감
	Shock		= 1 << 2,	// 감전, 해당 상태에서 피격 시 10퍼센트 추가 데미지
	Poison		= 1 << 3,	// 중독, 해당 상태에서 턴 넘어갈 시 최대 체력의 1퍼센트 피해
};
inline ECommonDamageEffect operator|(
	const ECommonDamageEffect& InLeft,
	const ECommonDamageEffect& InRight)
{
	return static_cast<ECommonDamageEffect>(
		static_cast<int>(InLeft) |
		static_cast<int>(InRight));
}
inline ECommonDamageEffect operator&(
	const ECommonDamageEffect& InLeft,
	const ECommonDamageEffect& InRight)
{
	return static_cast<ECommonDamageEffect>(
		static_cast<int>(InLeft) &
		static_cast<int>(InRight));
}
inline ECommonDamageEffect operator~(
	ECommonDamageEffect InValue)
{
	return static_cast<ECommonDamageEffect>(
		~static_cast<int>(InValue));
}
inline ECommonDamageEffect& operator|=(
	ECommonDamageEffect& InLeft,
	ECommonDamageEffect InRight)
{
	InLeft = InLeft | InRight;
	return InLeft;
}
inline ECommonDamageEffect& operator&=(
	ECommonDamageEffect& InLeft,
	ECommonDamageEffect InRight)
{
	InLeft = InLeft & InRight;
	return InLeft;
}
// 공통 방향
enum class ECommonDirection
{
	None	= 0,
	Up		= 1 << 0,
	Down	= 1 << 1,
	Left	= 1 << 2,
	Right	= 1 << 3,
};
// 유저 전용
// 유저 직업. MyStrDefine.h의 kUserClassName과 대응된다.
enum class EUserClass
{
	Slayer,	// 귀검사
	Gunner,	// 거너
	Mage,	// 마법사
	Size,	// enum 크기
	None,	// 초기값
};
// 스킬 타입
enum class EUserSkillType
{
	Damage,	// 공격 스킬
	Buff,	// 버프 스킬
	Size,	// enum 크기
	None,	// 초기값
};
enum class EUserSkillTargetType
{
	Single,	// 단일 타격
	Multi,	// 다수 타격
	Size,
	None,
};
// 몬스터 전용
// 몬스터 타입
enum class EEnemyType
{
	Goblin,	// 고블린
	Lugaru,	// 루가루
	Tau,	// 타우
	Human,	// 인간형
	Size,	// enum 크기
	None,	// 초기값
};
enum class EEnemyTypeClass
{
	// 고블린 클래스
	Goblin,					// 고블린
	GoblinThrower,			// 고블린 투척병
	Hilgave,				// 힐가브
	Silgave,				// 시가브
	FlagHilgave,			// 플래그 힐가브
	FlagSilgave,			// 플래그 시가브
	GoblinTaskmaster,		// 고블린 십장
	GoblinThrowerTaskmaster,// 고블린 투척병 십장
	LightningKinoll,		// 전격의 키놀
	// 루가루 클래스
	Lugaru,		// 루가루
	Kurogaru,	// 쿠로가루
	Sirogaru,	// 시로가루
	GardenerLal,// 정원사 랄
	Penril,		// 펜릴
	// 타우 클래스
	TauArmy,		// 타우 아미
	TauBeast,		// 타우 비스트
	TauGuard,		// 타우 가드
	TauAssaulter,	// 타우 어썰터
	TauCaptain,		// 타우 캡틴
	TauKingShauta,	// 타우 왕 샤우타
	// 인간 클래스
	IceLockingKeraha,	// 결빙의 케라하
	FlamingBinoche,		// 화염의 비노슈

	Size,	// enum 크기
	None,
};
// 마을
// 마을 종류
enum class ETownType
{
	Elvenguard,	// 엘븐가드
	HendonMyre,	// 헨돈마이어
	Size,		// enum 크기
	Init,		// 초기값
};
// 상점
// 상점 종류
enum class EShopType
{
	Dungeon,// 던전 상점
	Town,	// 마을 상점
	Size,	// enum 크기
	Init,	// 초기값
};
// 던전
// 던전 종류
enum class EDungeonType
{
	Init,				// 초기값
	// 엘븐가드 하위 던전
	Mirkwood,			// 머크우드
	Thunderland,		// 선더랜드
	PoisonThunderland,	// 포이즌 선더랜드
	MirkwoodFrost,		// 프로스트 머크우드
	Grakqarak,			// 그락카락
	BlazingGrakqarak,	// 불타는 그락카락
};
// 던전 이벤트
enum class EDungeonEvent
{
	Normal,			// 아무것도 없는 던전 상태
	EnemyEncounter,	// 적 조우
	Heal,			// 회복
	Shop,			// 상점
	Trap,			// 함정
	Treasure,		// 보물
	Start,			// 시작지점
	Boss,			// 보스방
};
// 던전 이벤트 확률
enum class EDungeonEventProb
{
	EnemyEncounter	= 65,	// 적 조우
	Heal			= 15,	// 회복
	Shop			= 10,	// 상점
	Trap			= 5,	// 함정
	Treasure		= 5,	// 보물
};
// 아이템
enum class EItemType
{
	Consum,	// 소모품
	Equip,	// 장비
	Other,	// 기타
	Size,	// enum 크기
	None,
};
// 장비 타입
enum class EItemEquipType
{
	Weapon,	// 무기
	Armor,	// 방어구
	Size,	// enum 크기
	None,
};
// 방어구 타입
// 방어구 재질만 선언하고 그에 맞춰 밸런스 조절 예정
enum class EItmeEquipArmorType
{
	Cloth,	// 천
	Leather,// 가죽
	Light,	// 경갑
	Heavy,	// 중갑
	Plate,	// 판금
	Size,	// enum 크기
	None,
};
// 귀검사 무기 타입
// 공통사항
// 공격력 증가
enum class EItemEquipWeaponType
{
	GreatSword,	// 대검 증가: {데미지, 치명타율, 치명타데미지}, 감소: {회피율}
	ShortSword,	// 소검 증가: {회피율, 치명타율, 치명타데미지}
	Lightsabre,	// 광검 증가: {스킬 공격력, MP}
	Size,		// enum 크기
	None,
};

enum class EEngineState
{
	Dungeon,	// 던전 입장
	Shop,		// 상점
	GameEnd,	// 게임 종료
	Size,		// enum 크기
	MoveTown,	// 마을 이동
	None,		// 아무것도 안하는 상태
};
