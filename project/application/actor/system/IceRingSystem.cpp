#include "IceRingSystem.h"
#include "BaseScene.h"
#include "GameObject.h"
#include "Object3d.h"
#include "IceRing.h"
#include <cassert>

//生成
std::unique_ptr<IceRingSystem> IceRingSystem::Create(BaseScene* scene) {
	std::unique_ptr<IceRingSystem>instance = std::make_unique<IceRingSystem>();
	instance->Initialize(scene);
	return instance;
}

//コンストラクタ
IceRingSystem::IceRingSystem() {
}

//デストラクタ
IceRingSystem::~IceRingSystem() {
}

//初期化
void IceRingSystem::Initialize(BaseScene* scene) {
	//シーンの記録
	assert(scene);
	scene_ = scene;
	//氷のリングをまとめる
	GameObject* iceRings = scene_->CreateGameObject();
	iceRings->SetName("氷のリングの塊");
	//氷のリングのサイズを確保
	iceRingObjects_.reserve(kIceRingMaxCount);
	for(uint32_t i = 0; i < kIceRingMaxCount; i++) {
		iceRingObjects_.push_back(CreateIceRing());
		iceRingObjects_[i]->AttachTo(iceRings);
	}
}

//波紋を広げる
void IceRingSystem::Pulse(const Vector3& targetPos,float attackRange,float cooldownDuration) {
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
	iceRingObject->GetTransform().translate = {targetPos.x,0.0f,targetPos.z};

	//氷のリングを取得
	IceRing* iceRing = iceRingObject->GetComponent<IceRing>();
	iceRing->Setup(attackRange,cooldownDuration);
	//パラメータを設定
	iceRing->SetChillParameter(parameter_);
}

//寒気のパラメータの設定
void IceRingSystem::SetChillParameter(const ChillParameter& parameter) {
	parameter_ = parameter;
}

//氷のリングを生成
GameObject* IceRingSystem::CreateIceRing() {
	//ゲームオブジェクトを取得
	GameObject* gameObject = scene_->CreateGameObject();
	//非アクティブにする
	gameObject->SetIsActive(false);
	//ゼロでスケールを初期化
	gameObject->GetTransform().scale = Vector3::GetZero();
	//タグを設定
	gameObject->SetTag("IceRing");

	//Object3dを追加
	Object3d* object3d = gameObject->AddComponent<Object3d>();
	object3d->SetModel("iceRing");

	//IceRingの追加
	gameObject->AddComponent<IceRing>();

	return gameObject;
}

