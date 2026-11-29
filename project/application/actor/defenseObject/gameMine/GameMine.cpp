#include "GameMine.h"
#include "BaseScene.h"
#include "GameObject.h"
#include "Object3d.h"
#include "Explosion.h"

//コンストラクタ
GameMine::GameMine(GameObject* gameObject) :BaseDefenseObject(gameObject) {
}

//デストラクタ
GameMine::~GameMine() {
}

//初期化
void GameMine::Initialize() {
	gameObject_ = GetOwner();
}

//更新
void GameMine::Update() {
}

//接触した瞬間
void GameMine::OnTriggerEnter(BaseCollider* other) {
	(void)other;
	CrateExplosion();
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

//パラメータの設定
void GameMine::SetParameter(const GameMineParameter& parameter) {
	parameter_ = parameter;
}

//爆発の生成
void GameMine::CrateExplosion() {
	BaseScene* scene = gameObject_->GetCurrentScene();
	//ゲームオブジェクトを取得
	GameObject* gameObject = scene->CreateGameObject();
	gameObject->GetTransform().translate = gameObject_->GetTransform().translate;
	Object3d* object3d = gameObject->AddComponent<Object3d>();
	object3d->SetModel("sphere_32");
	Explosion* explosion = gameObject->AddComponent<Explosion>();
	explosion->Setup(GetOwner()->GetWorldPos());
	explosion->SetParameter(parameter_);
}