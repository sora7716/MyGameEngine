#include "CurrencyManager.h"
#include "MathUtility.h"
#include "ImGuiManager.h"
#include "Logger.h"
#include "SaveLoadUtility.h"
#include <algorithm>

//コンストラクタ
CurrencyManager::CurrencyManager(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
CurrencyManager::~CurrencyManager() {
	//解放されるときに値を保存
	//SeveCurrency();
}

//初期化
void CurrencyManager::Initialize() {
	//セーブデータの読み込みをする
	//LoadCurrency();
}

//更新
void CurrencyManager::Update() {
	//1フレームで動く量
	float stepAmount = std::abs((changeAmount_ / currencyDuration_) * mathUtility::GetDeltaTime());
	//残り
	float remaining = static_cast<float>(currency_) - displayCurrency_;
	//表示用の所持金を補間する
	displayCurrency_ += std::clamp(remaining,-stepAmount,stepAmount);
}

//デバッグでImGuiを使えるようにする
void CurrencyManager::DebugImGui() {
#ifdef USE_IMGUI
	ImGui::Begin("所持金の管理について");
	if(ImGui::Button("100追加")) {
		AddCurrency(100);
	}
	if(ImGui::Button("100使用")) {
		SpendCurrency(100);
	}

	if(ImGui::Button("保存する")) {
		SeveCurrency();
	}
	if(ImGui::Button("読み込みをする")) {
		LoadCurrency();
	}
	ImGui::End();
#endif // USE_IMGUI

}

//プロパティ一覧を登録
void CurrencyManager::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("現在の所持金",currency_);
	registry->Add("表示用の所持金",displayCurrency_);
	registry->Add("変更分",changeAmount_);
}

//複製
std::unique_ptr<Component> CurrencyManager::Clone(GameObject* gameObject) const {
	std::unique_ptr<CurrencyManager>cloneInstance = std::make_unique<CurrencyManager>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string CurrencyManager::GetTypeName() const {
	return "CurrencyManager";
}

//所持金のリセット
void CurrencyManager::ResetCurrency() {
	currency_ = 0;
	displayCurrency_ = 0.0f;
	changeAmount_ = 0.0f;
}

//所持金の追加
void CurrencyManager::AddCurrency(int32_t addAmount) {
	//マイナスの値を渡されたら
	if(addAmount < 0) {
		return;
	}

	//所持金に追加
	currency_ += addAmount;
	//差分を求める
	changeAmount_ = static_cast<float>(currency_) - displayCurrency_;
}

//所持金の使用
bool CurrencyManager::SpendCurrency(int32_t spendAmount) {
	//マイナスの値を渡されたら
	if(spendAmount < 0) {
		return false;
	}

	//支払うことができなければ
	if(!CanAfford(spendAmount)) {
		return false;
	}

	//所持金を減らす
	currency_ -= spendAmount;
	//差分を求める
	changeAmount_ = static_cast<float>(currency_) - displayCurrency_;

	return true;
}

//所持金の取得
int32_t CurrencyManager::GetCurrency() const {
	return currency_;
}

//表示用の所持金の取得
float CurrencyManager::GetDisplayCurrency() const {
	return displayCurrency_;
}

//支払いが可能か確認
bool CurrencyManager::CanAfford(int32_t spendAmount) {
	if(currency_ >= spendAmount) {
		return true;
	}

	return false;
}

//所持金の保存
void CurrencyManager::SeveCurrency() {
	//保存する
	saveLoadUtility::Save(filePath_,saveLabel_,currency_,4);
}

//所持金の読み込み
void CurrencyManager::LoadCurrency() {
	nlohmann::json jsonData;
	bool success = saveLoadUtility::Load(filePath_,saveLabel_,jsonData);

	//失敗したら
	if(!success) {
		Logger::OutputLog("所持金のセーブデータの読み込みが失敗しました");
		return;
	}

	//成功したら
	currency_ = jsonData.at(saveLabel_).get<int32_t>();
	displayCurrency_ = static_cast<float>(currency_);
	changeAmount_ = 0.0f;
}
