#pragma once
#include <string>
#include <vector>
#include <array>

//前方宣言
class GameObject;

//雷のパラメータ
struct ThunderParam {
	//スタンやダメージの行う間隔
	float tickInterval = 0.0f;
	//固定ダメージ
	float damage = 0.0f;
};

//氷結のパラメータ
struct FreezeParam {
	//どれくらい継続するか
	float maxDuration = 0.0f;
	//何割ほど遅くなるか
	float slowRate = 0.0f;
};

//壁のパラメータ
struct WallParam {
	float hp = 0.0f;
	float healAmount = 0.0f;
};

//地雷のパラメータ
struct GameMineParam {
	float explosionRange = 0.0f;
	float explosionPower = 0.0f;
};

//弓のパラメータ
struct BowParam {
	float arrowPower = 0.0f;
	float fireInterval = 0.0f;
};

//各パラメータをまとめた
struct DefenseObjectParam {
	WallParam wall = {};
	ThunderParam thunder = {};
	FreezeParam freeze = {};
	BowParam bow = {};
	GameMineParam gameMine = {};
};

//ディフェンスモデルタイプ
enum class DefenseObjectType :uint32_t {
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


//防衛オブジェクトの種類の数
const uint32_t kDefenseObjectTypeCount = static_cast<uint32_t>(DefenseObjectType::kCount);
//防衛オブジェクトのデータ
struct DefenseObjectData {
	std::array<std::vector<GameObject*>,kDefenseObjectTypeCount>data;

	/// <summary>
	/// データの取得
	/// </summary>
	/// <param name="type">防衛オブジェクトのタイプ</param>
	/// <returns>タイプにあったデータを取得</returns>
	const std::vector<GameObject*>& GetDataByType(DefenseObjectType type)const;

	/// <summary>
	/// データの取得
	/// </summary>
	/// <param name="index">検索キー</param>
	/// <returns>タイプにあったデータを取得</returns>
	const std::vector<GameObject*>& GetDataByIndex(uint32_t index)const;
};