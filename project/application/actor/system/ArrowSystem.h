#pragma once
#include "Component.h"
#include "Matrix4x4.h"
#include "Vector3.h"
#include <vector>
#include <memory>

//前方宣言
class BaseScene;
class GameObject;

/// <summary>
/// 矢の管理システム
/// </summary>
class ArrowSystem :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit ArrowSystem(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~ArrowSystem()override;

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
	/// 撃つ
	/// </summary>
	/// <param name="targetPos">攻撃対象の位置</param>
	/// <param name="headWorldMatrix">頭のワールド行列</param>
	void Fire(const Vector3& targetPos,const Matrix4x4& headWorldMatrix);

	/// <summary>
	/// 攻撃力の設定
	/// </summary>
	/// <param name="power">攻撃力</param>
	void SetAttackPower(float power);
private://メンバ関数
	/// <summary>
	/// 矢の生成
	/// </summary>
	/// <returns>ゲームオブジェクト</returns>
	GameObject* CreateArrow();
private://定数
	//矢の最大数
	static inline const uint32_t kArrowMaxCount = 32;
private://メンバ変数
	//シーン
	BaseScene* scene_ = nullptr;
	//矢のゲームオブジェクト
	std::vector<GameObject*>arrowObjects_;
	//矢の攻撃力
	float attackPower_ = 0.0f;
};

