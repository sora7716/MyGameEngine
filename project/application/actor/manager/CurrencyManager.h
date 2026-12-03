#pragma once
#include "Component.h"
#include <string>
#include <cstdint>

/// <summary>
/// 所持金の管理
/// </summary>
class CurrencyManager :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit CurrencyManager(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~CurrencyManager()override;

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update()override;

	/// <summary>
	/// デバッグでImGuiを使えるようにする
	/// </summary>
	void DebugImGui()override;

	/// <summary>
	/// プロパティ一覧を登録
	/// </summary>
	/// <param name="registry">レジストリ</param>
	void RegisterProperties(PropertyRegistry* registry)override;

	/// <summary>
	/// 複製
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	/// <returns>コピーしたインスタンス</returns>
	std::unique_ptr<Component> Clone(GameObject* gameObject)const override;

	/// <summary>
	/// コンポーネントのタイプ名を返す
	/// </summary>
	/// <returns>コンポーネントのタイプ名</returns>
	std::string GetTypeName()const;

	/// <summary>
	/// 所持金のリセット
	/// </summary>
	void ResetCurrency();

	/// <summary>
	/// 所持金の追加
	/// </summary>
	/// <param name="addAmount">追加分</param>
	void AddCurrency(int32_t addAmount);

	/// <summary>
	/// 所持金の使用
	/// </summary>
	/// <param name="spendAmount">使用分</param>
	/// <returns>支払いが可能か</returns>
	bool SpendCurrency(int32_t spendAmount);

	/// <summary>
	/// 所持金の取得
	/// </summary>
	/// <returns>所持金</returns>
	int32_t GetCurrency()const;

	/// <summary>
	/// 表示用の所持金の取得
	/// </summary>
	/// <returns>表示用の所持金</returns>
	float GetDisplayCurrency()const;
private://メンバ関数
	/// <summary>
	/// 支払いが可能か確認
	/// </summary>
	/// <param name="spendAmount"></param>
	/// <returns>支払いが可能か</returns>
	bool CanAfford(int32_t spendAmount);

	/// <summary>
	/// 所持金の保存
	/// </summary>
	void SeveCurrency();

	/// <summary>
	/// 所持金を読み込み
	/// </summary>
	void LoadCurrency();
private://メンバ変数
	//保存するファイルパス
	std::string filePath_ = "save/playerData.json";
	//保存するラベル名
	std::string saveLabel_ = "currency";
	//現在の所持金
	int32_t currency_ = 0;
	//表示用の所持金
	float displayCurrency_ = 0.0f;
	//変更分
	float changeAmount_ = 0.0f;
	//表示用の所持金の増減する際の完了時間
	float currencyDuration_ = 0.5f;
};

