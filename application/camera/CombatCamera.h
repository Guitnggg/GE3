#pragma once

#include "engine/3D/camera/Camera.h"
#include "engine/effects/CameraShake.h"

class Fighter;

/// <summary>
/// プレイヤー機を後方から追従する空戦用カメラ
/// </summary>
class CombatCamera final {
  public:
	enum class ShakeIntensity {
		Light,  // 通常被弾
		Medium, // 敵機撃墜
		Heavy   // プレイヤー撃墜
	};

	/// <summary>
	/// 投影設定と描画距離を初期化する
	/// </summary>
	void Initialize();

	/// <summary>
	/// プレイヤーの現在位置へカメラを即座に合わせる
	/// </summary>
	void Reset(const Fighter &player);

	/// <summary>
	/// プレイヤーの後方へ滑らかに追従する
	/// </summary>
	void Update(const Fighter &player, float deltaTime);

	/// <summary>
	/// 戦闘イベントに応じた強さでカメラシェイクを開始する。
	/// </summary>
	void StartShake(ShakeIntensity intensity);

	/// <summary>
	/// 描画に使用するカメラを取得する
	/// </summary>
	[[nodiscard]] const Camera &GetCamera() const { return camera_; }

  private:
	Camera camera_;                          // エンジンへ渡す描画カメラ
	CameraShake shake_;                      // 追従結果へ加算する一時的な揺れ
	Vector3 position_{0.0f, 36.0f, -105.0f}; // 補間中のカメラ座標
	uint32_t shakeSeed_ = 0;                 // 再生ごとに異なるノイズを選ぶシード
};
