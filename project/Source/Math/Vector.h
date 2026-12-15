#pragma once

namespace Tuna {
	//=====================================================================
	// ベクトル構造体
	//=====================================================================

	// 2次元ベクトル
	struct Vector2 {
		float x;
		float y;
	};

	// 3次元ベクトル
	struct Vector3 {
		float x;
		float y;
		float z;
	};

	// 4次元ベクトル
	struct Vector4 {
		float x;
		float y;
		float z;
		float w;
	};

	//=====================================================================
	// 演算子オーバーロード
	//=====================================================================

	//====================
	// Vector2
	//====================

	// 加算
	inline Vector2 operator+(const Vector2 &lhs, const Vector2 &rhs) {
		return { lhs.x + rhs.x, lhs.y + rhs.y };
	}

	// 加算代入
	inline Vector2 &operator+=(Vector2 &lhs, const Vector2 &rhs) {
		lhs.x += rhs.x;
		lhs.y += rhs.y;
		return lhs;
	}

	// 減算
	inline Vector2 operator-(const Vector2 &lhs, const Vector2 &rhs) {
		return { lhs.x - rhs.x, lhs.y - rhs.y };
	}

	// 減算代入
	inline Vector2 &operator-=(Vector2 &lhs, const Vector2 &rhs) {
		lhs.x -= rhs.x;
		lhs.y -= rhs.y;
		return lhs;
	}

	// スカラー倍
	inline Vector2 operator*(const Vector2 &lhs, float scalar) {
		return { lhs.x * scalar, lhs.y * scalar };
	}

	// スカラー倍
	inline Vector2 operator*(float scalar, const Vector2 &rhs) {
		return { rhs.x * scalar, rhs.y * scalar };
	}

	//====================
	// Vector3
	//====================

	// 加算
	inline Vector3 operator+(const Vector3 &lhs, const Vector3 &rhs) {
		return { lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z };
	}

	// 加算代入
	inline Vector3 &operator+=(Vector3 &lhs, const Vector3 &rhs) {
		lhs.x += rhs.x;
		lhs.y += rhs.y;
		lhs.z += rhs.z;
		return lhs;
	}

	// 減算
	inline Vector3 operator-(const Vector3 &lhs, const Vector3 &rhs) {
		return { lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z };
	}

	// 減算代入
	inline Vector3 &operator-=(Vector3 &lhs, const Vector3 &rhs) {
		lhs.x -= rhs.x;
		lhs.y -= rhs.y;
		lhs.z -= rhs.z;
		return lhs;
	}

	// スカラー倍
	inline Vector3 operator*(const Vector3 &lhs, float scalar) {
		return { lhs.x * scalar, lhs.y * scalar, lhs.z * scalar };
	}

	// スカラー倍
	inline Vector3 operator*(float scalar, const Vector3 &rhs) {
		return { rhs.x * scalar, rhs.y * scalar, rhs.z * scalar };
	}

	//====================
	// Vector4
	//====================

	// 加算
	inline Vector4 operator+(const Vector4 &lhs, const Vector4 &rhs) {
		return { lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z, lhs.w + rhs.w };
	}

	// 加算代入
	inline Vector4 &operator+=(Vector4 &lhs, const Vector4 &rhs) {
		lhs.x += rhs.x;
		lhs.y += rhs.y;
		lhs.z += rhs.z;
		lhs.w += rhs.z;
		return lhs;
	}

	// 減算
	inline Vector4 operator-(const Vector4 &lhs, const Vector4 &rhs) {
		return { lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z, lhs.w - rhs.w };
	}

	// 減算代入
	inline Vector4 &operator-=(Vector4 &lhs, const Vector4 &rhs) {
		lhs.x -= rhs.x;
		lhs.y -= rhs.y;
		lhs.z -= rhs.z;
		lhs.w -= rhs.z;
		return lhs;
	}

	// スカラー倍
	inline Vector4 operator*(const Vector4 &lhs, float scalar) {
		return { lhs.x * scalar, lhs.y * scalar, lhs.z * scalar, lhs.w * scalar };
	}

	// スカラー倍
	inline Vector4 operator*(float scalar, const Vector4 &rhs) {
		return { rhs.x * scalar, rhs.y * scalar, rhs.z * scalar, rhs.w * scalar };
	}
}