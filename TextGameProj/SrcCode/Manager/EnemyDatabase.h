#pragma once

#include "../Enemy/AEnemy.h"
#include "./ItemDatabase.h"

class EnemyDatabase
{
public:
	static EnemyDatabase& GetInstance();

	EnemyDatabase(const EnemyDatabase&) = delete;
	EnemyDatabase& operator=(const EnemyDatabase&) = delete;

	std::vector<AEnemy*> GenEnemyList(
		const TEnemyWeightVec& InEnemyWeightVec,
		int InDungeonLevel) const;

	const TEnemyTable& GetEnemyTable() const
	{
		return this->EnemyTable_;
	}

private:
	EnemyDatabase();
	~EnemyDatabase();

private:
	TEnemyTable EnemyTable_;
};
