#include "./ASkill.h"

ASkill::~ASkill(void) { }

ASkill::ASkill(nlohmann::json SkillData)
{
	this->Id_ = SkillData[JsonId_];
	this->Name_ = SkillData[JsonName_];
	this->Level_ = SkillData[JsonLevel_];
	this->HPCost_ = SkillData[JsonHPCost_];
	this->MPCost_ = SkillData[JsonMPCost_];
	this->Cooldown_ = SkillData[JsonCooldown_];
	this->Type_ = kSkillTypeNameTable.find(SkillData[JsonType_])->second;
	//this->IsTurnConsum_ = SkillData[JsonIsTurnConsum_];
}
