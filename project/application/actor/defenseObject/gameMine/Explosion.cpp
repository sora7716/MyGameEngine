#include "Explosion.h"
#include "GameObject.h"
#include "MathUtility.h"
#include "Easing.h"
#include "Object3d.h"
#include "MaterialInstance.h"
#include "Logger.h"
#include "BaseScene.h"
#include "Health.h"
#include "BaseCollider.h"
#include <algorithm>
#include <cassert>

//コンストラクタ
Explosion::Explosion(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
Explosion::~Explosion() {
}

//セットアップ
void Explosion::Setup(const Vector3& position) {
	Transform& transform = gameObject_->GetTransform();
	//スケールを設定
	transform.scale = Vector3::GetZero();
	//位置を設定
	transform.translate = position;
	//デフォルトマテリアルにする
	for(uint32_t i = 0; i < object3d_->GetMaterialInstances().size(); i++) {
		object3d_->SetMaterialInstance(i,defaultMat_);
	}

	//タイマーのリセット
	attackTimer_ = 0.0f;
	blendTimer_ = 0.0f;
}

//初期化
void Explosion::Initialize() {
	//ゲームオブジェクトの取得
	gameObject_ = GetOwner();
	//Object3dの取得
	object3d_ = gameObject_->GetComponent<Object3d>();
	if(!object3d_) {
		Logger::OutputLog("Object3dが取得できませんでした");
		assert(false);
		return;
	}
	//ブレンドモードを切り替え
	object3d_->SetBlendMode(BlendMode::kAdd);
	//シーンを取得
	BaseScene* scene = gameObject_->GetCurrentScene();
	//マテリアルの生成
	scene->AddMaterialInstance("defaultExplosionMat");
	MaterialInstance* defaultExplosionMat = scene->FindMaterialInstance("defaultExplosionMat");
	defaultExplosionMat->SetParameter("color",beginColor_);
	defaultExplosionMat->SetParameter("enabledLighting",uint32_t{0});
	defaultMat_ = scene->GetMaterialInstance("defaultExplosionMat");
}

//更新
void Explosion::Update() {
	//広がり切った時の色
	Color peakColor_ = {1.0f,0.5f,0.1f,1.0f};
	//消えていく色
	Color fadeColor_ = {0.6f,0.1f,0.0f,0.0f};

	//攻撃タイマーがインターバル内なら
	if(attackTimer_ < attackInterval_) {
		attackTimer_ += mathUtility::GetDeltaTime();

		//初期のスケール
		Vector3 beginScale = Vector3::GetZero();
		//目標位置
		float explosionRange = parameter_.explosionRange_;
		Vector3 targetScale = {explosionRange,explosionRange,explosionRange};

		float t = std::clamp(attackTimer_ / attackInterval_,0.0f,1.0f);

		//現在のスケール
		Vector3 currentScale = Vector3::Lerp(beginScale,targetScale,easing::EaseInOutExpo(t));

		//現在のスケールを反映
		Transform& transform = GetOwner()->GetTransform();
		transform.scale = currentScale;

		//色のブレンド
		ColorBlend(beginColor_,peakColor_,t);
		return;
	}

	//攻撃タイマーを過ぎたら
	//ブレンドタイマーを計測
	blendTimer_ += mathUtility::GetDeltaTime();

	//ブレンドタイマーがインターバルを過ぎたら
	if(blendTimer_ >= blendInterval_) {
		gameObject_->SetIsActive(false);
		return;
	}

	//係数を求める
	float blend = std::clamp(blendTimer_ / blendInterval_,0.0f,1.0f);

	//色のブレンド
	ColorBlend(peakColor_,fadeColor_,blend);

	//ダメージを与える
	ApplyDamage();
}

//接触した瞬間
void Explosion::OnTriggerEnter(BaseCollider* other) {
	GameObject* otherObject = other->GetOwner();
	if(otherObject->GetTag() == "Enemy") {
		//攻撃対象と名前が一致しているか確認
		for(GameObject* attackTarget : attackTargets_) {
			if(attackTarget->GetName() == otherObject->GetName()) {
				return;
			}
		}
		//攻撃対象に追加
		attackTargets_.push_back(otherObject);
	}
}

//プロパティ一覧を登録
void Explosion::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
}

//複製
std::unique_ptr<Component> Explosion::Clone(GameObject* gameObject) const {
	std::unique_ptr<Explosion>cloneInstance = std::make_unique<Explosion>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string Explosion::GetTypeName() const {
	return "Explosion";
}

//パラメータの設定
void Explosion::SetGameMineParameter(const ExplosionParameter& parameter) {
	parameter_ = parameter;
}

//色のブレンド
void Explosion::ColorBlend(Color& beginColor,Color& targetColor,float t) {
	//現在のカラー
	Color currentColor = Color::Lerp(beginColor,targetColor,t);

	//カラーを反映
	for(uint32_t i = 0; i < object3d_->GetMaterialInstances().size(); i++) {
		object3d_->SetMaterialParameter(i,"color",currentColor);
		object3d_->SetMaterialParameter(i,"enabledLighting",uint32_t{0});
	}
}

//ダメージを与える
void Explosion::ApplyDamage() {
	//攻撃対象画からなら
	if(attackTargets_.empty()) {
		return;
	}

	//核攻撃対象にアクセス
	for(GameObject* attackTarget : attackTargets_) {
		Health* health = attackTarget->GetComponent<Health>();
		if(!health) {
			Logger::OutputLog("Healthが取得できませんでした");
			assert(false);
			return;
		}
		//ダメージを受ける
		health->ApplyDamage(parameter_.explosionPower_);
	}

	//攻撃対象をクリア
	attackTargets_.clear();
}