#include "EnemyController.h"
#include "GameObject.h"
#include "MovementCommand.h"
#include "JumpCommand.h"
#include "MovementComponent.h"
#include "JumpComponent.h"
#include "Logger.h"
#include "Enemy.h"
#include "MapChipField.h"
#include "MathUtility.h"
#include <cassert>

//コンストラクタ
EnemyController::EnemyController(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
EnemyController::~EnemyController() {
}

//セットアップ
void EnemyController::Setup(GameObject* target,MapChipField* mapChipField) {
	//目標を記録
	assert(target);
	target_ = target;
	//マップチップフィールドを記録
	assert(mapChipField);
	mapChipField_ = mapChipField;
}

//初期化
void EnemyController::Initialize() {
	//ゲームオブジェクトの取得
	gameObject_ = GetOwner();
	//敵の取得
	enemy_ = gameObject_->GetComponent<Enemy>();
	if(!enemy_) {
		Logger::OutputLog("Enemyが取得できませんでした");
		assert(false);
		return;
	}
	//移動コマンドの生成
	movementCommand_ = std::make_unique<MovementCommand>();
	//移動用コンポーネントを設定
	MovementComponent* movement = gameObject_->GetComponent<MovementComponent>();
	if(!movement) {
		Logger::OutputLog("MovementComponentが取得できませんでした");
		assert(false);
		return;
	}
	movementCommand_->SetMovementComponent(movement);
	//ジャンプコマンドの生成
	jumpCommand_ = std::make_unique<JumpCommand>();
	//ジャンプ用コンポーネントを設定
	JumpComponent* jump = gameObject_->GetComponent<JumpComponent>();
	if(!jump) {
		Logger::OutputLog("JumpComponentが取得できませんでした");
		assert(false);
		return;
	}
	jumpCommand_->SetJumpComponent(jump);
}

//更新
void EnemyController::Update() {
	//振る舞いの要求があったら
	if(behaviorRequest_ != Behavior::kCount) {
		//要求をコピー
		behavior_ = behaviorRequest_;
		//要求をリセット
		behaviorRequest_ = Behavior::kCount;

		//初期化
		switch(behavior_) {
			case Behavior::kMove:
				InitializeMove();
				break;
		}
	}

	//振る舞いが移動だったら
	if(behavior_ == Behavior::kMove) {
		//移動の更新
		UpdateMove();
		//移動コマンドを実行
		movementCommand_->Execute();
	}

	//敵がスタン状態の通知をしたら
	if(enemy_->IsStunned()) {
		//現状スタン状態じゃなければ
		if(behavior_ != Behavior::kStun) {
			behaviorRequest_ = Behavior::kStun;
		}
	} else {
		//現状移動状態じゃなければ
		if(behavior_ != Behavior::kMove) {
			behaviorRequest_ = Behavior::kMove;
		}
	}
}

//プロパティ一覧を登録
void EnemyController::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
}

//複製
std::unique_ptr<Component> EnemyController::Clone(GameObject* gameObject) const {
	std::unique_ptr<EnemyController>cloneInstance = std::make_unique<EnemyController>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());
	cloneInstance->behaviorRequest_ = this->behaviorRequest_;
	cloneInstance->target_ = this->target_;

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string EnemyController::GetTypeName() const {
	return "EnemyController";
}

//移動の初期化
void EnemyController::InitializeMove() {
}

//移動の更新
void EnemyController::UpdateMove() {
	//今のいる位置から目標の位置まで
	Vector3 toTarget = target_->GetWorldPos() - gameObject_->GetWorldPos();
	//Y軸方向は考えないので0にする
	toTarget.y = 0.0f;
	//進む方向
	Vector3 moveDir = toTarget.Normalize();
	//移動用に設定
	movementCommand_->Setup(moveDir);

	//移動先の位置を取得
	constexpr float kJumpLookAheadDistance = 0.55f;
	//ブロックの大きさの半分
	constexpr float kHalfBlockSize = 0.5f;
	//サイドの方向
	Vector3 sideDir = {moveDir.z,0.0f,-moveDir.x};

	//移動先のブロック
	Vector3 newCenterPosition = gameObject_->GetWorldPos() + (moveDir * kJumpLookAheadDistance);
	Vector3 newLeftPosition = newCenterPosition - sideDir * kHalfBlockSize;
	Vector3 newRightPosition = newCenterPosition + sideDir * kHalfBlockSize;

	//確認する用の位置をまとめる
	std::vector<Vector3>checkPositions{
		newCenterPosition,
		newLeftPosition,
		newRightPosition
	};

	//ブロックに飛び越えられそうなブロックがあるか
	bool hasLowBlockAhead = false;

	//各確認する位置にアクセス
	for(const Vector3& position : checkPositions) {
		//インデックスを求める
		Vector3Int index = mapChipField_->GetMapChipIndexByPosition(position);

		//目の前にあるブロックのステータスを見る
		const mapChipDesc::MapChipStatus lowerBlockStatus = mapChipField_->GetMapChipStatusByIndex(index);
		if(lowerBlockStatus.type != mapChipDesc::MapChipType::kBlank) {
			hasLowBlockAhead = true;
		}

		//一つ上を見る
		index.y++;
		const mapChipDesc::MapChipStatus upperBlockStatus = mapChipField_->GetMapChipStatusByIndex(index);
		if(upperBlockStatus.type != mapChipDesc::MapChipType::kBlank) {
			return;
		}
	}
	//飛び越えられそうなブロックがある場合
	if(hasLowBlockAhead) {
		jumpCommand_->Execute();
	}

}
