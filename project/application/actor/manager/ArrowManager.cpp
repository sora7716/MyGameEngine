#include "ArrowManager.h"
#include "BaseScene.h"
#include "GameObject.h"
#include "Object3d.h"
#include "Arrow.h"
#include "BoxCollider.h"
//コンストラクタ
ArrowManager::ArrowManager(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
ArrowManager::~ArrowManager() {
}

//初期化
void ArrowManager::Initialize() {
	scene_ = GetOwner()->GetCurrentScene();
	GetOwner()->SetName("矢の塊");
	//弓を生成
	arrowObjects_.reserve(kArrowMaxCount);
	for(uint32_t i = 0; i < kArrowMaxCount; i++) {
		arrowObjects_.push_back(CreateArrow());
		arrowObjects_[i]->AttachTo(GetOwner());
	}
}

//複製
std::unique_ptr<Component> ArrowManager::Clone(GameObject* gameObject) const {
	std::unique_ptr<ArrowManager>cloneInstance = std::make_unique<ArrowManager>(gameObject);

	cloneInstance->SetEnabled(this->IsEnabled());

	cloneInstance->arrowObjects_ = this->arrowObjects_;
	cloneInstance->attackPower_ = this->attackPower_;

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string ArrowManager::GetTypeName() const {
	return "ArrowSystem";
}

//プロパティ一覧
void ArrowManager::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("攻撃力",attackPower_);
}

//撃つ
void ArrowManager::Fire(const Vector3& targetPos,const Matrix4x4& headWorldMatrix) {
	//使用できるゲームオブジェクトのインデックスを設定
	uint32_t arrowIndex = 0;
	for(uint32_t i = 0; i < arrowObjects_.size(); i++) {
		if(!arrowObjects_[i]->IsActive()) {
			arrowIndex = i;
			break;
		}

		//見つからなかった場合
		if(i == arrowObjects_.size() - 1) {
			return;
		}
	}

	//矢のオブジェクトを取得
	GameObject* arrowObject = arrowObjects_[arrowIndex];
	arrowObject->SetIsActive(true);
	//矢の追加
	Arrow* arrow = arrowObject->GetComponent<Arrow>();
	Vector3 arrowPosition = Vector3(0.0f,0.5f,0.0f) * headWorldMatrix;
	arrow->Setup(targetPos,arrowPosition,attackPower_);//セットアップ
}

//攻撃力
void ArrowManager::SetAttackPower(float power) {
	attackPower_ = power;
}

//矢の生成
GameObject* ArrowManager::CreateArrow() {
	//ゲームオブジェクトを生成
	GameObject* gameObject = scene_->CreateGameObject();
	gameObject->SetName("arrow");
	//タグを設定
	gameObject->SetTag("Arrow");
	//生存フラグはすべてfalse
	gameObject->SetIsActive(false);

	//Object3dを追加
	Object3d* object3d = gameObject->AddComponent<Object3d>();
	object3d->SetModel("arrow");

	//矢を設定
	gameObject->AddComponent<Arrow>();

	//Boxコライダーの追加
	BoxCollider* boxCollider = gameObject->AddComponent<BoxCollider>();
	boxCollider->SetSize({0.5f,0.5f,1.0f});
	boxCollider->SetBodyType(BodyType::kDynamic);
	boxCollider->SetIsTrigger(true);

	return gameObject;
}
