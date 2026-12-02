#include "EnemyAI.h"
#include "GameObject.h"
#include "DefenseObjectSystem.h"
#include "MapChipField.h"
#include <limits>
#include <cassert>
using namespace mapChipDesc;

//コンストラクタ
EnemyAI::EnemyAI(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
EnemyAI::~EnemyAI() {
}

//セットアップ
void EnemyAI::Setup(MapChipField* mapChipField,DefenseObjectSystem* defenseObjectSystem) {
	//マップチップフィールドを記録
	assert(mapChipField);
	mapChipField_ = mapChipField;
	//防衛オブジェクトの管理システム
	assert(defenseObjectSystem);
	defenseObjectSystem_ = defenseObjectSystem;

	//マップチップフィールドのデータ
	const auto& mapChipFieldData = mapChipField_->GetMapChipData().data;
	//奥行の幅
	longitudinal_ = static_cast<uint32_t>(mapChipFieldData.size());
	//移動コストを記録
	moveCostList_.resize(longitudinal_);
	//防衛オブジェクトのコストの配列のサイズを設定
	defenseObjectCostList_.resize(longitudinal_);
	for(uint32_t z = 0; z < longitudinal_; z++) {
		//横幅
		horizontal_ = static_cast<uint32_t>(mapChipFieldData[z].size());
		moveCostList_[z].resize(horizontal_);
		//防衛オブジェクトのコストの配列のサイズを設定
		defenseObjectCostList_[z].resize(horizontal_);
		for(uint32_t x = 0; x < horizontal_; x++) {
			//ひとつのブロックを取得
			const auto& mapChipFieldBlock = mapChipFieldData[z][x];
			//コストを設定
			float cost = 0;
			if(mapChipFieldBlock.type == MapChipType::kBlock) {
				//ブロックなら
				cost = 5.0f;
			} else if(mapChipFieldBlock.type == MapChipType::kRoad) {
				//道なら
				cost = 1.0f;
			} else {
				//空気なら
				cost = std::numeric_limits<float>::infinity();
			}

			//コストを保存
			moveCostList_[z][x] = cost;
		}
	}
}

//防衛オブジェクトのコストを更新
void EnemyAI::UpdateDefenseObjectCosts() {
	const auto& defenseObjectDataByType = defenseObjectSystem_->GetDefenseObjectData();
	for(uint32_t i = 0; i < kDefenseObjectTypeCount; i++) {
		//防衛オブジェクトのタイプ
		DefenseObjectType type = static_cast<DefenseObjectType>(i);
		//各タイプごとの防衛オブジェクトの配列を取得
		const auto& defenseObjects = defenseObjectDataByType.GetDataByType(type);
		//ひとつの防衛オブジェクトの配列の中身にアクセス
		for(GameObject* defenseObject : defenseObjects) {
			//防衛オブジェクトがアクティブなら
			if(!defenseObject->IsActive()) {
				continue;
			}

			//位置を取得
			Vector3 position = defenseObject->GetWorldPos();
			//検索キーを取得
			Vector3Int index = mapChipField_->GetMapChipIndexByPosition(position);
			//コストを取得
			float cost = 0;
			if(type == DefenseObjectType::kWall) {
				cost = 30;
			} else {
				cost = 1;
			}

			//範囲外にいるか確認
			if((static_cast<int32_t>(horizontal_) <= index.x || index.x < 0) || (static_cast<int32_t>(longitudinal_) <= index.z || index.z < 0)) {
				continue;
			}

			//コストを保存
			defenseObjectCostList_[index.z][index.x] = cost;
		}
	}
}

//初期化
void EnemyAI::Initialize() {
}

//更新
void EnemyAI::Update() {
}

//プロパティ一覧を登録
void EnemyAI::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
}

//複製
std::unique_ptr<Component> EnemyAI::Clone(GameObject* gameObject) const {
	std::unique_ptr<EnemyAI>cloneInstance = std::make_unique<EnemyAI>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());
	cloneInstance->Setup(this->mapChipField_,this->defenseObjectSystem_);

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string EnemyAI::GetTypeName() const {
	return "EnemyAI";
}