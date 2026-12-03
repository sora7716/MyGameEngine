#include "PathfindingSystem.h"
#include "GameObject.h"
#include "DefenseObjectManager.h"
#include "MapChipField.h"
#include "MathUtility.h"
#include "Logger.h"
#include <limits>
#include <cassert>
#include <algorithm>
using namespace mapChipDesc;

//コンストラクタ
PathfindingSystem::PathfindingSystem(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
PathfindingSystem::~PathfindingSystem() {
}

//セットアップ
void PathfindingSystem::Setup(MapChipField* mapChipField,DefenseObjectManager* defenseObjectManager) {
	//マップチップフィールドを記録
	assert(mapChipField);
	mapChipField_ = mapChipField;
	//防衛オブジェクトの管理システム
	assert(defenseObjectManager);
	defenseObjectSystem_ = defenseObjectManager;

	//マップチップフィールドのデータ
	const auto& mapChipFieldData = mapChipField_->GetMapChipData().data;
	//横幅
	horizontal_ = mapChipField_->GetHorizontal();
	//奥行幅
	longitudinal_ = mapChipField_->GetLongitudinal();

	//防衛オブジェクトのコストの配列のサイズを設定
	defenseObjectCostList_ = InitializeArray(0.0f);

	//移動コストを記録
	moveCostList_ = InitializeArray(std::numeric_limits<float>::infinity());
	for(uint32_t z = 0; z < longitudinal_; z++) {
		for(uint32_t x = 0; x < horizontal_; x++) {
			//ひとつのブロックを取得
			const auto& mapChipFieldBlock = mapChipFieldData[z][x];
			//コストを設定
			float cost = moveCostList_[z][x];
			if(mapChipFieldBlock.type == MapChipType::kBlock) {
				//ブロックなら
				cost = 5.0f;
			} else if(mapChipFieldBlock.type == MapChipType::kRoad) {
				//道なら
				cost = 1.0f;
			}

			//コストを保存
			moveCostList_[z][x] = cost;
		}
	}
}

//初期化
void PathfindingSystem::Initialize() {
}

//更新
void PathfindingSystem::Update() {
	//防衛オブジェクトのコストを更新
	UpdateDefenseObjectCosts();

	//経路の計算
	CalcPathCells();
}

//プロパティ一覧を登録
void PathfindingSystem::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
}

