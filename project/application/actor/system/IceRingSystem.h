#pragma once
#include "EnemyData.h"
#include "Vector3.h"
#include <vector>
#include <memory>

//前方宣言
class BaseScene;
class GameObject;

/// <summary>
/// 氷のリング管理システム
/// </summary>
class IceRingSystem {
public://静的メンバ関数
	/// <summary>
	/// 生成
	/// </summary>
	/// <param name="scene">シーン</param>
	/// <returns>インスタンス</returns>
	static std::unique_ptr<IceRingSystem>Create(BaseScene* scene);
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	IceRingSystem();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~IceRingSystem();

	/// <summary>
	/// 初期化
	/// </summary>
	/// <param name="scene">シーン</param>
	void Initialize(BaseScene* scene);

	/// <summary>
	/// 波紋を広げる
	/// </summary>
	/// <param name="targetPos">設置対象の位置</param>
	/// <param name="attackRange">攻撃範囲</param>
	/// <param name="cooldownDuration">クールダウンの設定値</param>
	void Pulse(const Vector3& targetPos,float attackRange,float cooldownDuration);

	/// <summary>
	/// 寒気のパラメータの設定
	/// </summary>
	/// <param name="parameter">パラメータ</param>
	void SetChillParameter(const ChillParameter& parameter);
private://メンバ関数
	/// <summary>
	/// 氷のリングを生成
	/// </summary>
	/// <returns>氷のリング</returns>
	GameObject* CreateIceRing();
private://定数
	//氷のリングの最大数
	static inline const uint32_t kIceRingMaxCount = 1024;
private://メンバ変数
	//氷のリングの配列
	std::vector<GameObject*>iceRingObjects_;
	//シーン
	BaseScene* scene_ = nullptr;
	//寒気のパラメータ
	ChillParameter parameter_ = {};
	//対象の位置
	Vector3 targetPos_ = {};
};

