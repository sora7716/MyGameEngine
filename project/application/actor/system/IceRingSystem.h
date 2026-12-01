#pragma once
#include "Component.h"
#include "DefenseObjectData.h"
#include "Vector3.h"
#include <vector>
#include <memory>

//前方宣言
class BaseScene;
class GameObject;

/// <summary>
/// 氷のリング管理システム
/// </summary>
class IceRingSystem :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit IceRingSystem(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~IceRingSystem()override;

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
	/// 波紋を広げる
	/// </summary>
	/// <param name="position">位置</param>
	/// <param name="attackRange">攻撃範囲</param>
	/// <param name="cooldownDuration">クールダウンの設定値</param>
	void Pulse(const Vector3& position,float attackRange,float cooldownDuration);

	/// <summary>
	/// 寒気のパラメータの設定
	/// </summary>
	/// <param name="parameter">パラメータ</param>
	void SetChillParameter(const FreezeParam& parameter);
private://メンバ関数
	/// <summary>
	/// 氷のリングを生成
	/// </summary>
	/// <returns>氷のリング</returns>
	GameObject* CreateIceRing();
private://定数
	//氷のリングの最大数
	static inline const uint32_t kIceRingMaxCount = 32;
private://メンバ変数
	//氷のリングの配列
	std::vector<GameObject*>iceRingObjects_;
	//シーン
	BaseScene* scene_ = nullptr;
	//寒気のパラメータ
	FreezeParam parameter_ = {};
};