//複製
std::unique_ptr<Component> PathfindingSystem::Clone(GameObject* gameObject) const {
	std::unique_ptr<PathfindingSystem>cloneInstance = std::make_unique<PathfindingSystem>(gameObject);

	//初期化
	cloneInstance->Initialize();
	cloneInstance->Setup(this->mapChipField_,this->defenseObjectSystem_);

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string PathfindingSystem::GetTypeName() const {
	return "PathfindingSystem";
}

//経路の取得
const std::vector<std::vector<Vector3Int>>& PathfindingSystem::GetPathCells() const {
	return pathCells_;
}

//防衛オブジェクトのコストを更新
void PathfindingSystem::UpdateDefenseObjectCosts() {
	//今あるコストをすべて0にリセット
	defenseObjectCostList_ = InitializeArray(0.0f);

	const auto& defenseObjectDataByType = defenseObjectSystem_->GetDefenseObjectData();
	for(uint32_t i = 0; i < kDefenseObjectTypeCount; i++) {
		//防衛オブジェクトのタイプ
		DefenseObjectType type = static_cast<DefenseObjectType>(i);
		//各タイプごとの防衛オブジェクトの配列を取得
		const auto& defenseObjects = defenseObjectDataByType.GetDataByType(type);
		//ひとつの防衛オブジェクトの配列の中身にアクセス
		for(GameObject* defenseObject : defenseObjects) {
			//位置を取得
			Vector3 position = defenseObject->GetWorldPos();
			//検索キーを取得
			Vector3Int index = mapChipField_->GetMapChipIndexByPosition(position);

			//防衛オブジェクトがアクティブなら
			if(!defenseObject->IsActive()) {
				continue;
			}

			//防衛オブジェクトのコストを計算
			CalcDefenseObjectCost(index,type,defenseObject);
		}
	}
}

//壁のコストを計算する
void PathfindingSystem::CalcDefenseObjectCost(const Vector3Int& index,DefenseObjectType type,GameObject* defenseObject) {
	//壁じゃなければ
	if(type != DefenseObjectType::kWall) {
		defenseObjectCostList_[index.z][index.x] = 1.0f;
		return;
	}

	//壁の向いている方向を取得
	Vector3 wallDirection = mathUtility::TransformNormal(Vector3::GetRight(),defenseObject->GetWorldMatrix());

	//横を向いているのか判別
	bool isHorizontal = std::abs(wallDirection.x) >= std::abs(wallDirection.z);

	//横を向いている場合
	if(isHorizontal) {
		defenseObjectCostList_[index.z][index.x - 1] = 5.0f;
		defenseObjectCostList_[index.z][index.x] = 5.0f;
		defenseObjectCostList_[index.z][index.x + 1] = 5.0f;
	} else {
		//縦を向いてる場合
		defenseObjectCostList_[index.z - 1][index.x] = 5.0f;
		defenseObjectCostList_[index.z][index.x] = 5.0f;
		defenseObjectCostList_[index.z + 1][index.x] = 5.0f;
	}
}

//マップ全体のコストを取得
std::vector<std::vector<float>> PathfindingSystem::CalcMapCosts() {
	//マップのコスト
	std::vector<std::vector<float>>mapCosts = InitializeArray(0.0f);
	for(uint32_t z = 0; z < longitudinal_; z++) {
		for(uint32_t x = 0; x < horizontal_; x++) {
			//マップ全体のコストを求める
			mapCosts[z][x] = moveCostList_[z][x] + defenseObjectCostList_[z][x];
		}
	}
	return mapCosts;
}

//経路の計算
void PathfindingSystem::CalcPathCells() {
	//経路の作り直しが必要か確認
	if(!defenseObjectSystem_->IsNeedsPathRebuild()) {
		return;
	}

	//経路の作り直しが必要な場合のみ
	//隣を進む先として保存
	pathCells_ = InitializeArray(Vector3Int{-1,0,-1});
	//マップ全体のコスト
	std::vector<std::vector<float>> mapCosts = CalcMapCosts();
	//無限
	constexpr float infinity = std::numeric_limits<float>::infinity();
	//マスの処理をしたかの表
	std::vector<std::vector<bool>>isProcessed = InitializeArray(false);
	//ゴールから経路で進む際の合計をまとめた配列
	std::vector<std::vector<float>>totalCosts = InitializeArray(infinity);
	//ゴールの位置だけ0
	Vector3Int goalIndex = mapChipField_->GetMapChipData().goalIndex;
	totalCosts[goalIndex.z][goalIndex.x] = 0.0f;

	//各隣同士のずれ
	const Vector3Int kNeighborOffsets[] = {
		{1,0,0},
		{-1,0,0},
		{0,0,1},
		{0,0,-1},
	};

	while(true) {
		//現在いる位置
		Vector3Int current = goalIndex;
		//最適なコスト
		float bestCost = infinity;
		//現在探せるかのフラグ
		bool isFoundCurrent = false;

		//全マスを「見て、未処理の最小コストを探す
		for(uint32_t z = 0; z < longitudinal_; z++) {
			for(uint32_t x = 0; x < horizontal_; x++) {
				//マスを処理したか
				if(!isProcessed[z][x]) {
					//トータルのほうが小さい値であれば
					if(totalCosts[z][x] < bestCost) {
						bestCost = totalCosts[z][x];
						current.x = static_cast<int32_t>(x);
						current.z = static_cast<int32_t>(z);
						isFoundCurrent = true;
					}
				}
			}
		}

		//全マスを見終わってから判断する
		if(!isFoundCurrent) {
			break;
		}

		//候補のコストを取得
		const float candidateCost = bestCost + mapCosts[current.z][current.x];

		//各隣同士のずれにアクセス
		for(const Vector3Int& offset : kNeighborOffsets) {
			//次に見るインデックス
			const int32_t nextX = current.x + offset.x;
			const int32_t nextZ = current.z + offset.z;
			//次に見るインデックスが範囲外じゃないか確認
			if(!IsInBounds({nextX,0,nextZ})) {
				continue;
			}

			//次に見る位置が無限だった場合
			if(mapCosts[nextZ][nextX] == infinity) {
				continue;
			}

			//候補となる値がトータルより小さければ
			if(candidateCost < totalCosts[nextZ][nextX]) {
				totalCosts[nextZ][nextX] = candidateCost;
				//その隣から進むさきとしてcurrentを保存
				pathCells_[nextZ][nextX] = current;
			}
		}

		//隣が更新されなかった場合も処理済みにする
		isProcessed[current.z][current.x] = true;
	}

	//経路の作り直しが完了
	defenseObjectSystem_->SetIsNeedsPathRebuild(false);
}

//配列の範囲内か取得
bool PathfindingSystem::IsInBounds(Vector3Int index) {
	if(index.x < 0 || index.z < 0 || index.x >= static_cast<int32_t>(horizontal_) || index.z >= static_cast<int32_t>(longitudinal_)) {
		return false;
	}
	return true;
}
