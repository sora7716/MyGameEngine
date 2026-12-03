#include "GameMine.h"
#include "GameObject.h"
#include "BaseCollider.h"
#include "ExplosionManager.h"
#include "Indicator.h"
#include <cassert>

//コンストラクタ
GameMine::GameMine(GameObject* gameObject) :BaseDefenseObject(gameObject) {
}

//デストラクタ
GameMine::~GameMine() {
}

//セットアップ
void GameMine::Setup(ExplosionManager* explosionSystem) {
	//爆発管理システムの記録
	assert(explosionSystem);
	explosionSystem_ = explosionSystem;
}

//初期化
void GameMine::Initialize() {
	gameObject_ = GetOwner();
}

//更新
void GameMine::Update() {
	explosionIndicator_->SetShowTargetRadius(explosionSystem_->GetExplosionRange());
}

//デバッグでImGuiを使えるようにする
void GameMine::DebugImGui() {
}

//接触した瞬間
void GameMine::OnTriggerEnter(BaseCollider* other) {
	GameObject* otherObject = other->GetOwner();
	if(otherObject->GetTag() == "Enemy") {
		//すでに起爆していたら
		if(isDetonated_) {
			return;
		}
		//起爆したかを通知
		isDetonated_ = true;
		//起爆していなかったら
		explosionSystem_->Explode(gameObject_->GetWorldPos());
		//地雷を削除
		gameObject_->SetIsActive(false);
	}
}

//複製
std::unique_ptr<Component> GameMine::Clone(GameObject* gameObject) const {
	std::unique_ptr<GameMine>cloneInstance = std::make_unique<GameMine>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定を複製
	cloneInstance->SetEnabled(this->IsEnabled());

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string GameMine::GetTypeName() const {
	return "GameMine";
}

//爆発範囲のインジケータを登録
void GameMine::RegisterExplosionIndicator(Indicator* indicator) {
	explosionIndicator_ = indicator;
}

//リセット
void GameMine::Reset() {
	isDetonated_ = false;
}

//起爆したかの取得
bool GameMine::IsDetonated() const {
	return isDetonated_;
}
