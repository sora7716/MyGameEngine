#include "Enemy.h"
#include "GameObject.h"
#include "Health.h"
#include "Logger.h"
#include "BaseCollider.h"
#include "MathUtility.h"
#include "ImGuiManager.h"
#include "MovementComponent.h"
#include <cassert>

//コンストラクタ
Enemy::Enemy(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
Enemy::~Enemy() {
}

//初期化
void Enemy::Initialize() {
	//ゲームオブジェクトを取得
	gameObject_ = GetOwner();
}

//更新
void Enemy::Update() {
	//死亡処理
	OnDead();
	//振る舞いの要求があった場合
	if(behaviorRequest_ != Behavior::kCount) {
		//要求をコピー
		behavior_ = behaviorRequest_;
		//要求をリセット
		behaviorRequest_ = Behavior::kCount;
	}

	//ショックのステータスが存在しているか
	if(HasStatus(EnemyStatus::kShock)) {
		UpdateShockState();
	}

	//寒気のステータスが存在しているか
	if(HasStatus(EnemyStatus::kChill)) {
		UpdateChillState();
	}
}

//デバッグでImGuiを使えるようにする
void Enemy::DebugImGui() {
	ImGui::Begin("EnemyState");
	ImGui::Text("敵のショック状態:%f",shockState_.elapsedTime);
	ImGui::Text("敵のダメージを受けるタイミング:%f",shockState_.tickTimer);
	ImGui::Text("スタンで止まっている時間:%f",stunRemainingInterval_);
	ImGui::Separator();
	ImGui::Text("寒気の状態:%f",chillStateTimer_);
	ImGui::Text("インターバル:&f",chillParameter_.maxDuration);
	ImGui::End();
}

//プロパティ一覧を登録
void Enemy::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("敵の攻撃力",attackPower_);
}

//接触した瞬間
void Enemy::OnCollisionEnter(const CollisionInfo& info) {
	//ゲームオブジェクト
	GameObject* gameObject = info.other->GetOwner();
	if(gameObject->GetTag() == "DefenseObject") {
		//HPの管理を取得
		Health* health = gameObject->GetComponent<Health>();
		//HPを減らす
		if(health) {
			health->ApplyDamage(attackPower_);
		}
	}
}

//接触した瞬間
void Enemy::OnTriggerEnter(BaseCollider* other) {
	//ゲームオブジェクト
	GameObject* otherObject = other->GetOwner();
	if(otherObject->GetTag() == "LightningStrike") {
		//ショックの処理の初期化
		InitializeShockState();
	}
}

//接触中
void Enemy::OnTriggerStay(BaseCollider* other) {
	//ゲームオブジェクト
	GameObject* otherObject = other->GetOwner();
	if(otherObject->GetTag() == "IceRing") {
		//寒気の処理の初期化
		InitializeChillState();
	}
}

//複製
std::unique_ptr<Component> Enemy::Clone(GameObject* gameObject) const {
	std::unique_ptr<Enemy>cloneInstance = std::make_unique<Enemy>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());
	cloneInstance->attackPower_ = this->attackPower_;
	cloneInstance->chillParameter_ = this->chillParameter_;
	cloneInstance->shockParameter_ = this->shockParameter_;

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string Enemy::GetTypeName() const {
	return "Enemy";
}

//ショックパラメータを設定
void Enemy::SetShockParameter(const ThunderParam& parameter) {
	shockParameter_ = parameter;
}

//寒気パラメータを設定
void Enemy::SetChillParameter(const FreezeParam& parameter) {
	chillParameter_ = parameter;
}

//ステータスが存在しいるか取得
bool Enemy::HasStatus(EnemyStatus status) {
	return (status_ & status) == status;
}

//スタンを行うかを取得
bool Enemy::IsStunned() const {
	return shockState_.isStunned;
}

//死亡処理
void Enemy::OnDead() {
	//自分のHPの状態を取得
	Health* health = gameObject_->GetComponent<Health>();
	if(!health) {
		Logger::OutputLog("Healthのコンポーネントが取得できませんでした");
		assert(false);
		return;
	}
	//自分の死亡フラグが立っていたら
	if(health->IsDead()) {
		gameObject_->SetIsActive(false);
	}
}

//ショック状態の初期化
void Enemy::InitializeShockState() {
	//ショックがステータスにあるか
	if(HasStatus(EnemyStatus::kShock)) {
		//あった場合
		shockState_.elapsedTime = 0.0f;
	} else {
		//現在のステータスにショックを追加
		status_ = status_ | EnemyStatus::kShock;
		//ない場合
		shockState_ = {};
	}
}

//ショック状態の更新
void Enemy::UpdateShockState() {
	//ショックの継続時間
	shockState_.elapsedTime += mathUtility::GetDeltaTime();

	//ショックの継続時間がなくなったら
	if(shockState_.elapsedTime >= shockMaxDuration_) {
		behaviorRequest_ = Behavior::kRoot;
		//ステータスからショックの状態を除去
		status_ = status_ & ~EnemyStatus::kShock;
		//スタン状態を解除
		shockState_.isStunned = false;
		return;
	}

	//スタンやダメージを受けるタイミングを計測
	shockState_.tickTimer += mathUtility::GetDeltaTime();
	//スタンが行われていたら
	if(shockState_.isStunned) {
		//スタンの時間を計測
		shockState_.stunRemainingTimer += mathUtility::GetDeltaTime();

		//インターバルをまだすぎていなければ
		if(shockState_.stunRemainingTimer < stunRemainingInterval_) {
			return;
		}
		//スタンの時間リセット
		shockState_.stunRemainingTimer = 0.0f;
	}

	//タイミングがまだ来てないなら
	if(shockState_.tickTimer < shockParameter_.tickInterval) {
		//スタン状態を解除
		shockState_.isStunned = false;
		return;
	}

	//タイミングが来たら
	//タイミングをリセット
	shockState_.tickTimer = 0.0f;
	//ダメージを受ける
	Health* health = gameObject_->GetComponent<Health>();
	if(!health) {
		Logger::OutputLog("Healthが取得できませんでした");
		assert(false);
		return;
	}
	health->ApplyDamage(shockParameter_.damage);

	//移動を止める
	shockState_.isStunned = true;
}

//寒気の初期化
void Enemy::InitializeChillState() {
	//現在のステータスに寒気を追加
	status_ = status_ | EnemyStatus::kChill;
	//ステートタイマーのリセット
	chillStateTimer_ = 0.0f;
}

//寒気の更新
void Enemy::UpdateChillState() {
	//ステートタイマーを計測
	chillStateTimer_ += mathUtility::GetDeltaTime();

	//移動用を取得
	MovementComponent* movement = gameObject_->GetComponent<MovementComponent>();
	if(!movement) {
		Logger::OutputLog("MovementComponentが取得できませんでした");
		assert(false);
		return;
	}

	//寒気の継続時間がなくなったら
	if(chillStateTimer_ >= chillParameter_.maxDuration) {
		behaviorRequest_ = Behavior::kRoot;
		//ステータスから寒気の状態を除去
		status_ = status_ & ~EnemyStatus::kChill;
		//減速をなくす
		movement->SetSpeedMultiplier(1.0f);
		return;
	}

	//減速する割合を設定
	movement->SetSpeedMultiplier(1.0f - chillParameter_.slowRate);
}
