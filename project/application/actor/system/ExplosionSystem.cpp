#include "ExplosionSystem.h"
#include "GameObject.h"
#include "BaseScene.h"
#include "Object3d.h"
#include "Explosion.h"
#include "SphereCollider.h"

//コンストラクタ
ExplosionSystem::ExplosionSystem(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
ExplosionSystem::~ExplosionSystem() {
}

//初期化
void ExplosionSystem::Initialize() {
	scene_ = GetOwner()->GetCurrentScene();

	GameObject* explosions = GetOwner();
	explosions->SetName("爆発の塊");
	//爆発のサイズを確保
	explosionObjects_.reserve(kExplosionMaxCount);
	for(uint32_t i = 0; i < kExplosionMaxCount; i++) {
		explosionObjects_.push_back(CreateExplosion());
		explosionObjects_[i]->AttachTo(explosions);
	}
}

//更新
void ExplosionSystem::Update() {
}

//プロパティ一覧を登録
void ExplosionSystem::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("攻撃力",parameter_.explosionPower);
	registry->Add("範囲",parameter_.explosionRange);
}

//爆発を起こす
void ExplosionSystem::Explode(const Vector3& position) {
	//使用できるゲームオブジェクトのインデックスを設定
	uint32_t explosionIndex = 0;
	for(uint32_t i = 0; i < explosionObjects_.size(); i++) {
		if(!explosionObjects_[i]->IsActive()) {
			explosionIndex = i;
			break;
		}

		//見つからなかった場合
		if(i == explosionObjects_.size() - 1) {
			return;
		}
	}

	//爆発のオブジェクトを取得
	GameObject* explosionObject = explosionObjects_[explosionIndex];
	explosionObject->SetIsActive(true);

	//爆発を取得
	Explosion* explosion = explosionObject->GetComponent<Explosion>();
	explosion->Setup(position);
	//パラメータを設定
	explosion->SetGameMineParameter(parameter_);
}

//複製
std::unique_ptr<Component> ExplosionSystem::Clone(GameObject* gameObject) const {
	std::unique_ptr<ExplosionSystem>cloneInstance = std::make_unique<ExplosionSystem>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());
	cloneInstance->explosionObjects_ = this->explosionObjects_;
	cloneInstance->parameter_ = this->parameter_;
	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string ExplosionSystem::GetTypeName() const {
	return "ExplosionSystem";
}

//爆発のパラメータを設定
void ExplosionSystem::SetExplosionParameter(const GameMineParam& parameter) {
	parameter_ = parameter;
}

//爆発範囲を取得
float ExplosionSystem::GetExplosionRange() const {
	return parameter_.explosionRange;
}

//爆発を生成
GameObject* ExplosionSystem::CreateExplosion() {
	//ゲームオブジェクトを取得
	GameObject* gameObject = scene_->CreateGameObject();
	gameObject->SetIsActive(false);
	gameObject->SetName("爆発");
	gameObject->SetTag("Explosion");

	//Object3dの追加
	Object3d* object3d = gameObject->AddComponent<Object3d>();
	object3d->SetModel("sphere_16");

	//爆発の処理
	Explosion* explosion = gameObject->AddComponent<Explosion>();
	explosion->Setup(GetOwner()->GetWorldPos());
	explosion->SetGameMineParameter(parameter_);

	//球のコライダーを追加
	SphereCollider* sphereCollider = gameObject->AddComponent<SphereCollider>();
	sphereCollider->SetIsTrigger(true);
	sphereCollider->SetRadius(1.0f);

	return gameObject;
}
