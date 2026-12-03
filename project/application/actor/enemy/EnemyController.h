#pragma once
#include "Component.h"
#include <memory>

//前方宣言
class MovementCommand;
class JumpCommand;
class Enemy;
class MapChipField;

/// <summary>
/// 敵の操作
/// </summary>
class EnemyController :public Component {
private://列挙型
	//振る舞い
	enum class Behavior :uint32_t {
		kIdol,
		kMove,
		kStun,
		kCount
	};
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit EnemyController(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~EnemyController()override;

	/// <summary>
	/// セットアップ
	/// </summary>
	/// <param name="mapChipField">マップチップフィールド</param>
	void Setup(MapChipField* mapChipField);

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update()override;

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
	/// 進む方向を設定
	/// </summary>
	/// <param name="direction">進む方向</param>
	void SetDirection(const Vector3& direction);
private://メンバ関数
	/// <summary>
	/// 移動の初期化
	/// </summary>
	void InitializeMove();

	/// <summary>
	/// 移動の更新
	/// </summary>
	void UpdateMove();
private://メンバ変数
	//ゲームオブジェクト
	GameObject* gameObject_ = nullptr;
	//敵
	Enemy* enemy_ = nullptr;
	//進む方向
	Vector3 direction_ = {};
	//移動コマンド
	std::unique_ptr<MovementCommand>movementCommand_ = nullptr;
	//ジャンプコマンド
	std::unique_ptr<JumpCommand>jumpCommand_ = nullptr;
	//振る舞いの要求
	Behavior behaviorRequest_ = Behavior::kMove;
	//振る舞い
	Behavior behavior_ = Behavior::kCount;
	//マップチップフィールド
	MapChipField* mapChipField_ = nullptr;
};

