#include "Explosion.h"
#include "GameObject.h"
#include "MathUtility.h"
#include "Easing.h"
#include <algorithm>

//コンストラクタ
Explosion::Explosion(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
Explosion::~Explosion() {
}

//セットアップ
void Explosion::Setup(const Vector3& position) {
	Transform& transform = GetOwner()->GetTransform();
	//スケールを設定
	transform.scale = Vector3::GetZero();
	//位置を設定
	transform.translate = position;
}

//初期化
void Explosion::Initialize() {
}

//更新
void Explosion::Update() {
	attackTimer_ += mathUtility::GetDeltaTime();
	if(attackTimer_ >= attackInterval_) {
		return;
	}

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
void Explosion::SetParameter(const GameMineParameter& parameter) {
	parameter_ = parameter;
}
