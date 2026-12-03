#include "IceRingManager.h"
#include "BaseScene.h"
#include "GameObject.h"
#include "Object3d.h"
#include "IceRing.h"
#include "SphereCollider.h"
#include <cassert>
//コンストラクタ
IceRingManager::IceRingManager(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
IceRingManager::~IceRingManager() {
}

//初期化
void IceRingManager::Initialize() {
	scene_ = GetOwner()->GetCurrentScene();
	//氷のリングをまとめる
	GameObject* iceRings = GetOwner();
	iceRings->SetName("氷のリングの塊");
	//氷のリングのサイズを確保
	iceRingObjects_.reserve(kIceRingMaxCount);
	for(uint32_t i = 0; i < kIceRingMaxCount; i++) {
		iceRingObjects_.push_back(CreateIceRing());
		iceRingObjects_[i]->AttachTo(iceRings);
	}
}

//複製
std::unique_ptr<Component> IceRingManager::Clone(GameObject* gameObject) const {
	std::unique_ptr<IceRingManager>cloneInstance = std::make_unique<IceRingManager>(gameObject);

	cloneInstance->SetEnabled(this->IsEnabled());

	cloneInstance->iceRingObjects_ = this->iceRingObjects_;
	cloneInstance->parameter_ = this->parameter_;

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string IceRingManager::GetTypeName() const {
	return "IceRingSystem";
}

//プロパティ一覧
void IceRingManager::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("継続時間",parameter_.maxDuration);
	registry->Add("遅くなる割合",parameter_.slowRate);
}

//波紋を広げる
void IceRingManager::Pulse(const Vector3& position,float attackRange,float cooldownDuration) {
	//使用できるゲームオブジェクトのインデックスを設定
	uint32_t iceRingIndex = 0;
	for(uint32_t i = 0; i < iceRingObjects_.size(); i++) {
		if(!iceRingObjects_[i]->IsActive()) {
			iceRingIndex = i;
			break;
		}

		//見つからなかった場合
		if(i == iceRingObjects_.size() - 1) {
			return;
		}
	}

	//氷のリングのオブジェクトを取得
	GameObject* iceRingObject = iceRingObjects_[iceRingIndex];
	iceRingObject->SetIsActive(true);
	//位置を設定
	iceRingObject->GetTransform().translate = {position.x,0.0f,position.z};

	//氷のリングを取得
	IceRing* iceRing = iceRingObject->GetComponent<IceRing>();
	iceRing->Setup(attackRange,cooldownDuration);
	//パラメータを設定
	iceRing->SetChillParameter(parameter_);
}

//寒気のパラメータの設定
void IceRingManager::SetChillParameter(const FreezeParam& parameter) {
	parameter_ = parameter;
}

//氷のリングを生成
GameObject* IceRingManager::CreateIceRing() {
	//ゲームオブジェクトを取得
	GameObject* gameObject = scene_->CreateGameObject();
	//非アクティブにする
	gameObject->SetIsActive(false);
	//ゼロでスケールを初期化
	gameObject->GetTransform().scale = Vector3::GetZero();
	//名前を設定
	gameObject->SetName("氷のリング");
	//タグを設定
	gameObject->SetTag("IceRing");

	//Object3dを追加
	Object3d* object3d = gameObject->AddComponent<Object3d>();
	object3d->SetModel("iceRing");

	//IceRingの追加
	gameObject->AddComponent<IceRing>();
	
	//球のコライダーを追加
	SphereCollider* sphereCollider = gameObject->AddComponent<SphereCollider>();
	sphereCollider->SetRadius(1.0f);
	sphereCollider->SetBodyType(BodyType::kDynamic);
	sphereCollider->SetIsTrigger(true);

	return gameObject;
}

