#include "EnemyDatabase.h"

EnemyDatabase::EnemyDatabase()
{
	//ItemDatabase& ItemDB = ItemDatabase::GetInstance();

	for (const auto& Entry : std::filesystem::recursive_directory_iterator(kEnemyPath))
	{
		if (Entry.path().extension() != ".json")
		{
			continue;
		}
		nlohmann::json	EnemyData = ReadJsonFile(Entry.path());
		if (EnemyData == NULL)
		{
			continue;
		}
		AEnemy* NewEnemy = new AEnemy(EnemyData);

		if (NewEnemy == nullptr)
		{
			MyErrLog("Error: Enginne LoadItem_이 알 수 없는 Json파일을 읽었습니다[" + Entry.path().filename().string() + "]\n");
			continue;
		}
		this->EnemyTable_[NewEnemy->GetEnemyTypeClass()] = NewEnemy;
	}
}

EnemyDatabase::~EnemyDatabase(void)
{
	for (auto Iter = this->EnemyTable_.begin();
		Iter != this->EnemyTable_.end(); Iter++)
	{
		if (Iter->second)
			delete Iter->second;
		Iter->second = nullptr;
	}
}

EnemyDatabase& EnemyDatabase::GetInstance()
{
	static EnemyDatabase Instance;
	return Instance;
}
//EnemyDatabase::EnemyDatabase(const ItemDatabase& InItemDB)
//{
//	for (const auto& Entry : std::filesystem::recursive_directory_iterator(kEnemyPath))
//	{
//		if (Entry.path().extension() != ".json")
//		{
//			continue;
//		}
//		nlohmann::json	EnemyData = ReadJsonFile(Entry.path());
//		if (EnemyData == NULL)
//		{
//			continue;
//		}
//		AEnemy* NewEnemy = new AEnemy(EnemyData, InItemDB);
//
//		if (NewEnemy == nullptr)
//		{
//			MyErrLog("Error: Enginne LoadItem_이 알 수 없는 Json파일을 읽었습니다[" + Entry.path().filename().string() + "]\n");
//			continue;
//		}
//		this->EnemyTable_[NewEnemy->GetEnemyTypeClass()] = NewEnemy;
//	}
//}

std::vector<AEnemy*> EnemyDatabase::GenEnemyList( const TEnemyWeightVec& InEnemyWeightVec, const int InDungeonLevel) const
{
	std::vector<AEnemy*>	RetVec;
	int						TotalEnemyLevel = 0;

	while (TotalEnemyLevel < InDungeonLevel)
	{
		const int	RemainLevel = InDungeonLevel - TotalEnemyLevel;
		float		AvailableWeight = 0.0f;

		// 남은 레벨 이하인 몬스터들의 가중치 합
		for (size_t EnemyCount = 0; EnemyCount < InEnemyWeightVec.size(); EnemyCount++)
		{
			if (InEnemyWeightVec[EnemyCount].first->GetEnemyLevel() <= RemainLevel)
			{
				AvailableWeight += InEnemyWeightVec[EnemyCount].second;
			}
		}
		// 생성 가능한 몬스터가 없음
		if (AvailableWeight <= 0.0f)
			break;
		float RandomWeight = GetProbability() * AvailableWeight;
		float CumulativeWeight = 0.0f;

		for (size_t EnemyCount = 0; EnemyCount < InEnemyWeightVec.size(); EnemyCount++)
		{
			AEnemy* BaseEnemy = InEnemyWeightVec[EnemyCount].first;

			if (BaseEnemy->GetEnemyLevel() > RemainLevel)
				continue;
			CumulativeWeight += InEnemyWeightVec[EnemyCount].second;
			if (RandomWeight < CumulativeWeight)
			{
				AEnemy* NewEnemy = BaseEnemy->Clone();

				RetVec.push_back(NewEnemy);
				TotalEnemyLevel += NewEnemy->GetEnemyLevel();

				break;
			}
		}
	}
	return (RetVec);
}
//std::vector<AEnemy*> EnemyDatabase::GenEnemyList(
//	const TEnemyWeightVec& InEnemyWeightVec,
//	const int InDungeonLevel) const
//{

	//std::vector<AEnemy*> RetVec;

	//float TotalEnemyWeight = 0.0f;

	//for (size_t EnemyCount = 0;	EnemyCount < InEnemyWeightVec.size(); EnemyCount++)
	//{
	//	TotalEnemyWeight += InEnemyWeightVec[EnemyCount].second;
	//}
	//if (TotalEnemyWeight <= 0.0f)
	//	return RetVec;
	//int TotalEnemyLevel = 0;

	//while (TotalEnemyLevel < InDungeonLevel)
	//{
	//	bool bSpawned = false;
	//	// 0 ~ TotalEnemyWeight 범위의 난수 생성
	//	float RandomWeight = GetProbability() * TotalEnemyWeight / 100.0f;
	//	float CumulativeWeight = 0.0f;

	//	for (size_t EnemyCount = 0;
	//		EnemyCount < InEnemyWeightVec.size();
	//		EnemyCount++)
	//	{
	//		CumulativeWeight +=	InEnemyWeightVec[EnemyCount].second;

	//		if (RandomWeight < CumulativeWeight)
	//		{
	//			AEnemy* BaseEnemy = InEnemyWeightVec[EnemyCount].first;

	//			if (BaseEnemy->GetEnemyLevel() + TotalEnemyLevel > InDungeonLevel)
	//			{
	//				break;
	//			}
	//			AEnemy* TmpEnemy = BaseEnemy->Clone();

	//			RetVec.push_back(TmpEnemy);
	//			TotalEnemyLevel += TmpEnemy->GetEnemyLevel();
	//			bSpawned = true;
	//			break;
	//		}
	//	}
	//	// 더 이상 생성 가능한 몬스터가 없는 경우
	//	// 무한 루프 방지
	//	if (!bSpawned)
	//		break;
	//}
	//return RetVec;
//}
