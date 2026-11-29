#include "IceRing.h"
#include "GameObject.h"
#include "MathUtility.h"
#include "Object3d.h"
#include "BaseScene.h"
#include "Logger.h"
#include "Easing.h"
#include "BaseCollider.h"
#include "Enemy.h"
#include <cassert>
#include <algorithm>

//コンストラクタ
IceRing::IceRing(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
IceRing::~IceRing() {
}

//セットアップ
void IceRing::Setup(float range,float interval) {
	attackRange_ = range;
	attackInterval_ = interval;

	InitializeAttack();

	//マテリアルをデフォルトに戻す
	for(uint32_t i = 0; i < object3d_->GetMaterialInstances().size(); i++) {
		object3d_->SetMaterialInstance(i,defaultMat_);
	}
}

//初期化
void IceRing::Initialize() {
	//ゲームオブジェクトを取得
	gameObject_ = GetOwner();
	//Object3dを取得
	object3d_ = gameObject_->GetComponent<Object3d>();
	if(!object3d_) {
		Logger::OutputLog("Object3dが取得できませんでした");
		assert(false);
		return;
	}
	object3d_->SetBlendMode(BlendMode::kScreen);
	//デフォルトマテリアルを生成
	BaseScene* scene = gameObject_->GetCurrentScene();
	MaterialTexturePaths texturePaths{
		.textureFilePath = "models/iceRing/FreezeTower_Wave_BaseColor.png",
		.environmentMap = "textures/skybox_cube.dds"
	};
	scene->AddMaterialInstance("defaultIceRingMat",texturePaths);
	MaterialInstance* defaultMat = scene->FindMaterialInstance("defaultIceRingMat");
	defaultMat->SetParameter("enabledLighting",uint32_t{0});
	defaultMat_ = scene->GetMaterialInstance("defaultIceRingMat");
}

//更新
void IceRing::Update() {
	UpdateAttack();
}

//接触した瞬間
void IceRing::OnTriggerEnter(BaseCollider* other) {
	GameObject* otherObject = other->GetOwner();
	if(otherObject->GetTag() == "Enemy") {
		//接触したのが敵だったら
		//敵を取得
		Enemy* enemy = otherObject->GetComponent<Enemy>();
		if(!enemy) {
			Logger::OutputLog("Enemyが取得できませんでした");
			assert(false);
			return;
		}
		//敵にパラメータを設定
		enemy->SetChillParameter(parameter_);
	}
}

//プロパティ一覧を登録
void IceRing::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
}

//複製
std::unique_ptr<Component> IceRing::Clone(GameObject* gameObject) const {
	std::unique_ptr<IceRing>cloneInstance = std::make_unique<IceRing>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string IceRing::GetTypeName() const {
	return "IceRing";
}

//寒気のパラメータを設定
void IceRing::SetChillParameter(const ChillParameter& parameter) {
	parameter_ = parameter;
}

//攻撃の初期化
void IceRing::InitializeAttack() {
	//攻撃タイマーをリセット
	attackTimer_ = 0.0f;
	//拡縮をゼロに初期化
	gameObject_->GetTransform().scale = Vector3::GetZero();
	//回転を初期化
	gameObject_->GetTransform().rotate = Quaternion::IdentityQuaternion();
	//開始時のスケール
	beginScale_ = gameObject_->GetTransform().scale;
	//開始時のオイラー角を取得
	beginEulerAngle = gameObject_->GetTransform().GetEulerAngle();
}

//攻撃の更新
void IceRing::UpdateAttack() {
	//攻撃タイマーを計測
	attackTimer_ += mathUtility::GetDeltaTime();

	//攻撃タイマーがインターバルをすぎたら
	if(attackTimer_ > attackInterval_) {
		gameObject_->SetIsActive(false);
		return;
	}

	//回転させる
	const float kRotSpeed = 1.0f;
	beginEulerAngle.y += kRotSpeed * mathUtility::GetDeltaTime();
	gameObject_->GetTransform().SetEulerAngle(beginEulerAngle);

	//半分のインターバル
	const float kHalfAttackInterval = attackInterval_ / 2.0f;
	//係数を計算
	const float t = std::clamp(attackTimer_ / kHalfAttackInterval,0.0f,1.0f);
	//目標のスケール
	Vector3 targetScale = {attackRange_,attackRange_,attackRange_};
	//スケールを線形補間
	Vector3 currentScale = Vector3::Lerp(beginScale_,targetScale,easing::EaseInOutExpo(t));

	//半分のインターバルを迎えたら
	if(attackTimer_ >= kHalfAttackInterval) {
		//色のブレンドをする係数
		const float blendProgress = std::clamp((attackTimer_ - kHalfAttackInterval) / kHalfAttackInterval,0.0f,1.0f);

		//最初の色
		Color beginColor = Color::GetWhite();
		//目標の色
		Color targetColor = {0.0f,0.0f,0.0f,1.0f};
		//現在の色
		Color currentColor = Color::Lerp(beginColor,targetColor,blendProgress);

		//色を反映
		for(uint32_t i = 0; i < object3d_->GetMaterialInstances().size(); i++) {
			object3d_->SetMaterialParameter(i,"color",currentColor);
		}
	}

	//スケールを反映
	gameObject_->GetTransform().scale = currentScale;
}
