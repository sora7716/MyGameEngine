#pragma once
#include "Component.h"
#include "Vector3.h"
#include "DefenseObjectData.h"
#include <vector>
#include <memory>

//前方宣言
class BaseScene;
class GameObject;

/// <summary>
/// 落雷管理のシステム
/// </summary>
class LightningStrikeSystem :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit LightningStrikeSystem(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~LightningStrikeSystem()override;

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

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
	std::string GetTypeName()const override;

	/// <summary>
	/// プロパティ一覧を登録
	/// </summary>
	/// <param name="registry">レジストリ</param>
	void RegisterProperties(PropertyRegistry* registry) override;

	/// <summary>
	/// 落雷する
	/// </summary>
	/// <param name="targetPos">落ちる場所</param>
	void Strike(const Vector3& targetPos);

	/// <summary>
	/// ショックパラメータを設定
	/// </summary>
	/// <param name="parameter">ショックパラメータ</param>
	void SetShockParameter(const ThunderParam& parameter);
private://メンバ関数
	/// <summary>
	/// 落雷の生成
	/// </summary>
	/// <returns></returns>
	GameObject* CreateLightningStrike();
private://定数
	//落雷の最大数
	static inline const uint32_t kLightningStrikeMaxCount = 32;
private://メンバ変数
	//シーン
	BaseScene* scene_ = nullptr;
	//落雷の配列
	std::vector<GameObject*>lightningStrikeObjects_;
	//ショックパラメータ
	ThunderParam parameter_ = {};
};

