#include "LightningStrikeManager.h"
#include "BaseScene.h"
#include "GameObject.h"
#include "Object3d.h"
#include "LightningStrike.h"
#include "BoxCollider.h"
#include <cassert>
//コンストラクタ
LightningStrikeManager::LightningStrikeManager(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
LightningStrikeManager::~LightningStrikeManager() {
}

//初期化
void LightningStrikeManager::Initialize() {
	scene_ = GetOwner()->GetCurrentScene();

	//落雷をまとめる
	GameObject* lightningStrikes = GetOwner();
	lightningStrikes->SetName("落雷の塊");
	//落雷を生成
	lightningStrikeObjects_.reserve(kLightningStrikeMaxCount);
	for(uint32_t i = 0; i < kLightningStrikeMaxCount; i++) {
		lightningStrikeObjects_.push_back(CreateLightningStrike());
		lightningStrikeObjects_[i]->AttachTo(lightningStrikes);
	}
}

//複製
std::unique_ptr<Component> LightningStrikeManager::Clone(GameObject* gameObject) const {
	std::unique_ptr<LightningStrikeManager>cloneInstance = std::make_unique<LightningStrikeManager>(gameObject);

	cloneInstance->SetEnabled(this->IsEnabled());

	cloneInstance->lightningStrikeObjects_ = this->lightningStrikeObjects_;
	cloneInstance->parameter_ = this->parameter_;

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string LightningStrikeManager::GetTypeName() const {
	return "LightningStrikeSystem";
}

//プロパティ一覧
void LightningStrikeManager::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("スタンの間隔",parameter_.tickInterval);
	registry->Add("ダメージ",parameter_.damage);
}

//落雷する
void LightningStrikeManager::Strike(const Vector3& targetPos) {
	//使用できるゲームオブジェクトのインデックスを設定
	uint32_t lightningStrikeIndex = 0;
	for(uint32_t i = 0; i < lightningStrikeObjects_.size(); i++) {
		if(!lightningStrikeObjects_[i]->IsActive()) {
			lightningStrikeIndex = i;
			break;
		}

		//見つからなかった場合
		if(i == lightningStrikeObjects_.size() - 1) {
			return;
		}
	}

	//落雷のオブジェクトを取得
	GameObject* lightningStrikeObject = lightningStrikeObjects_[lightningStrikeIndex];
	lightningStrikeObject->SetIsActive(true);
	//位置を設定
	lightningStrikeObject->GetTransform().translate = targetPos;

	//落雷を取得
	LightningStrike* lightningStrike = lightningStrikeObject->GetComponent<LightningStrike>();
	//パラメータを設定
	lightningStrike->SetShockParameter(parameter_);
}

//ショックパラメータを設定
void LightningStrikeManager::SetShockParameter(const ThunderParam& parameter) {
	parameter_ = parameter;
}

//落雷の生成
GameObject* LightningStrikeManager::CreateLightningStrike() {
	//ゲームオブジェクトを生成
	GameObject* gameObject = scene_->CreateGameObject();
	//非アクティブにする
	gameObject->SetIsActive(false);
	//名前を設定
	gameObject->SetName("落雷");
	//タグを設定
	gameObject->SetTag("LightningStrike");

	//Object3dを追加
	Object3d* object3d = gameObject->AddComponent<Object3d>();
	object3d->SetModel("lightningStrike");
	object3d->SetRenderTransformMode(RenderTransformMode::kBillboard);

	//落雷を追加
	gameObject->AddComponent<LightningStrike>();

	//Boxコライダーの追加
	BoxCollider* boxCollider = gameObject->AddComponent<BoxCollider>();
	boxCollider->SetBodyType(BodyType::kDynamic);
	boxCollider->SetIsTrigger(true);
	boxCollider->SetOffset({0.0f,1.0f,0.0f});
	boxCollider->SetSize({1.0f,2.5f,1.0f});

	return gameObject;
}
