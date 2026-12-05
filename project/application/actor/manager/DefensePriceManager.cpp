#include "DefensePriceManager.h"
#include "PatchSystem.h"
#include "ImGuiManager.h"
#include <cassert>
#include <algorithm>
//バフかデバフか何もしないかを抽選
PatchSystem::PatchType RollBuffDeBuffRate(PatchSystem::BuffDeBuffRate rate,RandomUtility* randomUtility) {
	//1~100を回す
	float roll = randomUtility->GetRandomValue(1.0f,100.0f);

	//バフの確率以下なら
	if(roll <= rate.buffRate) {
		return PatchSystem::PatchType::kBuff;
	}

	//バフの確率＋デバフの確率以下なら
	if(roll <= rate.buffRate + rate.deBuffRate) {
		return PatchSystem::PatchType::kDeBuff;
	}

	//それ以外なら
	return PatchSystem::PatchType::kNoChange;
}

//コンストラクタ
DefensePriceManager::DefensePriceManager(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
DefensePriceManager::~DefensePriceManager() {
}

//セットアップ
void DefensePriceManager::Setup(PatchSystem* patchSystem) {
	//パッチシステムの記録
	assert(patchSystem);
	patchSystem_ = patchSystem;
	//ランダムユーティリティの生成
	randomUtility_ = RandomUtility::Create();
}

//初期化
void DefensePriceManager::Initialize() {
	//価格を設定
	SetDefenseObjectPriceByType(DefenseObjectType::kWall,100);
	SetDefenseObjectPriceByType(DefenseObjectType::kThunder,1);
	SetDefenseObjectPriceByType(DefenseObjectType::kFreeze,1);
	SetDefenseObjectPriceByType(DefenseObjectType::kBow,1);
	SetDefenseObjectPriceByType(DefenseObjectType::kGameMine,1);

	//初期値を記録
	beginPrices_ = prevPrices_;
	//新しい価格を設定
	newPrices_ = prevPrices_;
}

//更新
void DefensePriceManager::Update() {
	//価格を更新を適応
	ApplyPricePatch();
}

//価格のパッチを適応
void DefensePriceManager::ApplyPricePatch() {
	//ウェーブが終了していなかったら
	if(!patchSystem_->IsWaveEnd()) {
		return;
	}
	//ウェーブの終了の通知をfalseにする
	patchSystem_->SetIsWaveEnd(false);

	//新しい価格を前の価格に変更
	prevPrices_ = newPrices_;
	//価格の更新
	for(uint32_t i = 0; i < kDefenseObjectTypeCount; i++) {
		PatchValue(static_cast<DefenseObjectType>(i));
	}
}

//デバッグでImGuiを使えるようにする
void DefensePriceManager::DebugImGui() {
	ImGui::Text("壁の価格:%d -> %d",GetPrevPriceByType(DefenseObjectType::kWall),GetNewPriceByType(DefenseObjectType::kWall));
	ImGui::Text("雷の価格:%d -> %d",GetPrevPriceByType(DefenseObjectType::kThunder),GetNewPriceByType(DefenseObjectType::kThunder));
	ImGui::Text("氷の価格:%d -> %d",GetPrevPriceByType(DefenseObjectType::kFreeze),GetNewPriceByType(DefenseObjectType::kFreeze));
	ImGui::Text("弓の価格:%d -> %d",GetPrevPriceByType(DefenseObjectType::kBow),GetNewPriceByType(DefenseObjectType::kBow));
	ImGui::Text("爆の価格:%d -> %d",GetPrevPriceByType(DefenseObjectType::kGameMine),GetNewPriceByType(DefenseObjectType::kGameMine));
}

//プロパティ一覧を登録
void DefensePriceManager::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("価格の変動の幅(最小)",minChangeRate_);
	registry->Add("価格の変動の幅(最大)",maxChangeRate_);
}

//複製
std::unique_ptr<Component> DefensePriceManager::Clone(GameObject* gameObject) const {
	std::unique_ptr<DefensePriceManager>cloneInstance = std::make_unique<DefensePriceManager>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string DefensePriceManager::GetTypeName() const {
	return "DefensePriceManager";
}

//防衛オブジェクト価格を設定
void DefensePriceManager::SetDefenseObjectPriceByType(DefenseObjectType type,int32_t value) {
	prevPrices_[static_cast<uint32_t>(type)] = value;
}

//防衛オブジェクトの過去の価格を取得
int32_t DefensePriceManager::GetPrevPriceByType(DefenseObjectType type)const {
	if(type == DefenseObjectType::kCount) {
		return 0;
	}
	return prevPrices_[static_cast<uint32_t>(type)];
}

//防衛オブジェクトの新しい価格を取得
int32_t DefensePriceManager::GetNewPriceByType(DefenseObjectType type) const {
	if(type == DefenseObjectType::kCount) {
		return 0;
	}
	return newPrices_[static_cast<uint32_t>(type)];
}

//パッチしたときの値を計算
void DefensePriceManager::PatchValue(DefenseObjectType type) {
	//倍率
	PatchSystem::BuffDeBuffRate rate = patchSystem_->GetChangeStatusRate(type);
	//現在の値
	float currentValue = static_cast<float>(GetPrevPriceByType(type));
	//開始位置
	int32_t beginValue = beginPrices_[static_cast<uint32_t>(type)];

	//パッチのタイプを取得
	PatchSystem::PatchType patchType = RollBuffDeBuffRate(rate,randomUtility_.get());
	//変化なしなら
	if(patchType == PatchSystem::PatchType::kNoChange) {
		//新しい値に代入
		newPrices_[static_cast<uint32_t>(type)] = static_cast<int32_t>(currentValue);
		return;
	}

	//減らしたほうがバフなのか見る
	float resultValue = currentValue;

	//バフデバフで値を判定
	switch(patchType) {
		case PatchSystem::PatchType::kBuff:
			resultValue = IncreaseValue(currentValue);
			break;
		case PatchSystem::PatchType::kDeBuff:
			resultValue = DecreaseValue(currentValue);
			break;
	}

	//上限と下限を設定
	resultValue = std::clamp(resultValue,beginValue * minChangeScale_,beginValue * maxChangeScale_);

	//新しい値に代入
	newPrices_[static_cast<uint32_t>(type)] = static_cast<int32_t>(resultValue);
}

//値を増やす
float DefensePriceManager::IncreaseValue(float baseValue) {
	//割合を取得
	const float increaseRate = randomUtility_->GetRandomValue(minChangeRate_,maxChangeRate_) / 100.0f;

	return baseValue * (1.0f + increaseRate);
}

//値を減らす
float DefensePriceManager::DecreaseValue(float baseValue) {
	//割合を取得
	const float decreaseRate = randomUtility_->GetRandomValue(minChangeRate_,maxChangeRate_) / 100.0f;

	return baseValue * (1.0f - decreaseRate);
}