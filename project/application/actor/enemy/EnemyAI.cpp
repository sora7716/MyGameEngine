#include "EnemyAI.h"
#include "GameObject.h"
#include "MapChipField.h"
#include "EnemyController.h"
#include "Logger.h"
#include "PathfindingSystem.h"
#include <cassert>
using namespace mapChipDesc;

//コンストラクタ
EnemyAI::EnemyAI(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
EnemyAI::~EnemyAI() {
}

//セットアップ
void EnemyAI::Setup(MapChipField* mapChipField,PathfindingSystem* pathfindingSystem) {
	//マップチップフィールドを記録
	assert(mapChipField);
	mapChipField_ = mapChipField;
	//経路の探索システムを記録
	assert(pathfindingSystem);
	pathfindingSystem_ = pathfindingSystem;

	//横幅
	horizontal_ = mapChipField_->GetHorizontal();
	//奥行幅
	longitudinal_ = mapChipField_->GetLongitudinal();
}

//初期化
void EnemyAI::Initialize() {
}

//更新
void EnemyAI::Update() {
	//移動する方向を取得
	Vector3 toTarget = CalcMoveDirection();

	//敵の操作を取得
	EnemyController* enemyController = GetOwner()->GetComponent<EnemyController>();
	if(!enemyController) {
		Logger::OutputLog("EnemyControllerが取得できませんでした");
		assert(false);
		return;
	}
	//方向を設定
	enemyController->SetDirection(toTarget);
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
	cloneInstance->Setup(this->mapChipField_,this->pathfindingSystem_);

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string EnemyAI::GetTypeName() const {
	return "EnemyAI";
}

//移動する方向を計算
Vector3 EnemyAI::CalcMoveDirection() {
	//自分のワールドの位置を取得
	Vector3 worldPos = GetOwner()->GetWorldPos();
	//ワールドの位置からIndexを取得
	Vector3Int currentIndex = mapChipField_->GetMapChipIndexByPosition(worldPos);
	//敵が範囲内にいなかったら
	if(!IsInBounds(currentIndex)) {
		return Vector3::GetZero();
	}

	//目的地のIndex
	const auto& pathCells = pathfindingSystem_->GetPathCells();
	Vector3Int targetIndex = pathCells[currentIndex.z][currentIndex.x];
	//目的地のIndexが範囲外か確認
	if(!IsInBounds(targetIndex)) {
		return Vector3::GetZero();
	}
	//目的地のIndexから目的地を取得
	Vector3 targetPos = mapChipField_->GetMapChipPositionByIndex(targetIndex);

	//移動する方向を計算
	Vector3 moveDir = targetPos - worldPos;
	//Y軸方向は進まないので0にする
	moveDir.y = 0.0f;

	return moveDir.Normalize();
}

//配列の範囲内か取得
bool EnemyAI::IsInBounds(Vector3Int index) {
	if(index.x < 0 || index.z < 0 || index.x >= static_cast<int32_t>(horizontal_) || index.z >= static_cast<int32_t>(longitudinal_)) {
		return false;
	}
	return true;
}
