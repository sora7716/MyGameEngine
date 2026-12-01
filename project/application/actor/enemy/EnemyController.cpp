#include "EnemyController.h"
#include "GameObject.h"
#include "MovementCommand.h"
#include "JumpCommand.h"
#include "MovementComponent.h"
#include "JumpComponent.h"
#include "Logger.h"
#include <cassert>

//コンストラクタ
EnemyController::EnemyController(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
EnemyController::~EnemyController() {
}

//初期化
void EnemyController::Initialize() {
	//ゲームオブジェクトの取得
	gameObject_ = GetOwner();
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
			case EnemyController::kIdol:
				
				break;
			case EnemyController::kMove:
				
				break;
			case EnemyController::kJump:

				break;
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

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string EnemyController::GetTypeName() const {
	return "EnemyController";
}