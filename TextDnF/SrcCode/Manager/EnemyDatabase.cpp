#include "EnemyDatabase.h"

EnemyDatabase::EnemyDatabase()
{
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

// enemy instance 반환
EnemyDatabase& EnemyDatabase::GetInstance()
{
	static EnemyDatabase Instance;
	return Instance;
}

// 레벨에 맞춰 최대한 많은 적은 그리디하게 생성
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
