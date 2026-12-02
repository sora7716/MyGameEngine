#pragma once
#include "Matrix4x4.h"
#include <cstdint>
/// <summary>
/// 3次元ベクトル
/// </summary>
struct Vector3 final {
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;

	/// <summary>
	/// すべて1.0fのベクトルを取得
	/// </summary>
	/// <returns>Vector3</returns>
	static Vector3 GetOne();

	/// <summary>
	/// すべて0.0fのベクトルを取得
	/// </summary>
	/// <returns>Vector3</returns>
	static Vector3 GetZero();

	/// <summary>
	/// Y軸だけに1.0fのベクトルを取得
	/// </summary>
	/// <returns>Vector3</returns>
	static Vector3 GetUp();

	/// <summary>
	/// Y軸だけに-1.0fのベクトルを取得
	/// </summary>
	/// <returns>Vector3</returns>
	static Vector3 GetDown();

	/// <summary>
	/// X軸だけに-1.0fのベクトルを取得
	/// </summary>
	/// <returns>Vector3</returns>
	static Vector3 GetLeft();

	/// <summary>
	/// X軸だけに1.0fのベクトルを取得
	/// </summary>
	/// <returns>Vector3</returns>
	static Vector3 GetRight();

	/// <summary>
	/// Z軸だけに1.0fのベクトルを取得
	/// </summary>
	/// <returns>Vector3</returns>
	static Vector3 GetForward();

	/// <summary>
	/// Z軸だけに-1.0fのベクトルを取得
	/// </summary>
	/// <returns>Vector3</returns>
	static Vector3 GetBack();

	/// <summary>
	/// クランプ
	/// </summary>
	/// <param name="min">最小値</param>
	/// <param name="max">最大値</param>
	/// <returns>クランプした値</returns>
	Vector3 Clamp(float min,float max);

	/// <summary>
	/// 最小値
	/// </summary>
	/// <param name="v">ベクトル</param>
	/// <returns>最小値</returns>
	Vector3 Min(const Vector3& v)const;

	/// <summary>
	/// 最小値
	/// </summary>
	/// <param name="v1">ベクトル1</param>
	/// <param name="v2">ベクトル2</param>
	/// <returns>最小値</returns>
	Vector3 Min(const Vector3& v1,const Vector3& v2)const;

	/// <summary>
	/// 最大値
	/// </summary>
	/// <param name="v">ベクトル</param>
	/// <returns>最大値</returns>
	Vector3 Max(const Vector3& v)const;

	/// <summary>
	/// 最大値
	/// </summary>
	/// <param name="v1">ベクトル1</param>
	/// <param name="v2">ベクトル2</param>
	/// <returns>最大値</returns>
	Vector3 Max(const Vector3& v1,const Vector3& v2)const;

	/// <summary>
	/// 最小値
	/// </summary>
	/// <returns>最小値</returns>
	float Min()const;

	/// <summary>
	/// 最大値
	/// </summary>
	/// <returns>最大値</returns>
	float Max()const;

	/// <summary>
	/// 絶対値
	/// </summary>
	/// <returns>絶対値</returns>
	Vector3 Abs()const;

	/// <summary>
	/// 小数点切り捨て
	/// </summary>
	/// <returns>小数点切り捨て</returns>
	Vector3 Floor()const;

	/// <summary>
	/// 長さ(ノルム)
	/// </summary>
	/// <returns>長さ(ノルム)</returns>
	float Length()const;

	/// <summary>
	/// 長さ(平方根を使用しない)
	/// </summary>
	/// <returns>長さ(平方根を使用しない)</returns>
	float LengthSquared();

	/// <summary>
	/// 正規化
	/// </summary>
	/// <returns>正規化</returns>
	Vector3 Normalize()const;

	/// <summary>
	/// 内積
	/// </summary>
	/// <param name="v">ベクトル</param>
	/// <returns>内積</returns>
	float Dot(const Vector3& v)const;

	/// <summary>
	/// クロス積
	/// </summary>
	/// <param name="v">ベクトル</param>
	/// <returns>クロス積</returns>
	Vector3 Cross(const Vector3& v)const;

	/// <summary>
	/// 線形補間
	/// </summary>
	/// <param name="begin">最初のベクトル</param>
	/// <param name="end">最後のベクトル</param>
	/// <param name="frame">フレーム</param>
	/// <returns>現在のベクトル</returns>
	static Vector3 Lerp(const Vector3& begin,const Vector3& end,float frame);

	//加法
	Vector3 operator+(const Vector3& v)const;
	//減法
	Vector3 operator-(const Vector3& v)const;
	//乗法
	Vector3 operator*(const Vector3& v)const;
	//乗法(行列)
	Vector3 operator*(const Matrix4x4& m)const;
	//除法
	Vector3 operator/(const Vector3& v)const;
	//加法(複合)
	Vector3& operator+=(const Vector3& v);
	//減法(複合)
	Vector3& operator-=(const Vector3& v);
	//乗法(複合)
	Vector3& operator*=(const Vector3& v);

	//除法(複合)
	Vector3& operator/=(const Vector3& v);
	// スカラー倍
	Vector3 operator*(float n)const;
	// スカラー倍(複合)
	Vector3& operator*=(float n);
	//減法(float)
	Vector3 operator-(float n)const;
	// 除法(float複合)
	Vector3& operator/=(float n);
	//除法(float)
	Vector3 operator/(float n)const;
	//加法(float)
	Vector3 operator+(float n);
	//加法(float)
	Vector3& operator+=(float n);
	//マイナスにする
	Vector3 operator-()const;
	// vのほうが小さい
	bool operator<(const Vector3& v);
};
//float*Vector3
const Vector3 operator*(float n,const Vector3& v);

/// <summary>
/// 3次元ベクトルの整数型
/// </summary>
struct Vector3Int {
	int32_t x = 0;
	int32_t y = 0;
	int32_t z = 0;

	//Vector3Int同士の比較
	bool operator<(const Vector3Int& v)const;

	//Vector3Intが一致しているか
	bool operator!=(const Vector3Int& v)const;

	//Vector3からVector3Intへ変換
	Vector3Int& operator=(const Vector3& v);

	//加算
	Vector3Int operator+(const Vector3Int& v)const;
};