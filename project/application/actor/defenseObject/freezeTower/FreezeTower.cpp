#include "FreezeTower.h"
#include "GameObject.h"
#include "Object3d.h"
#include "BaseScene.h"
#include "Logger.h"
#include "ImGuiManager.h"
#include "MathUtility.h"
#include "Easing.h"
#include "BaseCollider.h"
#include "IceRingManager.h"
#include <cassert>

//コンストラクタ
FreezeTower::FreezeTower(GameObject* gameObject) :BaseDefenseObject(gameObject) {
}

//デストラクタ
FreezeTower::~FreezeTower() {
}

//セットアップ
void FreezeTower::Setup(IceRingManager* iceRingSystem) {
	assert(iceRingSystem);
	iceRingSystem_ = iceRingSystem;
}

//初期化
void FreezeTower::Initialize() {
	//ゲームオブジェクトを取得
	gameObject_ = GetOwner();
	//Object3dを取得
	object3d_ = gameObject_->GetComponent<Object3d>();
	if(!object3d_) {
		Logger::OutputLog("Object3dが取得できませんでした");
		assert(false);
		return;
	}
	//ブレンドモードを切り替え
	object3d_->SetBlendMode(BlendMode::kPremultipliedAlpha);
	//シーンの取得
	BaseScene* scene = gameObject_->GetCurrentScene();
	//デフォルトのマテリアルを追加
	MaterialTexturePaths defaultTexturePaths = {
		.textureFilePath = "models/freezeTower/FreezeTower_BaseColor.png",
		.environmentMap = "textures/skybox_cube.dds"
	};
	scene->AddMaterialInstance("defaultFreezeMat",defaultTexturePaths);
	defaultMat_ = scene->GetMaterialInstance("defaultFreezeMat");
}

//更新
void FreezeTower::Update() {
	//要求があった場合
	if(behaviorRequest_ != Behavior::kCount) {
		//要求をコピー
		behavior_ = behaviorRequest_;
		//要求をリセット
		behaviorRequest_ = Behavior::kCount;
		//初期化
		switch(behavior_) {
			case FreezeTower::Behavior::kIdol:
				ResetDefaultMaterial();
				break;
			case FreezeTower::Behavior::kAttack:
				InitializeAttack();
				break;
		}
	}

	//更新
	switch(behavior_) {
		case FreezeTower::Behavior::kIdol:
			if(coolDownTimer_ > 0.0f) {
				//クールダウンを計測
				coolDownTimer_ -= mathUtility::GetDeltaTime();
			} else {
				//0で固定
				coolDownTimer_ = 0.0f;
			}
			break;
		case FreezeTower::Behavior::kAttack:
			UpdateAttack();
			break;
	}
}

//接触中
void FreezeTower::OnTriggerStay(BaseCollider* other) {
	GameObject* otherObject = other->GetOwner();
	if(otherObject->GetTag() == "Enemy") {
		//クールダウンがまだ残っている場合
		if(coolDownTimer_ > 0.0f) {
			return;
		}

		if(behavior_ != Behavior::kAttack) {
			//攻撃の要求をする
			behaviorRequest_ = Behavior::kAttack;
		}
	}
}

//デバッグでImGuiを使えるようにする
void FreezeTower::DebugImGui() {
#ifdef USE_IMGUI
	ImGui::Begin("氷結のタワー");
	if(ImGui::Button("もう一度アニメーションを再生")) {
		InitializeAttack();
	}
	ImGui::End();
#endif // USE_IMGUI
}

//プロパティ一覧
void FreezeTower::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("浮かぶ高さ",floatHeight_);
	registry->Add("攻撃のインターバル",attackInterval_);
	registry->Add("クールダウンの設定値",cooldownDuration_);
}

//複製
std::unique_ptr<Component> FreezeTower::Clone(GameObject* gameObject) const {
	std::unique_ptr<FreezeTower>cloneInstance = std::make_unique<FreezeTower>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定を複製
	cloneInstance->SetEnabled(this->IsEnabled());

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string FreezeTower::GetTypeName() const {
	return "FreezeTower";
}

//攻撃範囲を設定
void FreezeTower::SetAttackRange(float range) {
	attackRange_ = range;
}

//攻撃の初期化
void FreezeTower::InitializeAttack() {
	//クリスタルのトランスフォーム
	Transform crystalsTransform = object3d_->GetNodeLocalTransform("FreezeTower/FreezeTower_Crystals");
	//攻撃タイマーのリセット
	attackTimer_ = 0.0f;
	//開始の位置
	beginPosY_ = crystalsTransform.translate.y;
}

//攻撃の更新
void FreezeTower::UpdateAttack() {
	//攻撃タイマーの計測
	attackTimer_ += mathUtility::GetDeltaTime();
	//クリスタルのTransformを取得
	Transform crystalsTransform = object3d_->GetNodeLocalTransform("FreezeTower/FreezeTower_Crystals");

	//攻撃タイマーがインターバルを超えたら
	if(attackTimer_ >= attackInterval_) {
		//氷のリングを出す
		iceRingSystem_->Pulse(gameObject_->GetWorldPos(),attackRange_,cooldownDuration_);
		//待機状態に戻す
		behaviorRequest_ = Behavior::kIdol;
		//クールダウンを設定
		coolDownTimer_ = cooldownDuration_;
		//Transformを設定
		crystalsTransform.translate.y = beginPosY_;
		object3d_->SetNodeLocalTransform("FreezeTower/FreezeTower_Crystals",crystalsTransform);
		return;
	}

	//目標の位置
	float targetPosY = beginPosY_ + floatHeight_;
	//インターバルの半分
	const float halfAttackInterval = attackInterval_ / 2.0f;
	//現在の位置
	float currentPosY = 0.0f;
	//開始時のカラー
	const Color beginColor = Color::GetWhite();
	//目標のカラー
	const Color targetColor = {1.0f,1.0f,1.0f,0.0f};
	//現在のカラー
	Color currentColor = {};
	if(attackTimer_ < halfAttackInterval) {
		//浮き上がるときの係数を計算
		float floatProgress = std::clamp(attackTimer_ / halfAttackInterval,0.0f,1.0f);

		//カラーの補間
		currentColor = Color::Lerp(beginColor,targetColor,floatProgress);

		//線形補間した結果を現在の位置に設定
		currentPosY = std::lerp(beginPosY_,targetPosY,easing::EaseOutExpo(floatProgress));
	} else {
		//落ちるときの係数を計算
		const float fallProgress = std::clamp((attackTimer_ - halfAttackInterval) / halfAttackInterval,0.0f,1.0f);

		//カラーの補間
		currentColor = Color::Lerp(targetColor,beginColor,fallProgress);

		//線形補間した結果を現在の位置に設定
		currentPosY = std::lerp(targetPosY,beginPosY_,easing::EaseOutBounce(fallProgress));
	}
	//色を設定
	object3d_->SetMaterialParameter(0,"color",currentColor);
	object3d_->SetMaterialParameter(1,"color",currentColor);
	object3d_->SetMaterialParameter(2,"color",currentColor);
	object3d_->SetMaterialParameter(3,"color",currentColor);

	//TransformのYに現在の位置を代入
	crystalsTransform.translate.y = currentPosY;

	//Transformを設定
	object3d_->SetNodeLocalTransform("FreezeTower/FreezeTower_Crystals",crystalsTransform);
}

//デフォルトマテリアルにリセット
void FreezeTower::ResetDefaultMaterial() {
	for(uint32_t i = 0; i < object3d_->GetMaterialInstances().size(); i++) {
		object3d_->SetMaterialInstance(i,defaultMat_);
	}
}