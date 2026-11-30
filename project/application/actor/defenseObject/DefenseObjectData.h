#pragma once
#include <string>
#include <vector>
//ショック状態のパラメータ
struct ShockParameter {
	//スタンやダメージの行う間隔
	float tickInterval = 0.0f;
	//固定ダメージ
	float damage = 0.0f;
};

//寒気状態のパラメータ
struct ChillParameter {
	//どれくらい継続するか
	float maxDuration = 0.0f;
	//何割ほど遅くなるか
	float slowRate = 0.0f;
};

//壁のパラメータ
struct WallParameter {
	float hp = 0.0f;
	float healAmount = 0.0f;
};

//爆発のパラメータ
struct ExplosionParameter {
	float explosionRange_ = 0.0f;
	float explosionPower_ = 0.0f;
};

//弓のパラメータ
struct BowParameter {
	float arrowPower = 0.0f;
	float fireInterval = 0.0f;
};

//ディフェンスモデルタイプ
enum class DefenseModelType :uint32_t {
	kWall,
	kThunder,
	kFreeze,
	kBow,
	kGameMine,
	kCount
};

//守るオブジェクトのモデル名の一覧
const std::vector<std::string>kDefenseObjectModelNameList = {
	"wall",
	"thunderTower",
	"freezeTower",
	"bowTower",
	"gameMine"
};